"""Read-only inventory of enabled WAV bindings; PCM estimate, not measured RAM."""
import argparse
import hashlib
import json
from pathlib import Path
import wave
import xml.etree.ElementTree as ET


def audit(config, bank):
    root = ET.parse(config).getroot()
    if root.tag != "Config":
        raise ValueError("Expected Config root")
    bank = Path(bank)
    files = {}
    disabled = 0
    for sound in root.findall("Sound"):
        flags = sound.findall("Enabled")
        flag = (flags[0].text or "").strip() if flags else "1"
        if len(flags) > 1 or flag not in ("0", "1"):
            raise ValueError("Invalid Enabled")
        if flag == "0":
            disabled += 1
            continue
        name = (sound.findtext("Filename") or "").strip()
        if not name:
            raise ValueError("Missing Filename in enabled Sound")
        files[name] = files.get(name, 0) + 1
    rows = []
    hashes = {}
    for name, count in sorted(files.items()):
        path = bank / name
        row = {"filename": name, "bindings": count}
        try:
            with wave.open(str(path), "rb") as wav:
                frames = wav.getnframes()
                channels = wav.getnchannels()
                width = wav.getsampwidth()
                rate = wav.getframerate()
                row.update(channels=channels, bits=width*8, rate=rate,
                           seconds=frames/rate, pcm_bytes=frames*channels*width)
            digest = hashlib.sha256()
            with path.open("rb") as stream:
                for block in iter(lambda: stream.read(1024*1024), b""):
                    digest.update(block)
            hashes.setdefault(digest.hexdigest(), []).append(name)
            row["status"] = "OK"
        except (OSError, EOFError, wave.Error) as exc:
            row.update(status="MISSING" if isinstance(exc, FileNotFoundError)
                       else "UNREADABLE", error=str(exc))
        rows.append(row)
    return {"enabled_bindings": sum(files.values()), "disabled_bindings": disabled,
            "unique_filename_strings": len(files),
            "pcm_bytes_known": sum(row.get("pcm_bytes", 0) for row in rows if row["status"] == "OK"),
            "complete": all(row["status"] == "OK" for row in rows),
            "identical_file_groups": [group for group in hashes.values() if len(group)>1],
            "files": rows}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("config")
    parser.add_argument("bank")
    args = parser.parse_args()
    result = audit(args.config, args.bank)
    print(json.dumps(result, ensure_ascii=True, indent=2))
    raise SystemExit(0 if result["complete"] else 1)
