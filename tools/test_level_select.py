"""DD2 USA Rev 1 level-select regression tests using temporary profiles."""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import tempfile

from test_fixed_attacks import ROOT, START, TWO_PLAYERS, STOCK_SHA256, expect, read_frames

# Mission numbers from the game's title cards and the corresponding area IDs.
AREAS = (0, 1, 2, 3, 5, 6, 7, 12, 13)
AREA, FLAGS, PLAYER_MODE = 0x422, 0x35, 0x34
# Later missions skip the prologue. A second Start there would pause gameplay.
NEW_GAME = START.split("1000 START")[0]
COOP = TWO_PLAYERS.split("1000 START")[0]


def check(exe, rom, tmp):
    for package in ("dd2.levels", "dd2.controls"):
        path = Path("mods/packages") / package / "1.0.0/manifest.toml"
        (tmp / path).parent.mkdir(parents=True)
        shutil.copyfile(exe.parent / path, tmp / path)

    def select(mission, enabled=True, controls=False):
        (tmp / "mods/state.toml").write_text(f"""format_version = 1
[[package]]
id = "dd2.levels"
version = "1.0.0"
[[package]]
id = "dd2.controls"
version = "1.0.0"
[[feature]]
package_id = "dd2.controls"
id = "fixed-attacks"
enabled = {str(controls).lower()}
[[feature]]
package_id = "dd2.levels"
id = "level-select"
enabled = {str(enabled).lower()}
[feature.values]
mission = "{mission}"
""", encoding="ascii")

    def run(route, end, *args):
        (tmp / "route.txt").write_text(route, encoding="ascii")
        result = subprocess.run(
            [exe, rom, "--ram-init", "zeros", "--mods-root", "mods", "--input",
             "route.txt", "--frames", str(end + 1), *args],
            cwd=tmp, capture_output=True, timeout=90,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
        )
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])

    def stock(case):
        run((ROOT / "route.txt").read_text(encoding="ascii"), 2999, "--hash-out", "hash.txt")
        data = (tmp / "hash.txt").read_text(encoding="ascii").encode()
        expect(hashlib.sha256(data).hexdigest(), STOCK_SHA256, case)
        print(f"PASS {case}, 3000 stock frames")

    def play(route, end, *args):
        run(route, end, "--frame-log", "frames.bin", "--frame-log-frames", f"{end}:{end}",
            "--screenshot", "screen.png", *args)
        return read_frames(tmp / "frames.bin")[end]

    stock("fresh profile")
    select(9, enabled=False)
    stock("disabled with Mission 9 saved")
    select(1)
    stock("enabled on Mission 1")

    pictures = set()
    for mission, area in enumerate(AREAS, 1):
        select(mission)
        extra = ("--save-state", "1030:playing.state") if mission == 5 else ()
        ram = play(START if mission == 1 else NEW_GAME, 1069, *extra)
        expect(ram[AREA], area, f"Mission {mission} area")
        expect(ram[FLAGS] & 0xC0, 0, "neither paused nor continuing")
        expect((ram[0x3C], ram[0x432], ram[0x435]), (0x80, 4, 1),
               f"Mission {mission} active player, lives and difficulty")
        pictures.add((tmp / "screen.png").read_bytes())
    expect(len(pictures), 9, "distinct opening pictures")
    print("PASS nine playable mission starts")

    select(8)
    ram = play(NEW_GAME, 1069, "--load-state", "playing.state")
    expect(ram[AREA], 5, "loading a Mission 5 save with Mission 8 selected")

    # Walk off the ledge in Mission 6 until Game Over. Change the setting,
    # then use the original continue code or let the game return to Start.
    select(6)
    lose = NEW_GAME + "950 LEFT\n1650 -\n"
    ram = play(lose, 1950, "--save-state", "1950:over.state")
    expect((ram[AREA], ram[0x432]), (6, 0), "Game Over in Mission 6")
    select(8)
    code = "".join(f"{f} {key}\n{f+6} -\n" for f, key in
                   zip(range(1980, 2120, 20), "UP DOWN LEFT RIGHT B A A".split()))
    load = ("--load-state", "over.state")
    resume = lose + code + "2300 START\n2310 -\n2400 START\n2410 -\n"
    ram = play(resume, 2500, *load)
    expect((ram[AREA], ram[0x432]), (6, 4), "continue takes priority")
    ram = play(lose + "2300 START\n2310 -\n", 2500, *load)
    expect((ram[AREA], ram[0x432]), (12, 4), "new game after Game Over")
    # Trigger only the completion flag. Let DD2 load the next area itself.
    select(2)
    expect(play(NEW_GAME + "1040 POKE 0034 01\n", 2649)[AREA], 2, "Mission 2 to 3")
    print("PASS save/load, continue, new game and simulated mission completion")

    select(5, controls=True)
    ram = play(COOP + "960 LEFT\n977 -\n990 A\n996 -\n", 992)
    expect((ram[AREA], ram[PLAYER_MODE] & 0x80, ram[0x3C], ram[0x3D]),
           (5, 0x80, 0x80, 0x80), "Mission 5 with both players active")
    expect((ram[0x63], ram[0x43] & 0x7F), (0x80, 0x2D), "left-facing fixed punch")
    print("PASS two players and simultaneous fixed attacks mod")
    select(42)
    expect(play(START, 1069)[AREA], 0, "invalid saved mission falls back to stock")
    print("PASS invalid choice")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-levels-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
