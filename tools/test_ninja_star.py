"""Exercise the playable Ninja's native star projectile on USA Rev 1."""

import argparse
from pathlib import Path
import shutil
import tempfile

from test_character_frames import records
from test_character_pairs import pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, TWO_PLAYERS, expect


CAST = 0x42
STAR = 0x19
FLIGHT = 0x78


def stars(ram):
    return {slot for slot in (4, 5)
            if ram[0x3C+slot] & 0x80 and ram[0xBF+slot] == STAR}


def add_fixed_controls(exe, tmp):
    manifest = Path("mods/packages/dd2.controls/1.0.0/manifest.toml")
    (tmp / manifest).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(exe.parent / manifest, tmp / manifest)
    with (tmp / "mods/state.toml").open("a", encoding="ascii") as out:
        out.write('\n[[package]]\nid = "dd2.controls"\nversion = "1.0.0"\n'
                  '\n[[feature]]\npackage_id = "dd2.controls"\nid = "fixed-attacks"\nenabled = true\n')


def cast_route(mode, player, left, button):
    partner = 1-player
    target = 56 if left else 136
    setup = {0x77+player: 96, 0x77+partner: target, 0x92+player: 64,
             0x92+partner: 64, 0x63+player: 128 if left else 0,
             0x3E: 0, 0x3F: 0}
    pad = "2:" if player else ""
    return mode + pokes(1040, setup) + f"1050 {pad}{button}\n1070 {pad}-\n"


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    tiles = set()
    for p in (0, 1):
        for left in (False, True):
            for fixed in (False, True):
                for button in ("A", "B"):
                    select(*((0, 3) if p else (3, 0)))
                    if fixed:
                        add_fixed_controls(exe, tmp)
                    label = f"Ninja P{p+1} {left=} {fixed=} {button}"
                    route = cast_route(FIGHT, p, left, "UP+" + button)
                    frames = play(route, 1040, 1140)
                    expect(CAST in {r[0x43+p] & 127 for r in frames.values()}, True, label + " cast")
                    active = [(n, s, r) for n, r in frames.items() for s in stars(r)
                              if (r[0x43+s] & 127) == FLIGHT]
                    expect(bool(active), True, label + " native flight state")
                    n, slot, first = active[0]
                    expect({s for _, s, _ in active}, {slot}, label + " one weapon slot")
                    expect({r[0x44A+s] for _, s, r in active}, {p}, label + " owner")
                    expect(first[0xC7+p] & 127, 0x11, label + " released on throw pose")
                    expect({r[0x92+s] for _, s, r in active}, {64}, label + " straight lane")
                    xs = [r[0x77+s] for _, s, r in active]
                    expect(xs[0] < 96 if left else xs[0] > 96, True, label + " spawns ahead")
                    expect(len(set(xs)) > 1 and xs == sorted(xs, reverse=left), True, label + " advances")
                    expect(min(r[0x41E+1-p] for r in frames.values()), 121, label + " native star damage in 2P B")
                    expect(min(r[0x41E+p] for r in frames.values()), 127, label + " owner stays safe")
                    expect(stars(frames[1140]), set(), label + " recycled slot")
                    expect(frames[1140][0x43+p] & 127, 0, label + " recovered")
                    for frame, _, oam, _ in records(tmp, 1040, 1140):
                        if frame >= n:
                            tiles.update(piece[1] for piece in oam if piece[0] < 239 and piece[1] in (0xFE, 0xFF))
        print(f"PASS P{p+1} both buttons and directions, with either control scheme", flush=True)

    select(3, 0)
    route = cast_route(TWO_PLAYERS, 0, False, "UP+A")
    frames = play(route, 1040, 1140)
    expect(any(stars(r) for r in frames.values()), True, "star in 2P A")
    expect(min(r[0x41F] for r in frames.values()), 127, "no friendly fire in 2P A")
    expect(stars(frames[1140]), set(), "missed star recycles its slot")
    # Let the Mission 1 wave spawn and approach under its own AI.
    route = TWO_PLAYERS + pokes(1040, {0x77: 79, 0x92: 61, 0x78: 62, 0x93: 91})
    route += "1152 UP+A\n1160 -\n"
    frames = play(route, 1150, 1200)
    expect(frames[1150][0xC2], 2, "native Williams target")
    expect(frames[1150][0x421], 17, "enemy health before shot")
    expect(min(r[0x421] for r in frames.values()), 11, "star damages enemy")
    for button in ("UP", "A", "UP+A+B"):
        frames = play(cast_route(FIGHT, 0, False, button), 1040, 1140)
        expect(any(stars(r) for r in frames.values()), False, button + " does not throw")

    # Two real weapon slots are shared. A full rack must survive the cast.
    occupied = pokes(1041, {0x40: 0x82, 0x41: 0x82, 0x47: 0x65, 0x48: 0x65,
                            0xC3: 0x12, 0xC4: 0x17, 0x7B: 170, 0x7C: 186,
                            0x96: 90, 0x97: 90})
    frames = play(cast_route(FIGHT, 0, False, "UP+A") + occupied, 1040, 1140)
    expect(any(stars(r) for r in frames.values()), False, "no free slot")
    expect(tuple(frames[1090][0xC3:0xC5]), (0x12, 0x17), "existing weapons retained")
    expect(frames[1140][0x43] & 127, 0, "full rack recovers")

    select(3, 3)
    route = FIGHT + pokes(1040, {0x77: 80, 0x78: 100, 0x92: 62, 0x93: 86, 0x3E: 0, 0x3F: 0})
    route += "1050 UP+A\n1050 2:UP+B\n1070 -\n1070 2:-\n"
    frames = play(route, 1040, 1140, "--save-state", "1058:casting.state")
    expect(any({r[0x44A+s] for s in stars(r)} == {0, 1} for r in frames.values()), True,
           "simultaneous casts claim separate slots")
    restored = play(route, 1059, 1140, "--load-state", "casting.state")
    expect(restored, {n: frames[n] for n in restored}, "pending throws survive save and load")
    expect(tiles, {0xFE, 0xFF}, "both native spinning tiles drawn")
    print("PASS native sprites, enemy hits, co-op rules and occupied weapon slots", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-ninja-star-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
