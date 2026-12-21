"""Offline authoring XML filter. Never modifies the RRS sound engine."""
import argparse
import os
from pathlib import Path
import tempfile
import xml.etree.ElementTree as ET


def generate(source, destination):
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve():
        raise ValueError("Source and destination must differ")
    root = ET.parse(source).getroot()
    if root.tag != "Config":
        raise ValueError("Expected Config root")
    enabled = disabled = 0
    for sound in root.findall("Sound"):
        flags = sound.findall("Enabled")
        if len(flags) > 1:
            raise ValueError("Duplicate Enabled")
        flag = (flags[0].text or "").strip() if flags else "1"
        if flag not in ("0", "1"):
            raise ValueError("Enabled must be 0 or 1")
        if flag == "0":
            root.remove(sound)
            disabled += 1
        else:
            if flags:
                sound.remove(flags[0])
            enabled += 1
    ET.indent(root, space="    ")
    # Validate everything before replacing destination atomically.
    temp = None
    try:
        with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as out:
            temp = Path(out.name)
            ET.ElementTree(root).write(out, encoding="utf-8", xml_declaration=True)
        os.replace(temp, destination)
    finally:
        if temp is not None and temp.exists():
            temp.unlink()
    return enabled, disabled


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source")
    parser.add_argument("destination")
    args = parser.parse_args()
    on, off = generate(args.source, args.destination)
    print(f"Enabled: {on}; excluded: {off}")
