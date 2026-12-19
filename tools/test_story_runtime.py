"""Verify stock and experimental story routes against Windows host builds."""

import argparse
from pathlib import Path
import shutil
import subprocess
import tempfile

from test_characters import FIGHT, harness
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



def check_cards(fixture_exe, rom, tmp):
    """Use two mixed pairs and the fixture's original captions."""
    select, play = harness(fixture_exe, rom, tmp)
    profile, timer = 0x444, 0x445
    cleared = FIGHT + "1220 POKE 0034 C1\n"
    select(1, 5)
    frames = play(cleared, 830, 1440, "--save-state", "1270:card.state",
                  "--present-every", "20", "--present-scale", "1", "--present-out", "story.png")
    expect((frames[860][profile], frames[860][timer]), (73, 168), "intro card")
    expect((frames[1260][0x422], frames[1260][profile]), (2, 73), "reordered mission")
    expect(frames[1440][timer], 255, "automatic dismissal")
    expected_png = (tmp / "story_01280.png").read_bytes()
    select(5, 1)
    restored = play(cleared, 1271, 1280, "--load-state", "card.state",
                    "--present-scale", "1", "--present-out", "resumed.png")
    expect(restored[1280], frames[1280], "saved route, timer and machine state")
    expect((tmp / "resumed.png").read_bytes() == expected_png, True, "saved caption pixels")
    hidden = play(cleared + "1276 2:SELECT\n1280 2:-\n", 1271, 1280,
                  "--load-state", "card.state", "--present-scale", "1", "--present-out", "hidden.png")
    expect((hidden[1280][timer], hidden[1280][profile]), (255, 73), "P2 dismisses the card")
    expect((tmp / "hidden.png").read_bytes() != expected_png, True, "caption changes the picture")
    expect(hidden[1280][0x422], 2, "caption dismissal preserves destination")

    other = play(cleared, 1250, 1310)[1310]
    expect((other[0x422], other[profile], other[timer]), (1, 0, 0), "P2 alone uses the shared route")
    select(1, 5)
    missing = play(FIGHT + "1219 POKE 0444 FE\n1220 POKE 0034 C1\n", 1250, 1310)[1310]
    expect((missing[0x422], missing[timer]), (1, 0), "missing saved version falls back to native")
    old = play(FIGHT + "1219 POKE 0444 00\n1220 POKE 0034 C1\n", 1250, 1310)[1310]
    expect((old[0x422], old[timer]), (1, 0), "v2.4 save with absent key")

    select(1, 5)
    transition = cleared + "2180 POKE 0034 C1\n"
    card = play(transition, 2220, 2220, "--present-scale", "1", "--present-out", "spanish.png")[2220]
    expect(card[0x422], 3, "next scene after the reordered area")
    expect(0 < card[timer] <= 150, True, "Spanish caption accepted")
    clip = play(transition + "2215 POKE 0445 FF\n", 2220, 2220,
                "--present-scale", "1", "--present-out", "spanish-dismissed.png")[2220]
    expect(clip[timer], 255, "Spanish caption hidden")
    expect((tmp / "spanish.png").read_bytes() != (tmp / "spanish-dismissed.png").read_bytes(),
           True, "Spanish caption pixels")

    select(1, 0, 6)
    lose = NEW_GAME + "950 LEFT\n1650 -\n"
    ram = play(lose, 1950, 1950, "--save-state", "1950:over.state")[1950]
    expect((ram[0x422], ram[0x432], ram[profile]), (6, 0, 73), "game over in alternate route")
    select(3, 0, 8)
    code = "".join(f"{f} {key}\n{f+6} -\n" for f, key in
                   zip(range(1980, 2120, 20), "UP DOWN LEFT RIGHT B A A".split()))
    for suffix, expected in ((code + "2300 START\n2310 -\n2400 START\n2410 -\n", (6, 1, 73)),
                             ("2300 START\n2310 -\n", (12, 3, 0))):
        ram = play(lose + suffix, 2500, 2500, "--load-state", "over.state")[2500]
        expect((ram[0x422], ram[0x438], ram[profile]), expected, "Continue preserves the version")
    select(1, 0, 9)
    route = NEW_GAME + "1500 POKE 0422 0E\n1501 POKE 0034 01\n"
    ending = play(route, 1530, 1830)
    expect(all(r[0x422] == 15 and r[0x35] & 1 for r in ending.values()), True, "epilogue reached")
    expect(0 < ending[1530][timer] <= 210, True, "epilogue caption")
    expect(ending[1830][timer], 255, "epilogue expires")
    print("PASS original captions, P1 profile, load, dismiss, fallback, Continue and epilogue")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stock_exe", type=Path)
    parser.add_argument("fixture_exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-story-") as work:
        check(args.stock_exe.resolve(strict=True), args.fixture_exe.resolve(strict=True),
              args.rom.resolve(strict=True), Path(work))
    with tempfile.TemporaryDirectory(prefix="dd2-story-cards-") as work:
        check_cards(args.fixture_exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
