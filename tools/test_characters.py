"""Run the six character milestones against a compiled DD2 USA Rev 1 host."""

import argparse
import hashlib
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

from test_fixed_attacks import ROOT, START, STOCK_SHA256, TWO_PLAYERS, expect, read_frames
from test_level_select import NEW_GAME, COOP

# Each row gives the attack state and the target position on the first street.
# In 2P B, the second player is a stable target. Chin crosses lanes during his flip.
FIGHT = TWO_PLAYERS.replace("840 START", "805 DOWN\n811 -\n840 START")
ATTACKS = {
    1: ((0x2D, 60, 64), (0x31, 60, 64), (0x3C, 58, 64)),
    2: ((0x3E, 60, 64), (0x34, 60, 64), (0x48, 40, 100)),
    3: ((0x2D, 60, 64), (0x31, 60, 64), (0x47, 79, 64)),
    4: ((0x2D, 60, 64), (0x47, 77, 64), (0x3D, 58, 64)),
    5: ((0x2D, 60, 64), (0x3D, 60, 64), (0x47, 79, 64)),
    6: ((0x2D, 60, 64), (0x32, 60, 64), (0x47, 79, 64)),
}


def harness(exe, rom, tmp):
    for name in ("dd2.characters", "dd2.levels"):
        path = Path("mods/packages") / name / "1.0.0/manifest.toml"
        (tmp / path).parent.mkdir(parents=True)
        shutil.copyfile(exe.parent / path, tmp / path)

    def select(p1, p2, mission=1, enabled=True):
        (tmp / "mods/state.toml").write_text(
            'format_version = 1\n[[package]]\nid = "dd2.characters"\nversion = "1.0.0"\n'
            '[[package]]\nid = "dd2.levels"\nversion = "1.0.0"\n'
            '[[feature]]\npackage_id = "dd2.characters"\nid = "character-select"\n'
            f'enabled = {str(enabled).lower()}\n[feature.values]\nplayer-1 = "{p1}"\nplayer-2 = "{p2}"\n'
            '[[feature]]\npackage_id = "dd2.levels"\nid = "level-select"\n'
            f'enabled = {str(mission != 1).lower()}\n[feature.values]\nmission = "{mission}"\n',
            encoding="ascii")

    def play(route, first, end, *args):
        (tmp / "input.txt").write_text(route, encoding="ascii")
        result = subprocess.run(
            [exe, rom, "--ram-init", "zeros", "--mods-root", "mods", "--input", "input.txt",
             "--frames", str(end + 1), "--frame-log", "frames.bin", "--frame-log-frames",
             f"{first}:{end}", *args], cwd=tmp, capture_output=True, timeout=120,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])
        frames = read_frames(tmp / "frames.bin")
        expect(list(frames), list(range(first, end + 1)), "logged frame range")
        return frames

    return select, play


def check(exe, rom, tmp, gallery=None):
    select, play = harness(exe, rom, tmp)
    select(3, 5, enabled=False)
    play((ROOT / "route.txt").read_text(encoding="ascii"), 2999, 2999, "--hash-out", "hash.txt")
    data = (tmp / "hash.txt").read_text(encoding="ascii").encode()
    expect(hashlib.sha256(data).hexdigest(), STOCK_SHA256, "disabled character selection")
    print("PASS disabled selector matches stock for 3000 frames", flush=True)

    # Change only the stored identity on a diagnostic run. The game draws
    # each panel from its current sprite list and the active cartridge.
    select(0, 0)
    route = START + "".join(f"{1044 + i * 10} POKE 0438 {i + 1:02X}\n" for i in range(6))
    play(route, 1040, 1105, "--character-gallery", "--present-scale", "4",
         "--present-out", "gallery.png")
    png = (tmp / "gallery.png").read_bytes()
    expect(struct.unpack(">II", png[16:24]), (1344, 300), "complete six-player gallery")
    if gallery:
        gallery.write_bytes(png)
    print("PASS native six-character palette capture", flush=True)

    pictures = set()
    for p1, attacks in ATTACKS.items():
        p2 = 7 - p1
        select(p1, p2)
        frames = play(TWO_PLAYERS + "1150 LEFT\n1162 -\n1180 2:A\n1185 2:-\n",
                      1040, 1600, "--save-state", "1100:pair.state")
        expect({tuple(r[0x435:0x43A]) for r in frames.values()},
               {(2, 0xD2, 0x2D, p1, p2)}, f"persistent pair {p1}/{p2}")
        expect(ATTACKS[p2][0][0] in {r[0x44] & 0x7F for r in frames.values()}, True, "P2 attack")
        for n in range(1040, 1150):
            a, b, c, d = frames[n][0x43E:0x442]
            expect(0 <= a < b <= 64 and 0 <= c < d <= 64 and (b <= c or d <= a),
                   True, f"disjoint displayed slots at frame {n}")
        select(p2, p1)
        restored = play(TWO_PLAYERS, 1120, 1120, "--load-state", "pair.state")[1120]
        expect(tuple(restored[0x438:0x43A]), (p1, p2), "save overrides next game's choices")

        select(p1, 0)
        play(FIGHT, 1035, 1035, "--save-state", "1035:fight.state", "--present-out", "pair.png")
        pictures.add((tmp / "pair.png").read_bytes())
        for key, (state, x, y) in zip(("A", "B", "UP+A"), attacks):
            route = FIGHT + f"1040 POKE 0093 {y:02X}\n1040 POKE 0078 {x:02X}\n1050 {key}\n1055 -\n"
            frames = play(route, 1040, 1185, "--load-state", "fight.state")
            label = f"{p1} {key}"
            expect(frames[1040][0x34], 0xC0, "two players B")
            expect(state in {r[0x43] & 0x7F for r in frames.values()}, True, label + " state")
            expect(min(r[0x41F] for r in frames.values()) < frames[1040][0x41F], True, label + " damage")
            expect(any(r[0x43] & 0x7F == 0 for n, r in frames.items() if n >= 1110), True, label + " recovery")
        print(f"PASS {p1} pair, save, three hits and recovery", flush=True)
    expect(len(pictures), 6, "six distinct player presentations")

    select(42, 5)
    ram = play(START, 1100, 1100)[1100]
    expect(tuple(ram[0x438:0x43A]), (0, 0), "invalid P1 and absent P2")
    for p1, p2, mission, difficulty, area in ((1, 0, 3, 0, 3), (0, 5, 8, 1, 13)):
        select(p1, p2, mission)
        route = (COOP if p2 else NEW_GAME) + f"1039 POKE 0435 {difficulty:02X}\n1040 POKE 0034 {0x81 if p2 else 1:02X}\n"
        ram = play(route, 2649, 2649)[2649]
        expect((ram[0x422], ram[0x435], ram[0x438], ram[0x439]),
               (area, difficulty, p1, p2), f"unlock after Mission {mission}")
    print("PASS invalid choice, single-player isolation and both difficulty gates", flush=True)

    select(4, 0, 6)
    lose = NEW_GAME + "950 LEFT\n1650 -\n"
    ram = play(lose, 1950, 1950, "--save-state", "1950:over.state")[1950]
    expect((ram[0x422], ram[0x432]), (6, 0), "Game Over")
    select(5, 0, 8)
    code = "".join(f"{f} {key}\n{f+6} -\n" for f, key in
                   zip(range(1980, 2120, 20), "UP DOWN LEFT RIGHT B A A".split()))
    for suffix, expected in ((code + "2300 START\n2310 -\n2400 START\n2410 -\n", (6, 4)),
                             ("2300 START\n2310 -\n", (12, 5))):
        ram = play(lose + suffix, 2500, 2500, "--load-state", "over.state")[2500]
        expect((ram[0x422], ram[0x438]), expected, "continue vs new game")
    print("PASS continue preserves character and new game applies the next choice")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--gallery", type=Path, help="Write the six-character game render as PNG")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-characters-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work), args.gallery)
