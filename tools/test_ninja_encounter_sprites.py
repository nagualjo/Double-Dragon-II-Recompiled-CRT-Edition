"""Verify the playable Ninja's projectile graphics across USA Rev 1 enemy encounters."""

import argparse
from dataclasses import dataclass
from pathlib import Path
import tempfile

from test_abobo_intro import read_rgb
from test_character_frames import records
from test_character_pairs import pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, expect
from test_ninja_star import coordinate


# Script types that install an enemy CHR page and object ID through the native loader.
ENCOUNTER_SCRIPTS = {0x00, 0x03, 0x09, 0x19}
MISSION_TABLE = 0x1992D
BANK_BASE = 0x10000
CHR_NINJA = 0x20000 + 0x56 * 0x400
POSES = ((0x68, 1, 0xFC), (0x78, 3, 0xFF), (0x78, 4, 0xFE))
GEOMETRY = ("--overscan", "0,0,0,0", "--smooth", "0", "--char-smooth", "0", "--present-scale", "1")
HOLD = 24


@dataclass(frozen=True)
class Encounter:
    area: int
    wave: int
    bank: int
    enemy: int


def encounters(cart):
    def word(offset):
        return int.from_bytes(cart[offset:offset+2], "little")

    areas = [word(MISSION_TABLE + 2*i) for i in range(15)]
    # The first wave record follows the last area's table.
    end = word(BANK_BASE + areas[0])
    for area, (start, stop) in enumerate(zip(areas, areas[1:] + [end])):
        for wave, p in enumerate(range(start, stop, 2)):
            script = BANK_BASE + word(BANK_BASE + p)
            if cart[script] in ENCOUNTER_SCRIPTS:
                yield Encounter(area, wave, cart[script+10], cart[script+11])


def area_seeds(select, play):
    select(3, 0)
    seeds = {}
    end = 1099
    route = FIGHT
    for area in range(15):
        state = f"area-{area}.state"
        previous = []
        if area:
            previous = ["--load-state", seeds[area-1][1]]
            route += (f"{end+1} POKE 0034 C1\n"
                      f"{end+1} HOLD_MIN 0432 04\n{end+1} HOLD_MIN 0433 04\n")
            end += 2000
        ram = play(route, end, end, *previous, "--save-state", f"{end}:{state}")[end]
        expect(ram[0x422], area, "native area entry")
        seeds[area] = (end, state)
    return seeds


def prepare(encounter, seed, play):
    end, state = seed
    n = end + 1
    before = {0x34: 0xC0, 0x423: (encounter.wave-1) & 255, 0x424: 0,
              0x425: 0, 0x426: 0, 0x3E: 0, 0x3F: 0}
    route = pokes(n, before)
    rows = play(route, n, n+20, "--load-state", state)
    matches = [(frame, ram) for frame, ram in rows.items()
               if (ram[0x422], ram[0x423], ram[0x499], ram[0xC1]) ==
                  (encounter.area, encounter.wave, encounter.bank, encounter.enemy)]
    expect(bool(matches), True, f"native CHR and enemy loaded for {encounter}")
    frame, ram = matches[0]
    play(route, frame, frame, "--load-state", state, "--save-state", f"{frame}:encounter.state")
    return frame, ram


def position(slot, x, y):
    return {0x77+slot: x & 255, 0x80+slot: x >> 8,
            0x92+slot: y & 255, 0x9B+slot: y >> 8,
            0xAD+slot: 0, 0xB6+slot: 0}


def pose_series(play, tmp, frame, ram, owner):
    camera_x = coordinate(ram, 0xD0, 0xD1, 0)
    camera_y = coordinate(ram, 0xD2, 0xD3, 0)
    sample = (frame // 8 + 2) * 8
    first, end = frame+1, sample + HOLD*len(POSES) - 8
    base = {0x34: 0xC0, 0x424: 0x0B, 0x3C: 0xA0, 0x3D: 0xA0, 0x3E: 0xA1, 0x3F: 0xA1,
            0x40: 0, 0x41: 0, 0x42: 0, 0x4E: 0x20, 0xC3: 0x19, 0x44E: owner}
    base.update(position(0, camera_x+40, camera_y+74))
    base.update(position(1, camera_x+68, camera_y+74))
    base.update(position(2, camera_x+212, camera_y+74))
    base.update(position(3, camera_x+230, camera_y+74))
    flags = ("--load-state", "encounter.state", *GEOMETRY, "--present-every", "8")
    label = f"{ram[0x422]:02X}-{ram[0x423]:02X}-{owner}"
    empty = "".join(pokes(n, base) for n in range(first, end+1))
    backdrop = play(empty, first, end, *flags, "--present-out", f"empty-{label}.png")
    route = []
    for n in range(first, end+1):
        state, pose, _ = POSES[max(0, (n+6-sample)//HOLD)]
        x = coordinate(backdrop[n], 0xD0, 0xD1, 0) + 140
        y = coordinate(backdrop[n], 0xD2, 0xD3, 0) + 94
        route.append(pokes(n, {**base, **position(4, x, y), 0x40: 0xA2, 0x47: 0x80 | state, 0xCB: pose}))
    play("".join(route), first, end, *flags, "--present-out", f"pose-{label}.png")
    results = {}
    for n, _, oam, row in records(tmp, first, end):
        if n < sample or n % 8:
            continue
        index = (n - sample) // HOLD
        _, _, tile = POSES[index]
        if tile in results:
            continue
        expect((row[0x499], row[0xC1]), (ram[0x499], ram[0xC1]), "capture keeps the encounter's actual bank")
        pieces = [o for o in oam if o[1] == tile and 118 <= o[3] <= 160 and 120 <= o[0] <= 154]
        if not pieces:
            continue  # An elevator update can hide OAM for one of the three samples.
        expect(len(pieces), 1, f"native object 19 projection for tile {tile:02X}")
        if owner < 2:
            lo, hi = row[0x5B7:0x5B9]
            expect((hi-lo, oam[lo]), (1, pieces[0]), "projectile owns its published OAM slot")
        oy, _, attr, ox = pieces[0]
        # Compare colors in tile order, even if native OAM flips the piece.
        coords = [(ox + (7-x if attr & 0x40 else x), oy + 1 + (7-y if attr & 0x80 else y))
                  for y in range(8) for x in range(8)]
        image = read_rgb(tmp / f"pose-{label}_{n:05}.png")
        background = read_rgb(tmp / f"empty-{label}_{n:05}.png")
        results[tile] = ([image[y][x] for x, y in coords], [background[y][x] for x, y in coords])
    expect(set(results), {tile for _, _, tile in POSES}, f"all three stable poses in {label}")
    return results


def opaque_pixels(cart, tile):
    start = CHR_NINJA + (tile & 0x7F)*16
    data = cart[start:start+16]
    return [(data[y] | data[y+8]) & (128 >> x) != 0 for y in range(8) for x in range(8)]


def street_bank_change(select, play, tmp, reference, opaque):
    select(3, 0)
    route = FIGHT + pokes(1040, {0x77: 88, 0x78: 210, 0x92: 64, 0x93: 98})
    route += "1050 UP+A\n1060 -\n" + pokes(1075, {0x34: 0xC0, 0x423: 2, 0x424: 0,
                                                   0x425: 0, 0x426: 0, 0x3E: 0, 0x3F: 0})
    route += "1110 UP+A\n1120 -\n"
    play(route, 1064, 1140, *GEOMETRY, "--present-out", "street.png", "--present-every", "4")
    banks = set()
    want = [color for color, visible in zip(reference[0xFC][0], opaque) if visible]
    for n, _, oam, ram in records(tmp, 1064, 1140):
        if n % 4 or not ram[0x40] & 0x80 or ram[0x47] & 127 != 0x68:
            continue
        lo, hi = ram[0x5B7:0x5B9]
        if hi-lo != 1:
            continue
        oy, tile, attr, ox = oam[lo]
        expect(tile, 0xFC, "ground shuriken remains in flight")
        image = read_rgb(tmp / f"street_{n:05}.png")
        colors = [image[oy+1+(7-y if attr & 0x80 else y)][ox+(7-x if attr & 0x40 else x)]
                  for y in range(8) for x in range(8) if opaque[y*8+x]]
        expect(colors, want, f"flying shuriken across the Williams/Roper swap at {n}")
        banks.add(ram[0x499])
    expect(banks, {0x4E, 0x42}, "ground shuriken drawn before and after the native bank change")
    print("PASS live shuriken against Williams and then Roper", flush=True)


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    cart = rom.read_bytes()[16:]
    all_encounters = list(encounters(cart))
    expect(len(all_encounters), 66, "enemy CHR encounter entries in USA Rev 1")
    seeds = area_seeds(select, play)
    native = next(e for e in all_encounters if (e.area, e.wave, e.enemy) == (12, 16, 0x0F))
    reference = pose_series(play, tmp, *prepare(native, seeds[native.area], play), owner=2)
    masks = {tile: opaque_pixels(cart, tile) for _, _, tile in POSES}
    for tile, opaque in masks.items():
        want = [color for color, visible in zip(reference[tile][0], opaque) if visible]
        expect(len(set(want)) > 1, True, f"usable native reference for {tile:02X}")
    street_bank_change(select, play, tmp, reference, masks[0xFC])
    for e in all_encounters:
        actual = pose_series(play, tmp, *prepare(e, seeds[e.area], play), owner=0)
        for tile, opaque in masks.items():
            sprite, back = actual[tile]
            expect(sprite, [want_color if visible else bg for want_color, visible, bg in
                            zip(reference[tile][0], opaque, back)], f"{e} tile {tile:02X}")
        print(f"PASS area {e.area:02X} wave {e.wave:02X} CHR {e.bank:02X} enemy {e.enemy:02X}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-ninja-encounters-") as folder:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
