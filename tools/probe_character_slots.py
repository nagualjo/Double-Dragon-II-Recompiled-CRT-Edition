"""Observe player and enemy slots in a local DD2 build without changing saves."""

import argparse
from collections import Counter
import json
from pathlib import Path
import subprocess
import tempfile

from test_fixed_attacks import ROOT, TWO_PLAYERS, read_frames


def observe(exe, rom, work):
    route = (ROOT / "route.txt").read_text(encoding="ascii")
    suffix = route.split("1010 -\n", 1)[1]
    (work / "route.txt").write_text(TWO_PLAYERS + suffix, encoding="ascii")
    mods = work / "mods"
    mods.mkdir()
    result = subprocess.run(
        [exe, rom, "--ram-init", "zeros", "--mods-root", mods,
         "--input", "route.txt", "--frames", "1601", "--frame-log", "frames.bin",
         "--frame-log-frames", "1000:1600"], cwd=work, capture_output=True,
        timeout=90, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
    )
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])
    frames = read_frames(work / "frames.bin")
    if list(frames) != list(range(1000, 1601)):
        raise ValueError("Incomplete frame log")
    slots = [Counter() for _ in range(6)]
    banks = Counter()
    for ram in frames.values():
        for slot in range(6):
            if ram[0x3C + slot] & 0x80:
                slots[slot][(ram[0xBF + slot], ram[0x43 + slot] & 0x7F)] += 1
        banks[(ram[0x498], ram[0x499])] += 1
    if not any(obj == 0 for obj, _ in slots[0]):
        raise ValueError("Player 1 was not observed")
    if not any(obj == 1 for obj, _ in slots[1]):
        raise ValueError("Player 2 was not observed")
    if not any(slots[2:]):
        raise ValueError("No active enemy slots were observed")
    return {"frames": len(frames), "slots": [
        {"slot": i, "ids": sorted({f"0x{obj:02X}" for obj, _ in counts}),
         "states": sorted({f"0x{state:02X}" for _, state in counts})}
        for i, counts in enumerate(slots)],
        "sprite_bank_pairs": sorted(f"{a:02X}/{b:02X}" for a, b in banks)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-character-probe-") as tmp:
        print(json.dumps(observe(args.exe.resolve(strict=True), args.rom.resolve(strict=True),
                                 Path(tmp)), indent=2))


if __name__ == "__main__":
    main()
