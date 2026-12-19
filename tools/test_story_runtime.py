"""Verify stock and experimental story routes against Windows host builds."""

import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile

from test_fixed_attacks import ROOT, expect, read_frames
from test_level_select import NEW_GAME


def check(stock_exe, fixture_exe, rom, tmp):
    package = Path("mods/packages/dd2.story/1.0.0/manifest.toml")
    (tmp / package).parent.mkdir(parents=True)
    shutil.copyfile(stock_exe.parent / package, tmp / package)

    def enable(enabled):
        (tmp / "mods/state.toml").write_text(
            'format_version = 1\n[[package]]\nid = "dd2.story"\nversion = "1.0.0"\n'
            '[[feature]]\npackage_id = "dd2.story"\nid = "story-routes"\n'
            f'enabled = {str(enabled).lower()}\n', encoding="ascii")

    # Trigger the game's own completion path after each area has loaded.
    route = NEW_GAME + "".join(f"{n} POKE 0034 01\n" for n in (2700, 4350, 6000, 7650, 9300))
    (tmp / "route.txt").write_text(route, encoding="ascii")

    def run(exe, log=False):
        args = [exe, rom, "--ram-init", "zeros", "--mods-root", "mods", "--input",
                "route.txt", "--frames", "10500", "--hash-out", "hash.txt"]
        if log:
            args += ["--frame-log", "frames.bin", "--frame-log-frames", "1000:10499"]
        result = subprocess.run(args, cwd=tmp, capture_output=True, timeout=120,
                                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])
        trace = (tmp / "hash.txt").read_text(encoding="ascii")
        frames = read_frames(tmp / "frames.bin") if log else None
        if frames is not None:
            expect(list(frames), list(range(1000, 10500)), "frame range")
        return trace, frames

    def areas(frames):
        result = []
        for ram in frames.values():
            area = ram[0x422]
            if not result or result[-1] != area:
                result.append(area)
        return result

    def pointers(frames, area):
        return {ram[0x29] | ram[0x2A] << 8 for ram in frames.values() if ram[0x422] == area}

    enable(False)
    baseline, original_frames = run(stock_exe, log=True)
    expect(areas(original_frames), [0, 1, 2, 3, 4], "original area order")
    expect(0xFBF8 in pointers(original_frames, 2), True, "original scene for area 2")
    expect(0xFBFA in pointers(original_frames, 3), True, "original scene for area 3")
    del original_frames

    enable(True)
    enabled, _ = run(stock_exe)
    expect(enabled, baseline, "enabled stock route matches disabled route for 10500 frames")
    enable(False)
    fixture_off, _ = run(fixture_exe)
    expect(fixture_off, baseline, "disabled experimental profile matches stock")
    print("PASS stock route and disabled fixture match the 10500-frame trace")

    enable(True)
    _, experimental = run(fixture_exe, log=True)
    expect(areas(experimental), [0, 2, 3, 4, 1], "experimental area order")
    expect(0xFBF7 in pointers(experimental, 2), True, "area 2 reuses scene 1")
    expect(0xFBF8 in pointers(experimental, 2), False, "area 2 replaces its own scene")
    expect(0xFBFA in pointers(experimental, 3), False, "area 3 skips its own scene")
    expect(0xFBF8 in pointers(experimental, 4), True, "area 4 inserts scene 2")
    print("PASS reordered missions, scene replacement, omission and insertion")
    del experimental

    check_level_story(stock_exe, fixture_exe, rom, tmp)


def check_level_story(stock_exe, fixture_exe, rom, tmp):
    # Starting a mission with the existing level MOD still follows the story.
    story_package = Path("mods/packages/dd2.story/1.0.0/manifest.toml")
    (tmp / story_package).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(stock_exe.parent / story_package, tmp / story_package)
    level_package = Path("mods/packages/dd2.levels/1.0.0/manifest.toml")
    (tmp / level_package).parent.mkdir(parents=True)
    shutil.copyfile(stock_exe.parent / level_package, tmp / level_package)
    (tmp / "mods/state.toml").write_text(
        'format_version = 1\n[[package]]\nid = "dd2.story"\nversion = "1.0.0"\n'
        '[[feature]]\npackage_id = "dd2.story"\nid = "story-routes"\nenabled = true\n'
        '[[package]]\nid = "dd2.levels"\nversion = "1.0.0"\n'
        '[[feature]]\npackage_id = "dd2.levels"\nid = "level-select"\n'
        'enabled = true\n[feature.values]\nmission = "2"\n', encoding="ascii")
    (tmp / "route.txt").write_text(NEW_GAME + "1040 POKE 0034 01\n", encoding="ascii")
    result = subprocess.run(
        [fixture_exe, rom, "--ram-init", "zeros", "--mods-root", "mods", "--input", "route.txt",
         "--frames", "2650", "--frame-log", "frames.bin", "--frame-log-frames", "1030:2649"],
        cwd=tmp, capture_output=True, timeout=120,
        creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])
    frames = read_frames(tmp / "frames.bin")
    expect((frames[1039][0x422], frames[2649][0x422]), (1, 5),
           "starting Mission 2 follows the experimental story to Mission 5")
    print("PASS story route with level selection")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stock_exe", type=Path)
    parser.add_argument("fixture_exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-story-") as work:
        check(args.stock_exe.resolve(strict=True), args.fixture_exe.resolve(strict=True),
              args.rom.resolve(strict=True), Path(work))
