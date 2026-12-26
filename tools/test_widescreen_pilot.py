"""Verify observed Mission 1 world columns against the 16:9 display."""
import argparse
from collections import Counter
from pathlib import Path
import struct
import subprocess
import tempfile

from test_abobo_intro import read_rgb
from test_characters import harness
from test_fixed_attacks import ROOT, START, TWO_PLAYERS, expect
from test_level_select import NEW_GAME
from test_ninja_speed import clear_street
from test_widescreen_fallback import UNCROPPED, compare_center, feature_state, stage


def capture(exe, rom, work, name, frame, catalog, geometry, *options):
    args = [exe, rom, "--ram-init", "zeros", "--mods-root", catalog, "--input",
            "scroll.txt", "--frames", str(frame + 1), "--hash-out", f"{name}.txt",
            "--screenshot", f"{name}-native.png", "--present-out", f"{name}.png",
            "--frame-log", f"{name}.bin", "--frame-log-frames", f"{frame}:{frame}",
            *geometry, *options]
    result = subprocess.run(args, cwd=work, capture_output=True, timeout=90)
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-3000:])
    return work / f"{name}.png"


def sprites(log, frame):
    with log.open("rb") as stream:
        expect(stream.read(12), b"CYCFRAME\x02\0\0\0", "frame log version")
        header = struct.unpack("<9I", stream.read(36))
        expect(header[0], frame, "fixture frame")
        stream.seek(32, 1)
        raw = stream.read(256)
    return [(raw[i] + 1, raw[i + 3]) for i in range(0, 256, 4) if raw[i] < 239]


def compare_margin(wide, stock, oam, camera_delta, interval):
    totals = Counter()
    for y in range(10, 150):
        for x in interval:
            ref = x - 85 + camera_delta
            expect(0 <= ref < 256, True, "reference coverage")
            # Conservatively mask a 16-line rectangle for each OAM entry.
            if any(top <= y < top + 16 and left <= ref < left + 8 for top, left in oam):
                continue
            totals["samples"] += 1
            totals["errors"] += wide[y][x] != stock[y][ref]
    expect(totals["samples"] >= 10500, True, "unoccluded samples")
    expect(totals["errors"], 0, "terrain pixels")
    return totals["samples"]


def check_scroll_continuity(exe, rom, work):
    stage(exe, work / "on", True)
    (work / "scroll.txt").write_text(START + "1040 RIGHT\n" + clear_street(1040, 1430),
                                      encoding="ascii")
    seed = 1410
    capture(exe, rom, work, "seed", seed, "on", UNCROPPED, "--save-state", f"{seed}:scroll.state")
    capture(exe, rom, work, "moving", seed + 18, "on", UNCROPPED,
            "--load-state", "scroll.state", "--present-every", "1")

    # At 1418 and 1426 the game camera leads the captured raster. Both
    # margins must keep drawing while the terrain streamer catches up.
    for frame in range(seed + 2, seed + 19):
        rows = read_rgb(work / f"moving_{frame:05}.png", (426, 240))
        for side, interval in (("left", slice(0, 85)), ("right", slice(341, 426))):
            visible = any(pixel != bytes(3) for row in rows[20:140] for pixel in row[interval])
            expect(visible, True, f"{side} terrain at frame {frame}")
    print("PASS both margins stay visible during short scroll")


def check(exe, rom, work):
    stage(exe, work / "off", False)
    stage(exe, work / "on", True)
    (work / "scroll.txt").write_text(START + "1040 RIGHT\n" + clear_street(1040, 1590), encoding="ascii")
    # The camera wraps to world X=256 at 1446. At 1330 and 1558 the
    # reference camera is at X=138 and X=367, covering the two outer strips.
    scene = 1446
    previous = capture(exe, rom, work, "left-stock", 1330, "off", UNCROPPED)
    stock = capture(exe, rom, work, "center-stock", scene, "off", UNCROPPED,
                    "--save-state", "1445:pilot.state")
    composed = capture(exe, rom, work, "center-wide", scene, "on", UNCROPPED)
    future = capture(exe, rom, work, "right-stock", 1558, "off", UNCROPPED)
    wide = read_rgb(composed, (426, 240))
    original = read_rgb(stock)
    expect([row[85:341] for row in wide] == original, True, "center exactly preserved")
    for suffix in ("txt", "native.png"):
        sep = "." if suffix == "txt" else "-"
        a = work / ("center-stock" + sep + suffix)
        b = work / ("center-wide" + sep + suffix)
        expect(a.read_bytes() == b.read_bytes(), True, f"equal simulation artifact {suffix}")
    left = compare_margin(wide, read_rgb(previous), sprites(work / "left-stock.bin", 1330),
                          256 - 138, range(85))
    right = compare_margin(wide, read_rgb(future), sprites(work / "right-stock.bin", 1558),
                           256 - 367, range(341, 426))
    print(f"PASS wrap and real terrain: {left} left and {right} right reference samples")

    smooth = ("--overscan", "8,10,8,8", "--smooth", "1", "--present-scale", "2")
    stock = read_rgb(capture(exe, rom, work, "smooth-stock", scene, "off", smooth), (468, 438))
    wide = read_rgb(capture(exe, rom, work, "smooth-wide", scene, "on", smooth), (780, 438))
    expect([row[156:624] for row in wide] == stock, True, "cropped smooth center")
    expect(any(pixel != bytes(3) for row in wide[:320] for pixel in row[:156]),
           True, "cropped smooth terrain")
    print("PASS smooth, cropped and scaled DD2 presentation")

    first = read_rgb(capture(exe, rom, work, "first-after-load", scene, "on", UNCROPPED,
                             "--load-state", "pilot.state"), (426, 240))
    expect(all(not any(pixel != bytes(3) for pixel in row[:85] + row[341:]) for row in first),
           True, "safe frame immediately after loading an Original state")
    resumed = read_rgb(capture(exe, rom, work, "resumed", scene + 3, "on", UNCROPPED,
                               "--load-state", "pilot.state"), (426, 240))
    running = read_rgb(capture(exe, rom, work, "uninterrupted", scene + 3, "on", UNCROPPED),
                       (426, 240))
    expect(resumed == running, True, "terrain reconstructed after state load")
    print("PASS Original save compatibility, safe first frame and terrain revalidation")

    (work / "scroll.txt").write_text(TWO_PLAYERS, encoding="ascii")
    capture(exe, rom, work, "two-stock", 1060, "off", UNCROPPED)
    capture(exe, rom, work, "two-wide", 1060, "on", UNCROPPED)
    a = (work / "two-stock.bin").read_bytes()
    b = (work / "two-wide.bin").read_bytes()
    expect(a == b, True, "two player simulation")
    ram = a[12 + 36 + 32 + 256:]
    expect((ram[0x34] & 0x80, ram[0x3C], ram[0x3D]), (0x80, 0x80, 0x80),
           "two-player fixture")

    unsupported = work / "unsupported"
    unsupported.mkdir()
    select, play = harness(exe, rom, unsupported)
    select(0, 0, mission=3)
    initial = play(NEW_GAME, 1060, 1060, *UNCROPPED, "--present-out", "stock.png")
    expect(initial[1060][0x422], 2, "mission 3 fixture")
    catalog = unsupported / "mods"
    stage(exe, catalog)
    with (catalog / "state.toml").open("a", encoding="ascii") as state:
        state.write(feature_state(True))
    actual = play(NEW_GAME, 1060, 1060, *UNCROPPED, "--present-out", "wide.png")
    expect(actual, initial, "unsupported mission machine state")
    compare_center(unsupported / "stock.png", unsupported / "wide.png", (256, 240), (426, 240))
    print("PASS two-player simulation and Mission 3 fallback")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--scroll-continuity", action="store_true", help="run the short margin stability check only")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-widescreen-terrain-") as folder:
        run = check_scroll_continuity if args.scroll_continuity else check
        run(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
