"""Compare the playable Ninja's world movement with the USA Rev 1 enemy."""

import argparse
from pathlib import Path
import tempfile

from test_character_frames import ENEMY, SAVE, records, spawn
from test_character_palettes import CASES
from test_character_pairs import pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, START, expect


NINJA = 3
WALK = 1
DIRECTIONS = {
    "RIGHT": (1, 0), "LEFT": (-1, 0), "UP": (0, 1), "DOWN": (0, -1),
    "UP+RIGHT": (1, 1), "UP+LEFT": (-1, 1),
    "DOWN+RIGHT": (1, -1), "DOWN+LEFT": (-1, -1),
}


def position(ram, actor):
    # World coordinates in 1/256-pixel units, independent of the camera.
    return tuple((ram[hi+actor] << 16) | (ram[lo+actor] << 8) | ram[frac+actor]
                 for hi, lo, frac in ((0x80, 0x77, 0xA4), (0x9B, 0x92, 0x89)))


def delta(previous, current, actor):
    return tuple(b - a for a, b in zip(position(previous, actor), position(current, actor)))


def clear_street(first, end):
    flags = {a: 0 for a in (0x3E, 0x3F, 0x40, 0x41, 0x42, 0x425, 0x426)}
    return "".join(pokes(n, flags) for n in range(first, end+1, 4))


def ninja_ladder_route(player, stop, turn=None):
    # Turn up at the real ladder entrance at world X $02C8.
    pad = "2:" if player else ""
    approach = 1583 if player else 1371
    start = FIGHT + "1040 RIGHT\n1040 2:RIGHT\n" if player else START + "1040 RIGHT\n"
    keys = f"{approach} {pad}UP\n"
    if turn is not None:
        keys += f"{turn+12} {pad}DOWN\n{turn+40} {pad}-\n"
    return start + keys + clear_street(1040, stop)


def native_step(select, play):
    route, _ = spawn(CASES[NINJA-1], select, play)
    frames = play(route, SAVE+1, SAVE+820, "--load-state", "scene.state")
    steps = []
    for n in range(SAVE+2, SAVE+821):
        before, after = frames[n-1], frames[n]
        if (after[0xC1] == 0x0F and before[0x45] == after[0x45] == 0x82
                and before[0x311] == after[0x311] == 0xC0):
            step = delta(before, after, ENEMY)
            if step != (0, 0):
                steps.append(step)
    expect(len(steps) >= 15, True, "native enemy ran left under its own AI")
    expect(set(steps), {(-1020, 0)}, "original Ninja nonzero displacement per tick")
    return -steps[0][0]


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    enemy_step = native_step(select, play)
    first, release, end = 1040, 1060, 1080
    for ninja in (0, 1):
        select(*((NINJA, 0) if ninja == 0 else (0, NINJA)))
        for direction, (dx, dy) in DIRECTIONS.items():
            # Start away from the lane boundary in the direction under test.
            y = 0x51 - dy*9
            setup = pokes(first, {0x77: 0x60, 0x78: 0x90, 0x92: y, 0x93: y+2})
            route = FIGHT + setup + f"{first} {direction}\n{first} 2:{direction}\n{release} -\n{release} 2:-\n"
            resume = ("--save-state", "1050:ninja-speed.state") if direction == "RIGHT" else ()
            frames = play(route, first, end, *resume)
            for p in (0, 1):
                label = f"Ninja in P{ninja+1}, P{p+1} {direction}"
                unit = 724 if dx and dy else enemy_step
                scale = 1 if p == ninja else 2
                expect({frames[n][0x43+p] & 127 for n in range(first+4, release)}, {WALK}, label)
                actual = [delta(frames[n-1], frames[n], p) for n in range(first+4, release)]
                expected = (dx*unit//scale, dy*unit//scale)
                expect(set(actual), {(0, 0), expected}, label + " world displacement")
                expect(actual.count(expected), len(actual)//2, label + " 30 Hz movement cadence")
                expect(len({position(frames[n], p) for n in range(end-5, end+1)}), 1,
                       label + " comes to rest")
            if resume:
                restored = play(route, 1051, end, "--load-state", "ninja-speed.state")
                expect(restored, {n: frames[n] for n in restored}, "save resumes run and release")
        print(f"PASS Ninja P{ninja+1} matches the enemy in eight directions, partner walks normally", flush=True)

    select(NINJA, NINJA)
    setup = pokes(first, {0x77: 0x60, 0x78: 0x90, 0x92: 0x51, 0x93: 0x53})
    edge_end = 1180
    empty_street = clear_street(first, edge_end)
    for direction, axis, edge, rendered in (("UP", 1, 112, {96, 97}), ("DOWN", 1, 52, {156, 157}),
                                           ("LEFT", 0, 16, {0, 1})):
        route = FIGHT + setup + f"{first} {direction}\n{first} 2:{direction}\n" + empty_street
        frames = play(route, first, edge_end)
        visible = [set(), set()]
        for n, _, oam, ram in records(tmp, first, edge_end):
            if n < edge_end-15:
                continue
            for p in (0, 1):
                lo, hi = ram[0x43E+2*p:0x440+2*p]
                visible[p].add(min(piece[0 if axis else 3] for piece in oam[lo:hi] if piece[0] < 239))
        for p in (0, 1):
            # RAM on the intermediate frame can show the provisional step.
            # The rendered sprite must stay inside the boundary on every frame.
            expect({position(frames[n], p)[axis] // 256 for n in range(edge_end-14, edge_end+1, 2)},
                   {edge}, f"P{p+1} stops at the original Mission 1 {direction} boundary")
            expect(visible[p] <= rendered, True, f"P{p+1} visible {direction} boundary {visible[p]}")
    frames = play(FIGHT + setup + f"{first} RIGHT\n{first} 2:RIGHT\n" + empty_street, first, edge_end)
    expect(int.from_bytes(frames[edge_end][0xD0:0xD2], "little") > 0, True, "camera scrolls during a run")
    print("PASS Mission 1 boundaries and camera in a sustained run", flush=True)

    for p in (0, 1):
        select(*((0, NINJA) if p else (NINJA, 0)))
        frames = play(ninja_ladder_route(p, 1700), 1300, 1700)
        entries = [n for n, ram in frames.items() if (ram[0x43+p] & 127) == 3]
        expect(bool(entries), True, f"P{p+1} enters the Mission 1 ladder after running")
        expect(position(frames[entries[0]], p)[0] // 256, 0x2C8, f"P{p+1} snaps to the ladder")
    print("PASS both slots can enter the original Mission 1 ladder from a run", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-ninja-speed-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
