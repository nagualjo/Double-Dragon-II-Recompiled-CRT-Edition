"""Diagnose story progression with simulated completions, using an isolated profile."""

import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile

from test_fixed_attacks import ROOT, read_frames
from test_level_select import NEW_GAME


def probe(exe, rom, end, log_from, enabled, keep_lives):
    with tempfile.TemporaryDirectory(prefix="dd2-story-probe-") as work:
        work = Path(work)
        package = Path("mods/packages/dd2.story/1.0.0/manifest.toml")
        (work / package).parent.mkdir(parents=True)
        shutil.copyfile(exe.parent / package, work / package)
        (work / "mods/state.toml").write_text(
            'format_version = 1\n[[package]]\nid = "dd2.story"\nversion = "1.0.0"\n'
            '[[feature]]\npackage_id = "dd2.story"\nid = "story-routes"\n'
            f'enabled = {str(enabled).lower()}\n', encoding="ascii")
        pokes = list(range(2700, end, 2000))
        assist = "2600 HOLD_MIN 0432 04\n" if keep_lives else ""
        (work / "route.txt").write_text(
            NEW_GAME + assist + "".join(f"{frame} POKE 0034 01\n" for frame in pokes), encoding="ascii")
        result = subprocess.run(
            [exe, rom, "--ram-init", "zeros", "--mods-root", "mods", "--input", "route.txt",
             "--frames", str(end), "--frame-log", "frames.bin", "--frame-log-frames",
             f"{log_from}:{end - 1}"], cwd=work, capture_output=True, timeout=240,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])
        frames = read_frames(work / "frames.bin")
        samples = {p + offset for p in pokes for offset in (0, 20, 500)}
        previous = previous_screen = None
        for frame, ram in frames.items():
            area = ram[0x422]
            screen = bool(ram[0x35] & 0x20)
            if area != previous or screen != previous_screen or frame in samples:
                print(f"frame={frame} area={area} step={ram[0x423]} mode={ram[0x34]:02X} "
                      f"flags={ram[0x35]:02X} script={ram[0x63F]:02X} lives={ram[0x432]}")
            previous, previous_screen = area, screen


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--frames", type=int, default=32500)
    parser.add_argument("--log-from", type=int, default=1000)
    parser.add_argument("--stock", action="store_true", help="Disable story routes")
    parser.add_argument("--keep-lives", action="store_true", help="Keep at least four P1 lives for diagnosis")
    args = parser.parse_args()
    if not 0 <= args.log_from < args.frames:
        parser.error("--log-from must be within the frame range")
    probe(args.exe.resolve(strict=True), args.rom.resolve(strict=True), args.frames,
          args.log_from, not args.stock, args.keep_lives)
