"""Read-only XML SignalID inventory. Python 3, standard library only."""
import argparse
import csv
from pathlib import Path
import xml.etree.ElementTree as ET

def scan(root, directories, capacity):
    rows, reverse = [], []
    for directory in directories:
        base = root / directory
        if not base.is_dir():
            raise ValueError(f"Missing directory: {base}")
        for path in sorted(base.rglob("*.xml")):
            name = path.relative_to(root).as_posix()
            ids, errors = [], []
            try:
                for element in ET.parse(path).iter():
                    if element.tag.split("}")[-1] != "SignalID":
                        continue
                    try:
                        value = int((element.text or "").strip())
                        ids.append(value)
                        if not 0 <= value < capacity:
                            errors.append(f"OUT_OF_RANGE:{value}")
                    except ValueError:
                        errors.append("INVALID_SIGNAL_ID")
            except (ET.ParseError, OSError) as exc:
                errors.append(f"READ_ERROR:{exc}")
            rows.append((name, ";".join(map(str, ids)),
                         "ERROR" if errors else "XML_READ",
                         ";".join(errors)))
            reverse.extend((value, name) for value in sorted(set(ids)))
    return sorted(set(rows)), sorted(set(reverse))

def write_csv(path, header, rows):
    with path.open("w", encoding="utf-8-sig", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(header)
        writer.writerows(rows)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("--directory", action="append", required=True)
    parser.add_argument("--capacity", type=int, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    if args.capacity <= 0:
        parser.error("capacity must be positive")
    try:
        rows, reverse = scan(args.root, args.directory, args.capacity)
    except ValueError as exc:
        parser.error(str(exc))
    args.output.mkdir(parents=True, exist_ok=True)
    write_csv(args.output / "inventory.csv",
              ("Path", "SignalIDs", "Status", "Errors"), rows)
    write_csv(args.output / "reverse.csv", ("SignalID", "Path"), reverse)
    errors = sum(row[2] == "ERROR" for row in rows)
    print(f"XML={len(rows)} bindings={len(reverse)} errors={errors}")
    return int(bool(errors) or not rows)

if __name__ == "__main__":
    raise SystemExit(main())
