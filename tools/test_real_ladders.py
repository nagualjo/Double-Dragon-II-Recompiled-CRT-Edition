"""H15: enter a real Mission 1 ladder with controller input, then climb down."""
import argparse
from pathlib import Path
import tempfile

from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, START, expect
from test_character_pairs import pokes
from test_character_frames import Pose, compare, records, signature, spawn
from test_character_palettes import CASES, NATIVE_LADDER_FIGHTERS
from test_ninja_speed import ninja_ladder_route
from draw_ladder_sprites import ABOBO_LADDER_BASE, abobo_tall_ladder, draw, encode


def route(player, stop, turn=None):
    lines = (FIGHT if player else START).splitlines()
    # Keep the street clear so the walk reaches the original map's ladder.
    for n in range(1040, stop, 4):
        lines.extend(pokes(n, {0x3E:0, 0x3F:0, 0x40:0, 0x41:0, 0x42:0,
                               0x425:0, 0x426:0}).splitlines())
    keys=[]
    for n in range(1040, turn if turn is not None else stop, 24):
        keys.append((n,"RIGHT"))
        if turn is None or n+16 < turn:
            keys.append((n+16,"UP"))
    if turn is not None:
        keys.extend(((turn,"UP"),(turn+12,"DOWN"),(turn+40,"-")))
    for n,key in keys:
        if n >= stop: continue
        lines.append(f"{n} {key}")
        if player: lines.append(f"{n} 2:{key}")
    return "\n".join(sorted(lines,key=lambda s:int(s.split()[0])))+"\n"


def check(exe, rom, tmp):
    select, play=harness(exe,rom,tmp)
    for fighter in range(1,7):
        native_shapes = None
        if fighter in NATIVE_LADDER_FIGHTERS:
            case = CASES[fighter-1]
            poses = [Pose(4, i, i, "native ladder") for i in (3,4)]
            native_shapes = compare(case, spawn(case, select, play), poses, 1, play, tmp)
            expect(len(native_shapes), 2, "distinct native ladder phases")
        for player in (0,1):
            select(fighter if not player else 0, fighter if player else 0)
            walk = ninja_ladder_route if fighter == 3 else route
            scan=play(walk(player,2600),1040,2600)
            entry=next((n for n,r in scan.items() if n>1300 and r[0x43+player]&127==3),None)
            expect(entry is not None,True,f"{fighter}/{player} real ladder entry")
            turn=entry+5
            end=turn+55
            play(walk(player,end+1,turn),entry,end)
            rows=list(records(tmp,entry,end))
            states={r[0x43+player]&127 for _,_,_,r in rows}
            expect({3,4,5} <= states,True,f"{fighter}/{player} up, idle, down {states}")
            if native_shapes is not None:
                seen = set()
                for n, _, oam, ram in rows:
                    if n < entry+8 or ram[0x43+player]&127 not in (3,4,5):
                        continue
                    lo, hi = ram[0x43E+2*player:0x440+2*player]
                    expect(0 <= lo < hi <= 64, True, "native actor range without custom pose")
                    visible = signature(oam[lo:hi])
                    expect(visible in native_shapes, True, "same pose as the native enemy")
                    seen.add(visible)
                expect(seen, native_shapes, "both native phases on a real ladder")
                print(f"PASS real native ladder {fighter}, P{player+1}: enter, up, rest and down", flush=True)
                continue
            marked=[(n,o,r) for n,_,o,r in rows if r[0x43E+2*player]&0x80]
            expect(len(marked)>10,True,"real ladder drawings")
            phases=set()
            for n,o,r in marked:
                lo=r[0x43E+2*player]&63; hi=r[0x43F+2*player]
                expect(lo<hi<=64,True,"ladder range")
                pieces = [p for p in o[lo:hi] if p[0] < 239]
                ids = {p[1] for p in pieces}
                if fighter == 2:
                    expect(r[0x43E+2*player] & 0xC0, 0xC0, "Chin uses native ladder")
                    expect(ids, {0x37, 0x3B, 0x43, 0x6C, 0x7C, 0x7D, 0x7E, 0x7F},
                           "original ladder tiles")
                    phases.update((p[2] >> 6) & 1 for p in pieces if p[1] == 0x7E)
                    continue
                for phase in (0,1):
                    picture = abobo_tall_ladder(phase) if fighter == 4 else draw(fighter, phase)
                    tiles = encode(picture)
                    base = ABOBO_LADDER_BASE if fighter == 4 else 0
                    if ids == {i + len(tiles) * phase + base for i, tile in enumerate(tiles) if any(tile)}:
                        phases.add(phase)
            expect(phases,{0,1},"both real ladder phases")
            print(f"PASS real ladder {fighter}, P{player+1}: entry {entry}, {len(marked)} frames",flush=True)


if __name__=="__main__":
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe",type=Path); ap.add_argument("--rom",type=Path,default=ROOT/"dd2.nes")
    a=ap.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-real-ladder-") as folder:
        check(a.exe.resolve(strict=True),a.rom.resolve(strict=True),Path(folder))
