"""Run DD2 USA Rev 1 combat regressions against a built host, with isolated profiles."""

import argparse
import hashlib
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
STOCK_SHA256 = "ebc9818de85fe6941fb62c98402a09ce47ab05b4efca2f950672c6c2c4dc34e6"
START = "0 -\n600 START\n610 -\n720 START\n730 -\n840 START\n850 -\n1000 START\n1010 -\n"
TWO_PLAYERS = START.replace("840 START", "785 DOWN\n791 -\n840 START")
LEFT = "1050 LEFT\n1060 -\n"
JUMP = "1070 A+B\n1076 -\n"
PUNCH, BACK_KICK, UPPERCUT = 0x2D, 0x33, 0x3B


def read_frames(path):
    """Retain CPU RAM only from NESRecomp CYCFRAME v2 (see cyc_host.c)."""
    frames = {}
    with path.open("rb") as stream:
        if stream.read(12) != b"CYCFRAME\x02\0\0\0":
            raise ValueError("Expected NESRecomp CYCFRAME v2")
        while header := stream.read(36):
            frame, _, _, size, *others = struct.unpack("<9I", header)
            stream.seek(32 + 256, 1)  # palette and OAM
            frames[frame] = stream.read(size)
            stream.seek(sum(others), 1)
    return frames


def expect(actual, expected, case):
    if actual != expected:
        raise AssertionError(f"{case}: expected {expected!r}, got {actual!r}")


def check(exe, rom, tmp):
    catalog = tmp / "mods"
    package = Path("packages/dd2.controls/1.0.0/manifest.toml")
    (catalog / package).parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / "mods" / package, catalog / package)

    def run(*args):
        result = subprocess.run(
            [exe, rom, "--ram-init", "zeros", "--mods-root", catalog, *args],
            cwd=tmp, capture_output=True, timeout=90,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
        )
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-2000:])

    def play(route, start, end, *args):
        (tmp / "test.txt").write_text(route, encoding="ascii")
        run("--input", "test.txt", "--frames", str(end + 1), "--frame-log", "test.bin",
            "--frame-log-frames", f"{start}:{end}", *args)
        frames = read_frames(tmp / "test.bin")
        expect(list(frames), list(range(start, end + 1)), "frame range")
        return frames

    def select(enabled):
        (catalog / "state.toml").write_text(
            'format_version = 1\n[[package]]\nid = "dd2.controls"\nversion = "1.0.0"\n'
            '[[feature]]\npackage_id = "dd2.controls"\nid = "fixed-attacks"\n'
            f'enabled = {str(enabled).lower()}\n', encoding="ascii",
        )

    def stock():
        run("--input", ROOT / "route.txt", "--frames", "3000", "--hash-out", "result.txt")
        data = (tmp / "result.txt").read_text(encoding="ascii").encode()
        expect(hashlib.sha256(data).hexdigest(), STOCK_SHA256, "stock trace")
        print("PASS 3000 stock frames")

    stock()  # no state.toml on first run
    for enabled in (False, True):
        select(enabled)
        dual = TWO_PLAYERS + (
            "1050 LEFT\n1050 2:RIGHT\n1060 -\n1060 2:-\n"
            "1070 A\n1070 2:A\n1076 -\n1076 2:-\n1100 B\n1100 2:B\n1106 -\n1106 2:-\n"
            "1130 RIGHT\n1130 2:LEFT\n1136 -\n1136 2:-\n"
            "1140 A\n1140 2:A\n1146 -\n1146 2:-\n1170 B\n1170 2:B\n1176 -\n1176 2:-\n"
        )
        trace = play(dual, 1072, 1174)
        for frame, pad, left_player in [(1072, 0x80, 0), (1102, 0x40, 0),
                                        (1142, 0x80, 1), (1172, 0x40, 1)]:
            for player in range(2):
                case = f"enabled={enabled} frame={frame} P{player+1}"
                left = player == left_player
                punch = (pad == 0x80) if enabled or not left else (pad == 0x40)
                ram = trace[frame]
                expect(ram[0x63 + player], 0x80 if left else 0, case + " facing")
                expect(ram[0xE2 + player], pad, case + " held")
                expect(ram[0x42E + player], 0x40 if punch else 0x80, case + " latch")
                expect(ram[0x43 + player] & 127, PUNCH if punch else BACK_KICK, case + " move")
        print(f"PASS enabled={enabled} both players, both orientations, both attacks")

    turn = START + LEFT + "1070 RIGHT+A\n1076 -\n1100 LEFT+B\n1106 -\n"
    trace = play(turn, 1072, 1102)
    for frame, facing, attack in [(1072, 0, PUNCH), (1102, 0x80, BACK_KICK)]:
        expect((trace[frame][0x63], trace[frame][0x43] & 127),
               (facing, attack), f"simultaneous turn and attack at {frame}")
    held = START + "1050 A\n1074 LEFT+A\n1085 A\n1095 RIGHT+A\n1105 -\n"
    trace = play(held, 1074, 1106)
    expect((trace[1076][0x63], trace[1096][0x63]), (0x80, 0), "turns while holding A")
    expect(any(r[0x42E] for r in trace.values()), False, "phantom attack on turn")
    print("PASS simultaneous turns and held attack")

    for first in ("A", "B"):
        trace = play(START + LEFT + f"1070 {first}\n1074 A+B\n1080 -\n", 1072, 1078)
        expect(trace[1076][0x43] & 127, 6, f"jump after {first}")
    trace = play(START + "1050 LEFT\n1060 LEFT+A+B\n1066 -\n", 1060, 1064)
    expect(trace[1062][0x43] & 127, 8, "moving jump")
    trace = play(START + LEFT + JUMP + "1090 B\n1095 -\n", 1090, 1094)
    expect(trace[1092][0x43] & 127, 0x35, "air attack")
    print("PASS staggered jumps, moving jump and air attack")

    for facing in ("LEFT", "RIGHT"):
        route = START + f"1050 {facing}\n1060 -\n" + JUMP
        trace = play(route, 1072, 1113, "--save-state", "1108:air.state")
        expect(trace[1072][0x43] & 127, 6, "A+B jump")
        expect(trace[1112][0x43] & 127, 0x12, "landing")
        for button in ("A", "B"):
            hits = []
            for press in range(1109, 1124):
                trace = play(route + f"{press} {button}\n{press+3} -\n", 1110, 1130,
                             "--load-state", "air.state")
                if any(r[0x43] & 127 == UPPERCUT for r in trace.values()):
                    hits.append(press)
            expect(hits, list(range(1112, 1118)) if button == "A" else [], f"{facing} {button}")
        print(f"PASS {facing} jump, save/load, uppercut window and negative controls")

    for press, facing in [(1314, 0), (1550, 0x80)]:
        trace = play(START + LEFT + f"{press} A\n{press+6} -\n", press-10, press+4)
        expect(trace[press-10][0x43] & 127, 0x19, "knocked down")
        expect(trace[press+2][0x63], facing, "recovery facing")
        expect(trace[press+2][0x43] & 127, UPPERCUT, "recovery uppercut")
    print("PASS uppercut after knockdown in both directions")
    select(False)
    stock()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-controls-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
