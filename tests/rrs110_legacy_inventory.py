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
