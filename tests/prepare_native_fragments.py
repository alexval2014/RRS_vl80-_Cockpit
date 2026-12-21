#!/usr/bin/env python3
"""Генерирует включаемые C++-фрагменты из рабочих исходников, не копирует формулы.

Генерация не выполняет модель. Фрагменты затем компилирует отдельная тестовая
программа с минимальными заменами контейнера входов, контакторов и флагов РП.
"""
import argparse
from pathlib import Path
from source_contract import PROJECT, check_profile, load_profile, read_contract, require


def prepare(project, output):
    contract = read_contract(project)
    require(contract["cab"] == 0, "CAB1 must be slot 0; common inputs use slot 1")
    require(len(contract["required"]) == len(set(contract["required"])) == 60, "expected 60 unique controls")
    require(contract["ids"]["CTRL_BRAKE_FORCE_SELECTOR"] == 187, "selector ID changed")
    require(set(contract["common_required"]) == set(range(141, 147)) | set(range(149, 155)) | {164, 165, 188, 189, 190, 191, 192, 193}, "expected BP/FL/BC/IL, shutoff, rod, hose and SME COMMON IDs")
    profiles = [check_profile(*load_profile(name, project), contract["required"], contract["common_required"])
                for name in ("vl80s", "vl80s-inactive")]
    for profile in profiles:
        require(set(profile["cab_inputs"]) == set(contract["required"]),
                "profile IDs must exactly match required controls")
    output.mkdir(parents=True, exist_ok=True)
    (output / "native_guard.inc").write_text(
        "// Extracted from VL80s::initNativeControlInputs before hardware activation.\n"
        + contract["preflight"] + "\n", encoding="utf-8")
    (output / "td_lamp.inc").write_text(
        "// Extracted from VL80s::stepSignals: contactor scan and TD assignment.\n"
        + contract["td"] + "\n", encoding="utf-8")
    fixture = "// Live profile IDs; expected outcomes are specified in native_behavior.cpp.\n"
    fixture += "constexpr int actual_cab_index = " + str(contract["cab"]) + ";\n"
    for name, profile in zip(("active", "inactive"), profiles):
        fixture += "const std::set<int> " + name + "_ids = {"
        fixture += ", ".join(map(str, sorted(profile["cab_inputs"]))) + "};\n"
    fixture += "const std::set<int> common_ids = {" + ", ".join(map(str, sorted(profiles[0]["common_inputs"]))) + "};\n"
    (output / "profile_inputs.inc").write_text(fixture, encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--project", type=Path, default=PROJECT)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    prepare(args.project, args.output)