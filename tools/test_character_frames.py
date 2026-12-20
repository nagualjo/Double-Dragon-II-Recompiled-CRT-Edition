"""H7 visual regression. Use a local DD2 USA Rev 1 host and its matching cartridge."""

import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
from hashlib import sha256
import json
from pathlib import Path
import struct
import tempfile

from test_character_palettes import CASES
from test_characters import ATTACKS, FIGHT, harness
from test_fixed_attacks import ROOT, TWO_PLAYERS, expect
from test_level_select import COOP


# Record lengths in the USA Rev 1 animation tables. Include aliases and omit
# null pointers. A non-null NPC record does not imply a playable action.
COUNTS = (0, 27, 20, 35, 25, 17, 38)
MISSING = {1: {20}, 2: {12}, 3: {18, 19, 21, 25}, 6: {30, 31, 32}}
NAMES = ("", "Linda", "Chin", "Ninja", "Abobo", "Burnov", "Right Arm")
ROM_SHA256 = "3e08783757936ddcf4a6ad3f8dd901dda227269e34a56608237172f480702752"
ENEMY = 2
SAVE = 1110
HOLD = 10  # settle OAM, DMA, and interpolation before sampling each pose


@dataclass(frozen=True)
class Pose:
    state: int
    raw: int
    native: int
    reason: str


def table(rom, fighter, obj):
    def word(offset):
        return struct.unpack_from("<H", rom, offset)[0]

    bank = rom[0x1EB23 + obj] * 0x4000
    base = bank + word(bank + obj * 2) - 0x8000
    pointers = {i: word(base + 2*i) for i in range(COUNTS[fighter])}
    expect({i for i, p in pointers.items() if not p}, MISSING.get(fighter, set()), "null records")
    expect(all(0x8000 <= p < 0xC000 for p in pointers.values() if p), True, "pose bank")
    return {i: p for i, p in pointers.items() if p}


def expected_pose(fighter, state, raw):
    # Explicit observed substitutions, independent of the C renderer. An
    # unrecognised action must not silently expand the list of exceptions.
    if state == 0x47 and raw == 0x10:
        return Pose(state, raw, {4: 0x15, 5: 0x0D, 6: 0x25}[fighter], "dash")
    if fighter == 3 and state == 0 and raw in (0, 1):
        return Pose(state, raw, 2, "idle")
    if fighter == 3 and state == 1 and raw == 2:
        return Pose(state, raw, 0, "crouched run")
    if fighter == 3 and state == 0x31 and raw == 0x15:
        return Pose(state, raw, 2, "empty")
    if fighter == 3 and state == 0x42 and raw in (0x10, 0x11):
        return Pose(state, raw, 6 if raw == 0x10 else 0x11, "star throw")
    if state == 0x39 and 0x1F <= raw <= 0x22:
        strike = (0, 0x15, 0x10, 0x10, 0x15, 0x0D, 0x11)[fighter]
        return Pose(state, raw, strike if raw in (0x20, 0x22) else 6, "cyclone")
    if state in (0x35, 0x39, 0x3A, 0x3B) and raw >= 0x0C:
        return Pose(state, raw, 0x0D if fighter == 2 else 0x0F, "player-only")
    if state in (0, 0x12, 0x13) and raw >= 0x0C:
        return Pose(state, raw, 2, "transition")
    return Pose(state, raw, raw, "direct")


def records(tmp, first, last):
    """Expose palette, OAM and CPU RAM for a CYCFRAME v2 trace."""
    with (tmp / "frames.bin").open("rb") as stream:
        expect(stream.read(12), b"CYCFRAME\x02\0\0\0", "frame format")
        for frame in range(first, last + 1):
            n, _, _, size, *other = struct.unpack("<9I", stream.read(36))
            expect(n, frame, "frame number")
            palette = stream.read(32)[16:]
            oam = stream.read(256)
            ram = stream.read(size)
            stream.seek(sum(other), 1)
            yield n, palette, tuple(oam[i:i+4] for i in range(0, 256, 4)), ram


def signature(pieces):
    # Ignore world translation and the game's periodic reversal of the
    # complete list. Keep every tile, flip bit, palette and relative offset.
    x = min(p[3] for p in pieces)
    y = min(p[0] for p in pieces)
    return tuple(sorted((p[3]-x, p[0]-y, p[1], p[2]) for p in pieces))


def motion_keys(move, left):
    direction = "LEFT" if left else "RIGHT"
    a, b = ("B", "A") if left else ("A", "B")
    if move == "walk":
        return [(1040, direction), (1072, "-"), (1078, "UP"), (1090, "-"),
                (1096, "DOWN"), (1110, "-")]
    key = {"first": a, "second": b, "special": "UP+A", "moving": direction + "+A+B"}
    keys = [(1040, direction), (1046, "-"), (1050, key.get(move, "A+B")), (1056, "-")]
    extra = {"air": (1070, b), "spin": (1066, a), "upper": (1092, a),
             "high": (1102, direction + "+A+B")}
    if move in extra:
        n, key = extra[move]
        keys.extend([(n, key), (n + 4, "-")])
    return keys


def hit_route(victim, left, knockdown):
    # The other pad controls Linda. A real punch or elbow must reduce HP.
    attacker = 1 - victim
    a, b = ("", "2:") if attacker == 0 else ("2:", "")
    x = 82 if left else 130
    facing = "LEFT" if left else "RIGHT"
    opposite = "RIGHT" if left else "LEFT"
    key = "UP+A" if knockdown else ("A" if left else "B")
    return (f"1040 POKE {0x438+attacker:04X} 01\n1040 POKE {0x77+attacker:04X} {x:02X}\n"
            f"1040 POKE {0x77+victim:04X} 6A\n1040 POKE 0093 40\n"
            f"1040 {a}{opposite}\n1040 {b}{facing}\n1046 -\n1046 2:-\n"
            f"1050 {a}{key}\n1055 {a}-\n")


def observe(fighter, select, play, tmp):
    select(fighter, fighter)
    initial = play(FIGHT, 1035, 1035, "--save-state", "1035:controls.state")[1035]
    expect(tuple(initial[0x438:0x43A]), (fighter, fighter), "selected pair")
    observed = defaultdict(set)
    sprites = Counter()
    locations = {}
    actions = {"walk": 1, "jump": 6, "moving": 8, "air": 0x35, "spin": 0x39,
               "upper": 0x3B, "high": 0x3A}
    for name, (state, _, _) in zip(("first", "second", "special"), ATTACKS[fighter]):
        actions[name] = state

    def exercise(route, name, left, players, required, end):
        frames = play(FIGHT + route, 1040, end, "--load-state", "controls.state")
        for p in players:
            label = f"{NAMES[fighter]} P{p+1} {name} facing {left=}"
            expect(frames[1048][0x63+p], int(left) << 7, label + " direction")
            states = [ram[0x43+p] & 127 for ram in frames.values()]
            expect(required in states, True, label + " action")
            if name in ("hit", "fall"):
                expect(min(ram[0x41E+p] for ram in frames.values()) < 127, True, label + " damage")
                if name == "fall":
                    down = states.index(0x19)
                    land = states.index(0x12, down)
                    expect(0 in states[land:], True, label + " recovered")
        for n, _, oam, ram in records(tmp, 1040, end):
            for p in players:
                expect(ram[0x438+p], fighter, "active identity")
                raw = ram[0xC7+p] & 127
                if raw != 127:
                    observed[name].add((ram[0x43+p] & 127, raw))
                lo, hi = ram[0x43E+2*p:0x440+2*p]
                label = f"{NAMES[fighter]} {name} P{p+1} {left=} frame {n}"
                expect(lo < hi <= 64, True, label + " visible body")
                shape = signature(oam[lo:hi])
                sprites[shape] += 1
                locations.setdefault(shape, label)

    for left in (False, True):
        for move, required in actions.items():
            keys = motion_keys(move, left)
            route = "1040 POKE 0077 60\n1040 POKE 0078 68\n" + "".join(
                f"{n} {pad}{key}\n" for n, key in keys for pad in ("", "2:"))
            exercise(route, move, left, (0, 1), required, 1164 if move == "high" else 1140)
        for p in (0, 1):
            exercise(hit_route(p, left, False), "hit", left, (p,), 0x14, 1170)
            exercise(hit_route(p, left, True), "fall", left, (p,), 0x1B, 1170)
        # The alternate opening punch starts before any walking animation.
        face = "1040 POKE 0063 80\n1040 POKE 0064 80\n" if left else ""
        button = "B" if left else "A"
        exercise(face + f"1050 {button}\n1050 2:{button}\n1056 -\n1056 2:-\n",
                 "standing", left, (0, 1), actions["first"], 1090)
    return observed, sprites, locations


def verify_resume(fighter, play, tmp):
    """Replay a save taken inside a large actor or just after its construction."""
    cut = {2: 1145, 4: 1143}.get(fighter)
    if not cut:
        return 0
    route = FIGHT + hit_route(0, False, False)
    play(route, cut, 1170, "--load-state", "controls.state",
         "--save-state", f"{cut}:in-progress.state")
    baseline = list(records(tmp, cut, 1170))
    tag = baseline[0][3][0x442]
    expect(tag, 0x84 if fighter == 4 else 0x80, "interrupted list, actor in progress or finished")
    expect(baseline[1][2], baseline[0][2], "repeat last complete OAM on delayed frame")
    expect(baseline[1][3][0x43E:0x442], baseline[0][3][0x43E:0x442], "unchanged owners")
    play(route, cut+1, 1170, "--load-state", "in-progress.state")
    recovered = list(records(tmp, cut+1, 1170))
    expect(recovered == baseline[1:], True, f"{NAMES[fighter]} restored RAM, OAM and palette")
    return len(recovered)


def spawn(case, select, play):
    fighter, mission, wave, obj, bank, palette, _ = case
    select(fighter, fighter, mission)
    route = TWO_PLAYERS if mission == 1 else COOP
    if wave is not None:
        route += (f"1060 POKE 0423 {wave-1:02X}\n1060 POKE 0424 00\n1060 POKE 0034 80\n"
                  "1060 POKE 0425 00\n1060 POKE 0426 00\n1060 POKE 003E 00\n1060 POKE 003F 00\n")
    ram = play(route, SAVE, SAVE, "--save-state", f"{SAVE}:scene.state")[SAVE]
    expect((ram[0xC1], ram[0x499], ram[0x492]), (obj, bank, palette), "enemy spawn")
    expect(tuple(ram[0x438:0x43A]), (fighter, fighter), "both slots")
    return route, ram


def pose_stream(ram, poses, actor, wrong=False):
    x = int.from_bytes(ram[0xD0:0xD2], "little") + 128
    y = int.from_bytes(ram[0xD2:0xD4], "little") + 80
    data = {0x3C: 128, 0x3D: 128, 0x3E: 129, 0x3F: 0, 0x40: 0, 0x41: 0, 0x42: 0, 0x425: 0}
    if actor != ENEMY or wrong:
        data[0x490] = 0  # unrelated street palette, never the fighter's own
    if actor != ENEMY:
        data[0x499] = 0x4E  # another enemy's CHR must not leak into P1 or P2
    for i in range(3):
        for addr, value in ((0x77, x), (0x80, x >> 8), (0x92, y), (0x9B, y >> 8),
                            (0xAD, 0), (0xB6, 0)):
            data[addr+i] = value & 255
    for j, (pose, flip) in enumerate(poses):
        for i in range(3):
            data[0x43+i] = 128 | (pose.state if i < ENEMY else 0)
            data[0x63+i] = 128 ^ flip
            data[0xC7+i] = 127
        if actor == ENEMY:
            mirror = 128 if pose.reason == "cyclone" and pose.raw in (0x21, 0x22) else 0
            data[0xC7+actor] = (flip ^ mirror) | pose.native
        else:
            data[0xC7+actor] = flip | pose.raw
            if pose.reason == "star throw":
                data[0x44A+actor] = actor
        block = "".join(f"@ POKE {a:04X} {v:02X}\n" for a, v in data.items())
        start = SAVE + 1 + j*HOLD
        for frame in range(start, start + HOLD):
            yield block.replace("@", str(frame))


def capture(case, scene, poses, actor, smooth, play, tmp, wrong=False):
    route, ram = scene
    trace = route + "".join(pose_stream(ram, poses, actor, wrong))
    end = SAVE + len(poses)*HOLD
    with tempfile.TemporaryDirectory(dir=tmp) as work:
        # Separate paths guarantee that stale images cannot pass a comparison.
        base = Path(work) / "frame.png"
        play(trace, SAVE+1, end, "--load-state", "scene.state", "--char-smooth", str(smooth),
             "--present-out", base.relative_to(tmp), "--present-every", str(HOLD),
             "--present-scale", "1")
        results = []
        for n, palette, oam, mem in records(tmp, SAVE+1, end):
            if (n - SAVE) % HOLD:
                continue
            pose, flip = poses[len(results)]
            label = f"{NAMES[case[0]]} actor={actor} {pose} flip={flip} frame={n}"
            expect(mem[0x499], case[4] if actor == ENEMY else 0x4E, label + " bank")
            expect(mem[0x492], case[5] if actor == ENEMY and not wrong else 0, label + " palette")
            pieces = tuple(p for p in oam if p[0] < 239 and p[1] >= 128)
            expect(bool(pieces), True, label + " visible body")
            if case[0] == 4 and pose.native in (2, 0x15):
                group = 3 if pose.native == 2 else 1
                expect(any(p[2] & 3 == group for p in pieces), True, label + " Abobo palette group")
            for i in range(2):
                lo, hi = mem[0x43E+2*i:0x440+2*i]
                if i == actor:
                    expect(0 <= lo < hi <= 64, True, label + " ownership")
                    expect(oam[lo:hi], pieces, label + " owned pieces")
                else:
                    expect((lo, hi), (0, 0), label + " inactive slot")
            picture = (base.parent / f"frame_{n:05}.png").read_bytes()
            expect(picture[:8], b"\x89PNG\r\n\x1a\n", label + " PNG")
            results.append((pieces, sha256(picture).digest(), palette))
        expect(len(results), len(poses), "complete series")
        return results


def compare(case, scene, rows, smooth, play, tmp):
    poses = [(p, flip) for p in rows for flip in (0, 128)]
    reference = capture(case, scene, poses, ENEMY, smooth, play, tmp)
    if smooth:
        # Change only the native enemy's palette. Its tiles should be identical,
        # and its pixels should now disagree with the original on pose 02.
        wrong = capture(case, scene, poses[:2], ENEMY, smooth, play, tmp, wrong=True)
        for bad, good in zip(wrong, reference):
            expect(bad[2] != good[2], True, "negative control palette")
            expect(bad[0], good[0], "negative control geometry")
            expect(bad[1] != good[1], True, "negative control changed pixels")
    for actor in (0, 1):
        samples = capture(case, scene, poses, actor, smooth, play, tmp)
        for (pose, flip), native, player in zip(poses, reference, samples):
            label = f"{NAMES[case[0]]} P{actor+1} {pose} flip={flip} smooth={smooth}"
            expect(native[2] != player[2], True, label + " independent global palette")
            expect(player[0], native[0], label + " OAM")
            expect(player[1], native[1], label + " full frame")
    return {signature(sample[0]) for sample in reference}


def verify_ninja_walk(case, scene, select, play, tmp):
    poses = [(Pose(0, i, i, "native"), flip) for i in (0, 1, 2) for flip in (0, 128)]
    reference = capture(case, scene, poses, ENEMY, 0, play, tmp)
    native = {signature(pieces): p.native for (p, _), (pieces, _, _) in zip(poses, reference)}
    expect(len(native), 6, "distinct Ninja run and idle poses in both orientations")

    select(3, 3)
    play(FIGHT, 1035, 1035, "--save-state", "1035:ninja-walk.state")
    # Keep enemies from interrupting the long run and its idle animation.
    empty_street = "".join(f"{n} POKE {a:04X} 00\n" for n in range(1040, 1117, 4)
                           for a in (0x3E, 0x3F, 0x40, 0x41, 0x42, 0x425, 0x426))
    directions = ("RIGHT", "LEFT", "UP", "DOWN", "UP+RIGHT", "UP+LEFT", "DOWN+RIGHT", "DOWN+LEFT")
    for direction in (*directions, "reverse"):
        # Give long runs room before the sprite reaches the screen edge.
        x = 0xA0 if "LEFT" in direction else 0x50
        y = 0x68 if direction.startswith("DOWN") else 0x41
        start = (f"1040 POKE 0077 {x:02X}\n1040 POKE 0078 {x+0x12:02X}\n"
                 f"1040 POKE 0092 {y:02X}\n1040 POKE 0093 {y+2:02X}\n")
        keys = [(1040, direction)] if direction != "reverse" else [(1040, "RIGHT"), (1070, "LEFT")]
        controls = "".join(f"{n} {pad}{key}\n" for n, key in (*keys, (1102, "-")) for pad in ("", "2:"))
        play(FIGHT + start + controls + empty_street, 1040, 1116, "--load-state", "ninja-walk.state")
        strides = [Counter(), Counter()]
        positions = [set(), set()]
        for n, _, oam, ram in records(tmp, 1040, 1116):
            # The visible sprites in this trace trail pad input by four frames.
            if n < 1044:
                continue
            for p in (0, 1):
                label = f"Ninja P{p+1} {direction} frame {n}"
                lo, hi = ram[0x43E+2*p:0x440+2*p]
                expect(0 <= lo < hi <= 64, True, label + " visible body")
                pose = native.get(signature(oam[lo:hi]))
                if n < 1106:
                    expect(pose in (0, 1), True, f"{label} crouched (native pose {pose})")
                    strides[p][pose] += 1
                    positions[p].add((ram[0x77+p], ram[0x92+p]))
                else:
                    expect(pose, 2, label + " standing after release")
        for p in (0, 1):
            label = f"Ninja P{p+1} {direction}"
            expect(all(strides[p][i] >= 10 for i in (0, 1)), True, label + " both strides repeat")
            expect(len(positions[p]) > 8, True, label + " world position changes")
    print("PASS Ninja crouched run and standing release, 8 directions and reversal, P1/P2", flush=True)


def check(exe, rom, tmp, cases=CASES):
    select, play = harness(exe, rom, tmp)
    cartridge = rom.read_bytes()
    expect(sha256(cartridge).hexdigest(), ROM_SHA256, "DD2 USA Rev 1")
    data = cartridge[16:]
    report = {}
    for case in cases:
        fighter = case[0]
        name = NAMES[fighter]
        scene = spawn(case, select, play)
        if fighter == 3:
            verify_ninja_walk(case, scene, select, play, tmp)
        observed, sprites, locations = observe(fighter, select, play, tmp)
        expect({(0x39, phase) for phase in range(0x1F, 0x23)} <= observed["spin"],
               True, name + " cyclone activated all four phases by controller")
        resumed = verify_resume(fighter, play, tmp)
        pointers = table(data, fighter, case[3])
        # The first ground action permits direct lookup of every non-null
        # image, including poses used only by the computer-controlled opponent.
        state = ATTACKS[fighter][0][0]
        records_to_check = [Pose(state, i, i, "table") for i in sorted(pointers, key=lambda i: i != 2)]
        motion = [expected_pose(fighter, s, p) for s, p in sorted(set().union(*observed.values()))]
        for p in motion:
            expect(p.native in pointers, True, f"{name} {p} has a native reference")
        atlas = compare(case, scene, records_to_check, 1, play, tmp)
        compared = compare(case, scene, motion, 0, play, tmp)
        expect(compared <= atlas, True, name + " all motions in the native atlas")
        for shape in sprites:
            expect(shape in atlas, True, locations[shape] + " matches a complete native sprite")
        print(f"PASS {name}: {len(pointers)} records, {len(motion)} state/pose pairs, "
              f"{sum(sprites.values())} complete bodies, {resumed} restored frames", flush=True)
        report[name] = dict(non_null=len(pointers), distinct_pointers=len(set(pointers.values())),
                            distinct_renders=len(atlas), tracked_frames=sum(sprites.values()),
                            live_shapes=len(sprites), restored_frames=resumed, negative_controls=2,
                            state_poses=len(motion), checks=4*(len(motion)+len(pointers)),
                            moves={action: [f"{s:02X}/{p:02X}" for s, p in sorted(pairs)]
                                   for action, pairs in observed.items()},
                            substitutions=[f"{p.state:02X}/{p.raw:02X}->{p.native:02X} {p.reason}"
                                           for p in motion if p.reason != "direct"])
    return report


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--report", type=Path, help="Save coverage and pose mappings as JSON")
    parser.add_argument("--fighter", type=int, choices=range(1, 7), help="Test one fighter")
    args = parser.parse_args()
    cases = [c for c in CASES if not args.fighter or c[0] == args.fighter]
    with tempfile.TemporaryDirectory(prefix="dd2-frames-") as folder:
        result = check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder), cases)
    if args.report:
        args.report.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    print("PASS", sum(r["checks"] for r in result.values()), "native/player comparisons")
