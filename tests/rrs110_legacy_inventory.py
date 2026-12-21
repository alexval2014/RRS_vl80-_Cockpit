"""Inventory remaining legacy control references; report only, no automatic edits."""
import pathlib
import re

root = pathlib.Path(__file__).resolve().parents[1]
patterns = {
    "setControl": re.compile(r"\bsetControl\s*\("),
    "pressed_keys": re.compile(r"\bpressed_keys\b"),
    "control_signals": re.compile(r"\bcontrol_signals\b"),
    "stepKeysControl": re.compile(r"\bstepKeysControl\s*\("),
}
for folder in ("vl80s/src", "vl80s/include", "vl80-equipment/src", "vl80-equipment/include"):
    for path in sorted((root / folder).glob("*")):
        if path.suffix not in (".cpp", ".h"):
            continue
        for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
            hits = [name for name, pattern in patterns.items() if pattern.search(line)]
            if hits:
                print(f"{path.relative_to(root)}:{number}: {','.join(hits)}: {line.strip()}")

# Downstream shield228 inventory: include configuration and resource names.
print("=== SHIELD228 DOWNSTREAM INVENTORY ===")
pattern = re.compile(r"\b(?:N178|E57|E36|shield_228|Shield_228|CTRL_SAND_BUTTON|CTRL_WHISTLE_BUTTON|CTRL_TIFON_BUTTON)\b|sand|svist|tifon|whistle|horn|песоч|тифон|свист", re.I)
extensions = {".cpp", ".h", ".hpp", ".xml", ".csv", ".json", ".txt", ".cfg", ".ini"}
for folder in ("vl80s", "vl80-equipment", "cfg", "data", "vl80-iocontroller"):
    for path in sorted((root / folder).rglob("*")):
        if not path.is_file():
            continue
        if pattern.search(path.name):
            print(f"RESOURCE {path.relative_to(root)}")
        if path.suffix.lower() not in extensions:
            continue
        for number, line in enumerate(path.read_text(encoding="utf-8-sig", errors="replace").splitlines(), 1):
            if pattern.search(line):
                print(f"{path.relative_to(root)}:{number}: {line.strip()[:500]}")
print("=== END SHIELD228 DOWNSTREAM INVENTORY ===")
