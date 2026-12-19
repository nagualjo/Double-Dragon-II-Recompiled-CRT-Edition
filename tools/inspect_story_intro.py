"""Inspect intro metadata in the locally supplied, verified DD2 USA Rev 1 ROM.

This tool reads metadata only. It does not export graphics or modify the ROM.
"""
import argparse
import hashlib
import json
from pathlib import Path

SHA256 = "3e08783757936ddcf4a6ad3f8dd901dda227269e34a56608237172f480702752"


def inspect(data):
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise ValueError("Expected the verified USA Rev 1 ROM")
    # Fixed CPU bank $C000-$FFFF, following the 16-byte iNES header.
    def read(cpu, size):
        if not 0xC000 <= cpu <= cpu + size <= 0x10000:
            raise ValueError("Address outside fixed bank")
        offset = 0x10 + 0x1C000 + cpu - 0xC000
        return data[offset:offset + size]

    screens = read(0xFBA7, 10)
    delays = read(0xFBB1, 10)
    intro = []
    for index, screen in enumerate(screens):
        if screen == 0xFF:
            break
        descriptor = read(0xC9D8 + screen * 10, 10)
        intro.append({
            "index": index,
            "screen": f"{screen:02X}",
            "delay_units": delays[index],
            "background_palette_id": f"{descriptor[4]:02X}",
            "background_chr_banks": [f"{x:02X}" for x in descriptor[5:9]],
        })
    counts = read(0xFBC6, 15)
    areas = []
    for area, count in enumerate(counts):
        pointer = int.from_bytes(read(0xFBD6 + area * 2, 2), "little")
        screens = list(read(pointer, count)) if count else []
        areas.append({"area": area, "screens": [f"{s:02X}" for s in screens]})
    return {"intro": intro, "area_scenes": areas}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, default=Path("dd2.nes"))
    args = parser.parse_args()
    try:
        print(json.dumps(inspect(args.rom.read_bytes()), indent=2))
    except (OSError, ValueError) as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
