"""Audit DD2 character tables against a pinned public disassembly and a local ROM.

The reference files are downloaded only with --fetch and stay in build-*/.
No game data is written to the report. See docs/character-select-research.md.
"""

import argparse
import hashlib
import json
from pathlib import Path
import re
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / "build-character-research" / "upstream"
REVISION = "df2c8e55e7f13e5792482527db9e7c9e4a84c6e1"
HASHES = {
    "bank_02.asm": "f7d28d1380f8c4fb71f63be98ae8cec3e93d2c14e3a0e185fceefba144beed89",
    "bank_04.asm": "18f9a1daf08210561d87e1c00db64929cdb626f7f3263c84aa507e2b03ea115b",
    "bank_06.asm": "4f0354eb5689a75f4f513d5c285dead379e1086233efd389537b06ca3c9ba8d6",
    "bank_val.inc": "f14f770b06fb315c8d1cb95484d56ce1f96ea7aac9a2e33bc36504068ddb7b9a",
}
ANNOTATION = re.compile(
    r"0x([0-9A-Fa-f]+)\s+([0-9A-Fa-f]{2}):([0-9A-Fa-f]{4}):\s+"
    r"((?:[0-9A-Fa-f]{2} ){0,2}[0-9A-Fa-f]{2})\s{2,}"
)
NAMES = ("billy", "jimmy", "williams", "roper", "linda", None, "bolo",
         "burnov", "abore", "chin_taimei", "right_arm", None,
         "doppelganger", None, None, "ninja", None, "shadow_warrior")


def sources(fetch=False):
    result = {}
    for name, digest in HASHES.items():
        path = CACHE / name
        if not path.exists() and fetch:
            url = ("https://raw.githubusercontent.com/cyneprepou4uk/"
                   f"NES-Games-Disassembly/{REVISION}/Double%20Dragon%20II/{name}")
            with urllib.request.urlopen(url, timeout=30) as response:
                data = response.read()
            if hashlib.sha256(data).hexdigest() != digest:
                raise ValueError(f"Downloaded reference hash mismatch: {name}")
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
        data = path.read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"Reference hash mismatch: {name}")
        result[name] = data.decode("utf-8").splitlines()
    return result


def table(lines, label, count=18):
    start = lines.index(label + ":") + 1
    rows = []
    for line in lines[start:]:
        match = ANNOTATION.search(line)
        if match and ".word" in line:
            data = bytes.fromhex(match[4])
            if len(data) != 2:
                raise ValueError(f"Invalid word in {label}")
            rows.append((int(match[1], 16), data, int.from_bytes(data, "little")))
            if len(rows) == count:
                return rows
        elif rows and line.strip().endswith(":"):
            raise ValueError(f"Short table {label}")
    raise ValueError(f"Missing rows in {label}")


def move_lists(lines):
    """Read the enemy move lists, retaining the source's state names."""
    result = {}
    current = None
    for line in lines:
        label = re.match(r"_off010_([0-9A-Fa-f]{4})_\w+:$", line.strip())
        if label:
            current = int(label[1], 16)
            result.setdefault(current, [])
            continue
        if current is not None and line.strip().endswith(":"):
            current = None
        match = re.search(r"\.byte\s+(con_state_\w+)", line)
        if current is not None and match:
            result[current].append(match[1].removeprefix("con_state_"))
    return result


def check_rom(rom, records):
    if len(rom) < 16 or rom[:4] != b"NES\x1a":
        raise ValueError("Expected a local iNES image")
    mismatches = [offset for offset, data in records
                  if rom[offset:offset + len(data)] != data]
    if mismatches:
        raise ValueError(f"ROM differs at {len(mismatches)} checked records")


def audit(ref, rom=None):
    ids = {m[1]: int(m[2], 16) for line in ref["bank_val.inc"]
           if (m := re.match(r"^(con_obj_\w+)\s*=\s*\$([0-9A-Fa-f]+)", line))}
    for index, name in enumerate(NAMES):
        if name is not None and ids.get("con_obj_" + name) != index:
            raise ValueError(f"Unexpected object ID for {name}")
    tables = [table(ref["bank_02.asm"], "tbl_B4D2_hurtboxes"),
              table(ref["bank_04.asm"], "tbl_B942_enemy_moves"),
              table(ref["bank_04.asm"], "tbl_B998_enemy_ai")]
    records = [(offset, data) for rows in tables for offset, data, _ in rows]
    # Check the player-ID initialization at its annotated file offsets as well.
    init = {0x195D0, 0x19600, 0x19602}
    for line in ref["bank_06.asm"]:
        match = ANNOTATION.search(line)
        if match and int(match[1], 16) in init:
            records.append((int(match[1], 16), bytes.fromhex(match[4])))
            init.remove(int(match[1], 16))
    if init:
        raise ValueError("Player initialization annotations missing")
    if rom is not None:
        check_rom(rom, records)
    states = move_lists(ref["bank_04.asm"])
    characters = []
    for index, name in enumerate(NAMES):
        if name is None:
            continue
        pointer = tables[1][index][2]
        if pointer not in states or not states[pointer]:
            raise ValueError(f"Missing move list for {name}")
        characters.append({"id": f"0x{index:02X}", "name": name,
                           "hurtbox_pointer": f"0x{tables[0][index][2]:04X}",
                           "move_list_pointer": f"0x{pointer:04X}",
                           "ai_pointer": f"0x{tables[2][index][2]:04X}",
                           "enemy_move_states": states[pointer]})
    return {"reference_revision": REVISION, "checked_records": len(records),
            "rom_checked": rom is not None, "characters": characters}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fetch", action="store_true", help="fetch missing pinned reference files")
    parser.add_argument("--rom", type=Path, help="optional local iNES image to compare")
    args = parser.parse_args()
    try:
        result = audit(sources(args.fetch), args.rom.read_bytes() if args.rom else None)
    except (OSError, ValueError) as error:
        parser.exit(1, f"Audit failed: {error}\n")
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
