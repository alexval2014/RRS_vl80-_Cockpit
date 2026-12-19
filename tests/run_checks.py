#!/usr/bin/env python3
"""Ограниченный локальный прогон без CMake, Qt и установки зависимостей.

Выполняет Python-тесты, один раз компилирует отдельную C++ тестовую программу
и запускает её. Это не сборка RRS/VL80. Каждый subprocess ограничен тайм-аутом.
Qt/CTest здесь не запускаются: их статус явно NOT RUN даже при наличии на машине.
"""
import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

PROJECT = Path(__file__).resolve().parents[1]
TESTS = PROJECT / "tests"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", required=True, type=Path,
                        help="New output directory outside the source tree")
    parser.add_argument("--cxx", help="Path to one C++ compiler executable (g++, clang++, or cl)")
    args = parser.parse_args()
    output = args.output.resolve()
    if output == PROJECT or PROJECT in output.parents:
        parser.error("--output must be outside the project source tree")
    # Старый прогон никогда не стираем. Новый каталог = новая контрольная запись.
    output.mkdir(parents=True, exist_ok=False)
    compiler = args.cxx or shutil.which("c++") or shutil.which("g++") or shutil.which("cl")
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1")
    results = []

    def run(name, command, timeout=30):
        try:
            completed = subprocess.run(command, cwd=output, env=env,
                                       capture_output=True, text=True, timeout=timeout)
            log = completed.stdout + completed.stderr
            status = "PASS" if completed.returncode == 0 else "FAIL"
            code = completed.returncode
        except (OSError, subprocess.TimeoutExpired) as error:
            log = str(error) + "\n"
            status, code = "FAIL", None
        (output / (name + ".txt")).write_text(log, encoding="utf-8")
        results.append({"name": name, "status": status, "returncode": code,
                        "command": [str(item) for item in command]})
        print(name + ": " + status, flush=True)
        return status == "PASS"

    run("project_contracts", [sys.executable, "-m", "unittest", "discover",
                              "-s", str(TESTS), "-p", "test_project_contracts.py", "-v"])
    run("python_wire_codec", [sys.executable, "-m", "unittest", "discover",
                              "-s", str(PROJECT / "tools/rrs-wire-reference/tests"), "-v"])
    generated = output / "generated"
    prepared = run("extract_production_fragments", [sys.executable,
        str(TESTS / "prepare_native_fragments.py"), "--project", str(PROJECT),
        "--output", str(generated)])
    if compiler and prepared:
        exe = output / ("native_behavior.exe" if os.name == "nt" else "native_behavior")
        includes = [generated, PROJECT / "vl80-equipment/include"]
        if Path(compiler).name.lower() in ("cl", "cl.exe"):
            command = [compiler, "/nologo", "/std:c++17", "/EHsc", "/utf-8", "/W4"]
            command += ["/I" + str(path) for path in includes]
            command += [str(TESTS / "native_behavior.cpp"), "/Fe:" + str(exe),
                        "/Fo:" + str(output / "native_behavior.obj")]
        else:
            command = [compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror", "-pedantic",
                       "-D_GLIBCXX_ASSERTIONS"]
            command += ["-I" + str(path) for path in includes]
            command += [str(TESTS / "native_behavior.cpp"), "-o", str(exe)]
        if run("native_test_compile", command, 60):
            run("native_behavior", [str(exe)], 15)
        else:
            results.append({"name": "native_behavior", "status": "NOT RUN",
                            "reason": "standalone test compilation failed"})
    else:
        results.append({"name": "native_behavior", "status": "NOT RUN",
                        "reason": "C++ compiler missing or fragment extraction failed"})
    for name, reason in (
        ("cmake_configure_and_ctest", "not invoked by this bounded runner"),
        ("qt_wire_behavior", "run this separately with the Qt6 CMake target"),
        ("full_rrs_build", "outside R4 local checks"),
        ("live_rrs_wt32", "no running simulator/hardware session")):
        results.append({"name": name, "status": "NOT RUN", "reason": reason})
    failed = any(item["status"] == "FAIL" for item in results)
    incomplete = any(item["status"] == "NOT RUN" for item in results)
    summary = {"status": "FAIL" if failed else ("PARTIAL_PASS" if incomplete else "PASS"),
               "utc": datetime.now(timezone.utc).isoformat(), "python": sys.version,
               "compiler": compiler, "cmake_in_path": shutil.which("cmake"),
               "ctest_in_path": shutil.which("ctest"), "results": results}
    (output / "RESULTS.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2) + "\n",
                                       encoding="utf-8")
    print("Overall: " + summary["status"] + "; see RESULTS.json", flush=True)
    # NOT RUN не считается PASS; 0 означает лишь отсутствие ошибок выполненной части.
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
