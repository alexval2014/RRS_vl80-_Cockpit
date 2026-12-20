"""Чтение действующих исходников/профилей для регрессионных проверок.

Это ограниченный анализатор конкретных участков C++, не компилятор C++ и
не загрузчик Vehicle. При изменении формы участка он должен явно отказать.
"""
from collections import Counter
from pathlib import Path
import math
import re
import xml.etree.ElementTree as ET

PROJECT = Path(__file__).resolve().parents[1]
LEXEMES = re.compile(
    r'(?P<raw>(?:u8|u|U|L)?R"[^\s()\\]{0,16}\()|'
    r'(?P<block>/\*.*?\*/)|(?P<line>//[^\n]*)|'
    r'(?P<string>"(?:\\.|[^"\\])*")|(?P<char>\'(?:\\.|[^\'\\])*\')', re.S)
TD_WRITE = re.compile(r'analogSignal\s*\[\s*SIG_LIGHT_TD\s*\]\s*=(?!=)')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def code_only(text):
    """Комментарии заменяем пробелами; строки и номера строк сохраняем."""
    def replace(match):
        # Проверяем токен, а не подстроку R": обычное "COMPRESSOR" ею
        # заканчивается, но не является raw-литералом.
        require(match.lastgroup != "raw", "Raw string requires a parser update")
        if match.lastgroup in ("block", "line"):
            return "".join("\n" if c == "\n" else " " for c in match.group())
        return match.group()
    return LEXEMES.sub(replace, text)


def read_contract(project=PROJECT):
    """Извлекаем именно проверку до включения внешнего управления оборудованием."""
    controls = code_only((project / "vl80s/src/vl80s-step-controls.cpp").read_text(encoding="utf-8"))
    header = code_only((project / "vl80s/include/vl80s.h").read_text(encoding="utf-8"))
    ids_text = code_only((project / "vl80-equipment/include/vl80-controls.h").read_text(encoding="utf-8"))
    ids = {name: int(value) for name, value in re.findall(r"\b(CTRL_\w+)\s*=\s*(\d+)", ids_text)}
    signature = "void VL80s::initNativeControlInputs()"
    require(controls.count(signature) == 1, "Expected one native initializer")
    start = controls.index("{", controls.index(signature)) + 1
    boundary = "shield_223->setExternalControl(true);"
    require(controls.count(boundary) == 1, "Native preflight boundary changed")
    end = controls.index(boundary, start)
    preflight = controls[start:end]
    require(preflight.count("{") == preflight.count("}"), "Unbalanced preflight fragment")
    required_match = re.search(r"const int required\[\]\s*=\s*\{([^}]+)\}", preflight)
    require(required_match is not None, "Missing native required list")
    required_names = re.findall(r"\bCTRL_\w+", required_match.group(1))
    common_match = re.search(r"const int required_common\[\]\s*=\s*\{([^}]+)\}", preflight)
    require(common_match is not None, "Missing native COMMON required list")
    common_names = re.findall(r"\bCTRL_\w+", common_match.group(1))
    cab_match = re.search(r"\bCAB1\s*=\s*(\d+)", header)
    require(cab_match is not None, "Missing CAB1 constant")
    signals = code_only((project / "vl80s/src/vl80s-signals.cpp").read_text(encoding="utf-8"))
    writes = list(TD_WRITE.finditer(signals))
    require(len(writes) == 1, "TD must have one active assignment in signals.cpp")
    td_start = signals.rfind("bool any_lk_off", 0, writes[0].start())
    require(td_start >= 0, "TD contactor loop boundary changed")
    td_end = signals.index(";", writes[0].end()) + 1
    td = signals[td_start:td_end]
    return {"cab": int(cab_match.group(1)), "ids": ids,
            "required": [ids[name] for name in required_names],
            "common_required": [ids[name] for name in common_names],
            "preflight": preflight, "td": td}


def check_profile(vehicle, io, required, common_required=()):
    """Проверяем данные, которые RRS загрузит в карту первой кабины через value1."""
    require(vehicle.findtext("Settings/NativeControlSchema") == "615", "schema must be 615")
    cabs = int(io.findtext("Common/CabinesNum"))
    require(cabs == 1, "one cab per section is required")
    counts = Counter(int(node.findtext("ID")) for node in io.findall("Control"))
    require(all(n == 1 for n in counts.values()), "duplicate ControlID")
    cab = {int(node.findtext("ID")): float(node.findtext("value1"))
           for node in io.findall("Control") if node.find("value1") is not None}
    require(set(required) <= set(cab), "missing value1 controls")
    require(all(math.isfinite(value) for value in cab.values()), "non-finite initial value")
    common = {int(node.findtext("ID")): float(node.findtext("value"))
              for node in io.findall("Control") if node.find("value") is not None}
    require(not (set(cab) & set(common)), "control registered in both slots")
    require(set(common) == set(common_required), "unexpected or missing common controls")
    require(all(math.isfinite(value) for value in common.values()), "non-finite common value")
    selectors = [node for node in io.findall("Control") if node.findtext("ID") == "187"]
    require(len(selectors) == 1, "ControlID 187 must occur once")
    fields = {child.tag: child.text for child in selectors[0]}
    require(fields.get("Type") == "Switcher", "187 must be Switcher")
    require(float(fields.get("value1", "nan")) == 0, "187 initial value must be 0")
    require(int(fields.get("NumPositions", "0")) == 12, "187 must have 12 positions")
    require(float(fields.get("MinValue", "nan")) == 0
            and float(fields.get("MaxValue", "nan")) == 11, "187 range must be 0..11")
    require(fields.get("ObjectNameCab1") == "VL80_BZTS", "187 cab object changed")
    return {"slots": cabs + 1, "cab_inputs": cab, "common_inputs": common, "selector": fields}


def load_profile(name, project=PROJECT):
    config = project / "cfg/vehicles/vl80s"
    vehicle = ET.parse(config / (name + ".xml")).getroot()
    io_name = vehicle.findtext("Vehicle/IOControllerConfig")
    require(io_name == name + "-iocontroller", "unexpected IOControllerConfig reference")
    return vehicle, ET.parse(config / (io_name + ".xml")).getroot()
