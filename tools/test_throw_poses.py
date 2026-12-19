"""Check every fighter's baton throw against native, independently captured poses."""
import argparse
from pathlib import Path
import tempfile

from test_character_frames import ENEMY, Pose, capture, records, signature, spawn
from test_character_pairs import encounter
from test_character_palettes import CASES
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, expect

# Preparation, extension and recovery selected from each native fighter atlas.
THROWS = {
    1: (0x0E, 0x0D, 0x0C),
    2: (0x0F, 0x0E, 0x0D),
    3: (0x0E, 0x0D, 0x0C),
    4: (0x0C, 0x0D, 0x0F),
    5: (0x0C, 0x0D, 0x0F),
    6: (0x0E, 0x0D, 0x0C),
}


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    for case in CASES:
        fighter = case[0]
        ready, reach, recover = THROWS[fighter]
        scene = spawn(case, select, play)
        poses = [(Pose(0, p, p, "reference"), flip)
                 for p in (ready, reach, recover, 2) for flip in (0, 128)]
        native = capture(case, scene, poses, ENEMY, 0, play, tmp)
        shapes = {p: {signature(native[i][0]), signature(native[i+1][0])}
                  for i, p in ((0, ready), (2, reach), (4, recover), (6, 2))}
        select(fighter, fighter)
        play(FIGHT, 1035, 1035, "--save-state", "1035:street.state")
        for player in (0, 1):
            for left in (False, True):
                pad = "2:" if player else ""
                swing, throw = ("B", "A") if left else ("A", "B")
                for item, state_id, phases, projectile in (
                    (0x17, 0x5C, {0x12: ready, 0x11: reach, 0x13: reach, 0x14: recover}, 0x77),
                    (0x12, 0x42, {0x10: ready, 0x11: reach}, 0x6D),
                ):
                    route = encounter(player, left, item)
                    if item == 0x17:
                        route = route.replace(f"1085 {pad}{swing}", f"1085 {pad}{throw}")
                    play(route, 1040, 1160, "--load-state", "street.state")
                    seen = set()
                    released = False
                    for n, _, oam, ram in records(tmp, 1040, 1160):
                        if n < 1085:
                            continue
                        released |= (ram[0x47] & 127) == projectile
                        state, raw = ram[0x43+player] & 127, ram[0xC7+player] & 127
                        if state != state_id or raw not in phases:
                            continue
                        lo, hi = ram[0x43E+2*player:0x440+2*player]
                        expect(lo < hi <= 64, True, f"{fighter} frame {n} visible")
                        shape = signature(oam[lo:hi])
                        # The previous OAM list may still be visible while
                        # the new animation index is being published.
                        expect(any(shape in group for group in shapes.values()), True,
                               f"fighter {fighter} P{player+1} left={left} frame {n} complete body")
                        if shape in shapes[phases[raw]]:
                            seen.add(raw)
                    expect(seen, set(phases), f"{fighter} {item:02X} all phases")
                    expect(released, True, f"{fighter} {item:02X} projectile released")
        print("PASS", case[0], "both slots and directions", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-throw-") as folder:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
