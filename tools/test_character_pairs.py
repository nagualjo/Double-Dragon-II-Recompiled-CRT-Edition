"""H8 integration checks for mixed pairs in DD2 USA Rev 1. Local ROM only."""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import tempfile

from test_character_frames import ROM_SHA256, Pose, compare, records, spawn
from test_character_palettes import CASES
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, TWO_PLAYERS, expect


# One turn in each player slot. Include 2P A and 2P B and both earlier
# difficulty gates. P1 owns progression even when P2 has a different profile.
PAIRS = ((1, 2, 0x80, 2), (2, 3, 0xC0, 0), (3, 4, 0x80, 1),
         (4, 5, 0xC0, 2), (5, 6, 0x80, 2), (6, 1, 0xC0, 2))


def campaign(case, select, play):
    """Simulate the area-clear event only. Leave area IDs and ending to the game."""
    p1, p2, mode, difficulty = case
    select(p1, p2)
    route = FIGHT if mode == 0xC0 else TWO_PLAYERS
    if difficulty != 2:
        route += f"1036 POKE 0435 {difficulty:02X}\n"
    last = 1099
    for area in range(16):
        load = []
        if area:
            load = ["--load-state", f"area-{area-1}.state"]
            # Keep both players alive while standing on hazards. Restrict
            # frame logging to the tail of each section to bound disk usage.
            start = last + 1
            route += (f"{start} POKE 0034 {mode|1:02X}\n"
                      f"{start} HOLD_MIN 0432 04\n{start} HOLD_MIN 0433 04\n")
            last += 2000 if area < 15 else 160
        rows = play(route, last-26, last, *load, "--save-state", f"{last}:area-{area}.state")
        label = f"{p1}/{p2} area {area}"
        for r in rows.values():
            expect((r[0x422], r[0x435], *r[0x436:0x43A]),
                   (area, difficulty, 0xD2, 0x2D, p1, p2), label + " route and roster")
            expect(r[0x34] & 0xC0, mode, label + " 2P mode")
            expect(r[0x35] & 5, int(area == 15), label + " final or early ending")
        if area < 15:
            expect(len({r[0x4A5] for r in rows.values()}) > 1, True, label + " active gameplay")
            expect(all(rows[last][0x3C+i] & 128 for i in (0, 1)), True, label + " both present")

    # The native ending runs the epilogue, credits and final screen. Its
    # sequence index stays at 0B until a real Start press resets the game.
    for offset, index in ((3400, 7), (7000, 11)):
        n = last + offset
        saved = "area-15.state" if index == 7 else "credits.state"
        target = "credits.state" if index == 7 else "end.state"
        ram = play(route, n, n, "--load-state", saved, "--save-state", f"{n}:{target}")[n]
        expect((ram[0x422], ram[0x35] & 5, ram[0xFC], *ram[0x438:0x43A]),
               (15, 1, index, p1, p2), label + " ending")
    rows = play(route + f"{n+12} START\n{n+18} -\n", n+1, n+250, "--load-state", "end.state")
    expect(rows[n+10][0xFC], 11, label + " waiting for Start")
    r = rows[n+250]
    expect((r[0x422], r[0x35] & 5, *r[0x436:0x43A]), (0, 0, 0, 0, 0, 0), label + " reset")
    print(f"PASS {p1}/{p2} 15 areas, credits, final screen and Start", flush=True)
    return dict(areas=15, difficulty=difficulty, mode=mode, credits=True, reset=True)


# Native weapon object -> inventory ID, attack state and projectile state.
WEAPONS = {
    0x12: (0, 0x42, 0x6D),  # knife
    0x14: (1, 0x42, 0x6E),  # grenade
    0x15: (2, 0x45, None),  # chain
    0x16: (3, 0x42, 0x6E),  # fire grenade
    0x17: (4, 0x43, None),  # baton
    0x1A: (5, 0x42, 0x74),  # boomerang
}
GRABS = (0x4F, 0x50, 0x51, 0x52)  # knee, throw, upper kick, elbow


def pokes(frame, values):
    return "".join(f"{frame} POKE {addr:04X} {v:02X}\n" for addr, v in values.items())


def encounter(player, left, action):
    """Arrange one grounded item or a staggered Williams. Only buttons initiate the move."""
    pad = "2:" if player else ""
    other = 1 - player
    x, sign = (128, -1) if left else (86, 1)
    punch, kick = ("B", "A") if left else ("A", "B")
    weapon = action in WEAPONS
    scene = {0x77+player: x, 0x92+player: 64, 0x77+other: 54, 0x92+other: 88,
             0x63+player: 128 if left else 0}
    slot, obj, state = (4, action, 0x65) if weapon else (2, 2, 0x16)
    for base, v in ((0x3C, 128), (0x43, state), (0x4A, 0), (0xBF, obj),
                    (0x77, x+14*sign), (0x80, 0), (0x92, 64),
                    (0x9B, 0), (0xAD, 0), (0xB6, 0)):
        scene[base+slot] = v
    if weapon:
        # Keep the two enemies away from the item and player until recovery.
        guard = "".join(pokes(n, {0x79: 220, 0x94: 100, 0x7A: 12, 0x95: 95})
                        for n in range(1040, 1171))
        keys = [(1046, punch), (1051, "-"), (1085, punch), (1091, "-")]
    else:
        scene.update({0x420: 64, 0x65: 0 if left else 128})
        guard = "".join(pokes(n, {0x3F: 0}) for n in range(1040, 1171))
        guard += "".join(pokes(n, {0x45: 0x16, 0x4C: 0}) for n in range(1041, 1045))
        key = {0x4F: punch, 0x50: kick, 0x51: "UP+"+punch, 0x52: "DOWN+"+punch}[action]
        keys = [(1043, "LEFT" if left else "RIGHT"), (1052, "-"), (1064, key), (1070, "-")]
        if action in (0x4F, 0x52):  # release the opponent after the strike
            keys.extend([(1100, kick), (1106, "-")])
    return FIGHT + pokes(1040, scene) + guard + "".join(f"{n} {pad}{btn}\n" for n, btn in keys)


def verify_move(rows, player, action, label):
    states = [ram[0x43+player] & 127 for ram in rows.values()]
    if action in WEAPONS:
        item, attack, projectile = WEAPONS[action]
        expect(0x11 in states and attack in states, True, label + " pickup and use")
        expect((rows[1075][0x446+player], rows[1075][0x44A+player]),
               (128 | item, 0x84), label + " equipped")
        if projectile:
            expect(any((r[0x47] & 127) == projectile and not r[0x446+player]
                       for r in rows.values()), True, label + " released projectile")
        else:
            expect(rows[1130][0x446+player], 128 | item, label + " retained weapon")
    else:
        expect(0x4E in states and 0x57 in states and action in states, True, label + " grab")
        expect(rows[1060][0x45] & 127, 0x7F, label + " restrained")
        expect(min(r[0x420] for r in rows.values()) < 64, True, label + " damage")
        expect(rows[1170][0x45] & 127 != 0x7F, True, label + " released")
    expect(0 in states[90:], True, label + " recovery")



def combat(case, select, play, tmp):
    p1, p2 = case[:2]
    select(p1, p2)
    play(FIGHT, 1035, 1035, "--save-state", "1035:street.state")
    count = 0
    for player in (0, 1):
        for left in (False, True):
            for action in (*WEAPONS, *GRABS):
                label = f"{p1}/{p2} P{player+1} {left=} {action:02X}"
                route = encounter(player, left, action)
                save = action in (0x15, 0x50) and left == bool(player)
                args = ["--save-state", "1060:held.state"] if save else []
                rows = play(route, 1040, 1170, "--load-state", "street.state", *args)
                if save:
                    reference = [s for s in records(tmp, 1040, 1170) if s[0] > 1060]
                    play(route, 1061, 1170, "--load-state", "held.state")
                    expect(list(records(tmp, 1061, 1170)) == reference, True, label + " resumed")
                expect(rows[1042][0x63+player], 128 if left else 0, label + " facing")
                verify_move(rows, player, action, label)
                for n, ram in rows.items():
                    expect(tuple(ram[0x438:0x43A]), (p1, p2), label + " roster")
                    a, b, c, d = ram[0x43E:0x442]
                    expect(a < b <= 64 and c < d <= 64 and (b <= c or d <= a),
                           True, label + f" owners at frame {n}")
                count += 1
    print(f"PASS {p1}/{p2} {count} combat sequences", flush=True)
    return count


# Use the original players to isolate the secondary sprite (type $06).
# The two snapshots differ only in bit 7 of the link to the target slot.
LINKS = [(obj, state, pose) for obj, (_, state, _) in WEAPONS.items()
         for pose in (2, {0x42: 0x10, 0x43: 0x13, 0x45: 0x5E}[state])]
LINKS += [(obj, state, pose) for obj in (2, 3, 4, 10, 12)
          for state, pose in ((0x4E, 0x23), (0x57, 0x24), (0x4F, 0x25), (0x50, 0x26), (0x50, 0x27))]
HOLD = 8


def link_samples(player, play, tmp, x=110, y=64):
    route = [FIGHT]
    frame = 1040
    for obj, state, pose in LINKS:
        target = 4 if obj in WEAPONS else 2
        for flip in (0, 128):
            for enabled in (0, 128):
                scene = {0x3C: 128, 0x3D: 128, 0x3E: 0, 0x3F: 0, 0x40: 0, 0x41: 0,
                         0x42: 0, 0x425: 0, 0x43: 128, 0x44: 128, 0xC7: 127, 0xC8: 127}
                scene.update({0x3C+target: 129, 0xBF+target: obj, 0x43+target: 127,
                              0xC7+target: 127, 0x44A+player: target | enabled,
                              0x43+player: state | 128, 0xC7+player: pose | flip,
                              0x63+player: flip ^ 128, 0x77+player: x & 255, 0x80+player: x >> 8,
                              0x92+player: y & 255, 0x9B+player: y >> 8,
                              0xAD+player: 0, 0xB6+player: 0})
                for _ in range(HOLD):
                    route.append(pokes(frame, scene))
                    frame += 1
    play("".join(route), 1040, frame-1, "--load-state", "street.state")
    samples = []
    bare = None
    for n, _, oam, ram in records(tmp, 1040, frame-1):
        if (n - 1039) % HOLD:
            continue
        pieces = Counter(s for s in oam if s[0] < 239)
        lo, hi = ram[0x43E+player*2:0x440+player*2]
        if bare is None:
            bare, body = pieces, Counter(oam[lo:hi])
        else:
            label = f"link P{player+1}, {LINKS[len(samples)//2]}, frame {n}"
            expect(pieces & bare, bare, label + " unchanged base")
            expect(Counter(oam[lo:hi]), body, label + " ownership")
            samples.append(pieces - bare)
            bare = None
    expect(len(samples), 2 * len(LINKS), "complete link samples")
    return samples


# Native edges are based on the tile's origin, the same rule used in
# $EA7B. Compare all four OAM bytes even if some tiles are clipped.
LINK_EDGES = ((8, 64), (251, 64), (110, 30), (110, 141))

def expected_link(index, native, fighter, x=110, y=64):
    _, state, _ = LINKS[index // 2]
    direction = 1 if index % 2 else -1
    # Measured grip offsets for the baton reach and stationary grab.
    baton = ((13, -10), (10, -8), (12, -10), (21, -12), (20, -15), (17, -14))
    hold = ((5, -9), (1, -5), (4, -9), (12, -11), (11, -13), (8, -12))
    dx, dy = (0, 0)
    if state == 0x43 and LINKS[index // 2][2] == 0x13:
        dx, dy = baton[fighter - 1]
    if state in (0x4E, 0x57):
        dx, dy = hold[fighter - 1]
    result = Counter()
    for (sy, tile, attr, sx), count in native.items():
        sx += x - 110 + direction * dx
        sy += 64 - y + dy
        if 0 <= sx <= 255 and 0 <= sy <= 183:
            result[bytes((sy, tile, attr, sx))] += count
    return result


def verify_bodies(fighter, select, play, tmp):
    """The attachment stays native. Check adapted fighter poses in isolation."""
    case = CASES[fighter - 1]
    ready, reach, finish = (15, 14, 13) if fighter == 2 else (14, 13, 15)
    strike = (0, 21, 16, 16, 21, 14, 17)[fighter]
    # Ordered by the original move's animation sequence.
    sequences = {
        0x42: [(0x10, (0, 0x0E, 0x0F, 0x0E, 0x0C, 0x0C, 0x0E)[fighter]),
               (0x11, (0, 0x0D, 0x0E, 0x0D, 0x0D, 0x0D, 0x0D)[fighter])],
        0x43: [(0x12, ready), (0x13, reach), (0x14, finish)],
        0x45: [(0x10, ready), (0x5E, reach), (0x5F, finish), (0x11, finish)],
        0x4E: [(0x23, reach)],
        0x57: [(0x24, reach)],
        0x4F: [(0x25, strike)],
        0x50: [(0x26, ready), (0x27, reach), (0x28, finish)],
        0x51: [(0x2B, strike), (0x2C, strike)],
        0x52: [(0x2D, ready), (0x2E, finish)],
    }
    poses = [Pose(state, raw, target, "interaction") for state, pairs in sequences.items()
             for raw, target in pairs]
    compare(case, spawn(case, select, play), poses, 0, play, tmp)
    print(f"PASS {fighter} {len(poses)*4} body comparisons for weapons and grabs", flush=True)
    return 4*len(poses)


def check(exe, rom, tmp, cases, campaigns, edges=False):
    expect(sha256(rom.read_bytes()).hexdigest(), ROM_SHA256, "DD2 USA Rev 1")
    select, play = harness(exe, rom, tmp)
    select(0, 0)
    play(FIGHT, 1035, 1035, "--save-state", "1035:street.state")
    native = [link_samples(p, play, tmp) for p in (0, 1)]
    for samples in native:
        for i, extra in enumerate(samples):
            obj, _, pose = LINKS[i//2]
            # The boomerang leaves the player's hand on this pose.
            expect(bool(extra), (obj, pose) != (0x1A, 0x10), "native attachment or empty slot")

    report = {}
    for case in cases:
        key = f"{case[0]}/{case[1]}"
        moves = combat(case, select, play, tmp)
        for player in (0, 1):
            samples = link_samples(player, play, tmp)
            expect(len(samples), len(native[player]), key + " link coverage")
            positions = [(110, 64, samples)]
            if edges:
                positions.extend((x, y, link_samples(player, play, tmp, x, y)) for x, y in LINK_EDGES)
            for x, y, series in positions:
                for i, sample in enumerate(series):
                    label = f"{key} P{player+1} {LINKS[i//2]} flip={i%2} at {x},{y}"
                    target = expected_link(i, native[player][i], case[player], x, y)
                    expect(sample, target, label + " linked tiles, attributes and positions")
        print(f"PASS {key} linked sprites in both slots and directions", flush=True)
        bodies = verify_bodies(case[0], select, play, tmp)
        report[key] = dict(actions=moves, links=4*len(LINKS), restores=4, bodies=bodies)
        if edges:
            report[key]["edge_links"] = len(LINK_EDGES) * 4 * len(LINKS)
        if campaigns:
            report[key]["campaign"] = campaign(case, select, play)
    return report


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--report", type=Path)
    parser.add_argument("--p1", type=int, choices=range(1, 7), help="One mixed pair by P1 ID")
    parser.add_argument("--edges", action="store_true", help="Compare clipping at four edge positions")
    parser.add_argument("--campaigns", action="store_true", help="Also test all 15 area transitions and credits")
    args = parser.parse_args()
    cases = [c for c in PAIRS if not args.p1 or c[0] == args.p1]
    with tempfile.TemporaryDirectory(prefix="dd2-pairs-") as work:
        report = check(args.exe.resolve(strict=True), args.rom.resolve(strict=True),
                       Path(work), cases, args.campaigns, args.edges)
    if args.report:
        args.report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
