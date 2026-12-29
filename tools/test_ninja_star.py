"""Exercise the playable Ninja's native star projectile on USA Rev 1."""

import argparse
from pathlib import Path
import shutil
import tempfile

from test_abobo_intro import read_rgb
from test_character_frames import SAVE, spawn
from test_character_pairs import pokes
from test_character_palettes import CASES
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, START, TWO_PLAYERS, expect
from test_ninja_speed import clear_street
from test_widescreen_fallback import UNCROPPED, feature_state, stage


STAR = 0x19
GROUND = (0x4D, 0x68, 0x11)
AIR = (0x0C, 0x78, 0x21)
FIRST, LAST = 1040, 1250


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


def cast_route(mode, player, left, button, x=128, target=180, same_lane=False):
    partner = 1-player
    setup = {0x77+player: x, 0x77+partner: target, 0x92+player: 64,
             0x92+partner: 64 if same_lane else 98, 0x63+player: 128 if left else 0}
    pad = "2:" if player else ""
    clear = {0x3E: 0, 0x3F: 0, 0x425: 0, 0x426: 0}
    quiet = "".join(pokes(n, clear) for n in range(FIRST, LAST+1))
    return mode + pokes(FIRST, setup) + quiet + f"1050 {pad}{button}\n1070 {pad}-\n"


def ordered(route):
    return "".join(sorted(route.splitlines(keepends=True), key=lambda line: int(line.split()[0])))


def coordinate(ram, lo, hi, actor):
    value = ram[lo+actor] | (ram[hi+actor] << 8)
    return value if value < 0x8000 else value - 0x10000


def flight(frames, player, move, left, label):
    cast, state, pose = move
    expect(cast in {r[0x43+player] & 127 for r in frames.values()}, True, label + " command")
    active = [(n, s, r) for n, r in frames.items() for s in stars(r) if r[0x43+s] & 127 == state]
    expect(bool(active), True, label + " native flight")
    _, slot, first = active[0]
    expect({(s, r[0x44A+s]) for _, s, r in active}, {(slot, player)}, label + " correct owner")
    expect(first[0xC7+player] & 127, pose, label + " native release pose")
    expect({r[0x30F+s] for _, s, r in active}, {0xC0 if left else 0x40}, label + " direction")
    expect({r[0x92+s] for _, s, r in active}, {64}, label + " empty lane")
    expect(stars(frames[LAST]), set(), label + " recycled slot")
    expect((frames[LAST][0x43+player] & 127, frames[LAST][0xAD+player]), (0, 0), label + " recovered")
    xs = [coordinate(r, 0x77, 0x80, s) for _, s, r in active]
    heights = [coordinate(r, 0xAD, 0xB6, s) for _, s, r in active]
    expect(len(set(xs)) > 1 and xs == sorted(xs, reverse=left), True, label + " no X wrap")
    if move == GROUND:
        expect(set(heights), {16}, label + " flat height")
        expect({r[0x316+s] for _, s, r in active}, {16}, label + " native speed")
    else:
        expect(95 <= heights[0] <= 105 and min(heights) < 35, True, label + " descends from the jump")
        expect({r[0xC7+s] & 127 for _, s, r in active}, {3, 4}, label + " projectile spin")
    return xs


def wide_edges(exe, tmp, select, play):
    stage(exe, tmp / "mods")
    select(0, 0)
    with (tmp / "mods/state.toml").open("a", encoding="ascii") as out:
        out.write(feature_state(True))
    geometry = (*UNCROPPED, "--char-smooth", "0")
    approach = START + "1040 RIGHT\n" + clear_street(1040, 1364)
    arena = play(approach, 1525, 1525, *geometry, "--save-state", "1525:roper.state")[1525]
    expect((coordinate(arena, 0xD0, 0xD1, 0), arena[0x423], arena[0xC1]), (255, 3, 3), "Roper arena")
    for left, start_x, x in ((True, 271, 272), (False, 494, 494)):
        # Reach the arena with Billy at stock speed, then select the Ninja in the fixture.
        setup = {0x438: 3, 0x77: start_x & 255, 0x80: start_x >> 8, 0x92: 76, 0x9B: 0,
                 0xAD: 0, 0xB6: 0, 0x63: 128 if left else 0, 0x43: 0, 0x4A: 0, 0x94: 102, 0x95: 106}
        scene = "1526 -\n" + pokes(1526, setup)
        for n in (1548, 1554):
            for button, name in (("UP+A", "edge.png"), ("-", "empty.png")):
                route = scene + f"1533 {button}\n1544 -\n"
                ram = play(route, n, n, *geometry, "--load-state", "roper.state", "--present-out", name)[n]
                expect((coordinate(ram, 0xD0, 0xD1, 0), coordinate(ram, 0x77, 0x80, 0)),
                       (255, x), "camera and original movement limit")
                if button == "UP+A":
                    shot = next(iter(stars(ram)))
                    world_x = coordinate(ram, 0x77, 0x80, shot)
                    expect(world_x < 255 if left else world_x >= 511, True, "star beyond 4:3")
            with_star = read_rgb(tmp / "edge.png", (426, 240))
            without = read_rgb(tmp / "empty.png", (426, 240))
            columns = range(85) if left else range(341, 426)
            pixels = sum(with_star[y][col] != without[y][col] for y in range(139, 174) for col in columns)
            # The eight opaque pixels include dark pixels that can match the terrain.
            expect(6 <= pixels <= 8, True, f"native shuriken beyond the OAM edge {x} at {n}: {pixels} pixels")
        setup[0x63] ^= 128  # Face inward so the high jump pushes back against the limit.
        # Keep the live wave and its camera lock while preventing a late hit during landing.
        opponents = {0x45: 0x16, 0x46: 0x16, 0x4C: 0, 0x4D: 0,
                     0x79: 0x84, 0x7A: 0x9E, 0x82: 1, 0x83: 1, 0x94: 102, 0x95: 106}
        guard = "".join(pokes(n, opponents) for n in range(1527, 1641))
        jump = ordered("1526 -\n" + pokes(1526, setup) + guard + "1533 UP+B\n1544 -\n")
        frames = play(jump, 1533, 1640, *geometry, "--load-state", "roper.state")
        expect({coordinate(r, 0xD0, 0xD1, 0) for r in frames.values()}, {255}, "air attack keeps the camera lock")
        expect(any(r[0x43+slot] & 127 == 0x78 for r in frames.values() for slot in stars(r)),
               True, "air release at the locked edge")
        end = frames[1640]
        expect((end[0x43] & 127, end[0xAD]), (0, 0), "recovery from air attack at the locked edge")
        expect(abs(coordinate(end, 0x77, 0x80, 0) - x) <= 1, True, "landing at the locked edge")
    print("PASS complete shuriken at both locked-camera limits", flush=True)


def native_enemy(select, play):
    route, _ = spawn(CASES[2], select, play)
    frames = play(route, SAVE+1, 1770, "--load-state", "scene.state")
    for move, owner in ((GROUND, 2), (AIR, 3)):
        _, state, pose = move
        _, slot, ram = next((n, s, r) for n, r in frames.items() for s in stars(r)
                            if r[0x43+s] & 127 == state and r[0x44A+s] == owner)
        if move == GROUND:
            expect((ram[0xAD+slot], ram[0x316+slot]), (16, 16), "enemy ground reference")
        else:
            expect((ram[0x43+owner] & 127, ram[0xC7+owner] & 127), (0x0C, pose), "enemy air reference")
            expect(95 <= ram[0xAD+slot] <= 105, True, "enemy releases at peak height")
    print("PASS Mission 8 enemy Ninja ground and air references", flush=True)


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    native_enemy(select, play)
    for p in (0, 1):
        for left in (False, True):
            for fixed in (False, True):
                for button, move in (("A", GROUND), ("B", AIR)):
                    select(*((0, 3) if p else (3, 0)))
                    if fixed:
                        add_fixed_controls(exe, tmp)
                    label = f"Ninja P{p+1} {left=} {fixed=} {button}"
                    route = cast_route(FIGHT, p, left, "UP+" + button)
                    frames = play(route, FIRST, LAST)
                    xs = flight(frames, p, move, left, label)
                    if move == GROUND:
                        expect(abs(xs[-1] - 128) >= 100, True, label + " medium-distance reach")
                    expect(min(r[0x41E+p] for r in frames.values()), 127, label + " owner stays safe")
        print(f"PASS P{p+1} both buttons and directions, with either control scheme", flush=True)

    select(3, 0)
    for button, x, target in (("A", 90, 175), ("B", 135, 115)):
        for mode, hp in ((TWO_PLAYERS, 127), (FIGHT, 121)):
            route = cast_route(mode, 0, False, "UP+" + button, x, target, same_lane=True)
            frames = play(route, FIRST, LAST)
            expect(any(stars(r) for r in frames.values()), True, "star with partner in range")
            expect(min(r[0x41F] for r in frames.values()), hp, "native friendly-fire rules " + button)
            expect(stars(frames[LAST]), set(), "star recycles its slot")
    # Let the Mission 1 wave spawn and approach under its own AI.
    route = TWO_PLAYERS + pokes(1040, {0x77: 79, 0x92: 61, 0x78: 62, 0x93: 91})
    route += "1152 UP+A\n1160 -\n"
    frames = play(route, 1150, 1200)
    expect(frames[1150][0xC2], 2, "native Williams target")
    expect(frames[1150][0x421], 17, "enemy health before shot")
    expect(min(r[0x421] for r in frames.values()), 11, "star damages enemy")
    for button in ("UP", "A", "UP+A+B"):
        frames = play(cast_route(FIGHT, 0, False, button), FIRST, LAST)
        expect(any(stars(r) for r in frames.values()), False, button + " does not throw")

    # Two real weapon slots are shared. A full rack must survive the cast.
    weapons = {0x40: 0xA2, 0x41: 0xA2, 0x47: 0x65, 0x48: 0x65, 0x4E: 0x20, 0x4F: 0x20,
               0xC3: 0x12, 0xC4: 0x17, 0x7B: 170, 0x7C: 186, 0x96: 90, 0x97: 90}
    occupied = "".join(pokes(n, weapons) for n in range(1055, 1086))
    for button in ("A", "B"):
        frames = play(ordered(cast_route(FIGHT, 0, False, "UP+" + button) + occupied), FIRST, LAST)
        expect(any(stars(r) for r in frames.values()), False, "no free slot " + button)
        expect(tuple(frames[1090][0xC3:0xC5]), (0x12, 0x17), "existing weapons retained")
        expect(frames[LAST][0x43] & 127, 0, "full rack recovers")

    select(3, 3)
    route = cast_route(FIGHT, 0, False, "UP+A", x=80, target=130)
    route = ordered(route + "1050 2:UP+B\n1070 2:-\n")
    frames = play(route, FIRST, LAST, "--save-state", "1058:casting.state")
    expect(any({r[0x44A+s] for s in stars(r)} == {0, 1} for r in frames.values()), True,
           "simultaneous casts claim separate slots")
    restored = play(route, 1059, LAST, "--load-state", "casting.state")
    expect(restored, {n: frames[n] for n in restored}, "pending throws survive save and load")
    play(route, FIRST, LAST, "--save-state", "1085:air.state")
    restored = play(route, 1086, LAST, "--load-state", "air.state")
    expect(restored, {n: frames[n] for n in restored}, "active throws survive save and load")
    geometry = (*UNCROPPED, "--char-smooth", "0")
    play(route, 1090, 1090, *geometry, "--present-out", "flight.png")
    play(route, 1090, 1090, *geometry, "--load-state", "air.state", "--present-out", "restored.png")
    expect((tmp / "restored.png").read_bytes(), (tmp / "flight.png").read_bytes(), "restored projectile pixels")
    print("PASS enemy hit, co-op rules, occupied slots and reloading both attacks", flush=True)

    select(3, 0)
    for x in (16, 239):
        for left in (True, False):
            for button, move in (("A", GROUND), ("B", AIR)):
                label = f"X={x}, left={left}, {button}"
                frames = play(cast_route(FIGHT, 0, left, "UP+" + button, x=x), FIRST, LAST)
                xs = flight(frames, 0, move, left, label)
                if move == GROUND and ((x == 16 and left) or (x == 239 and not left)):
                    expect(min(xs) < -48 if left else max(xs) > 304, True, label + " extended flight without wrap")
                relative_x = [coordinate(r, 0x77, 0x80, 0) - coordinate(r, 0xD0, 0xD1, 0) for r in frames.values()]
                expect(min(relative_x) >= 11 and max(relative_x) <= 244, True, label + " within native camera limits")
    wide_edges(exe, tmp, select, play)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-ninja-star-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
