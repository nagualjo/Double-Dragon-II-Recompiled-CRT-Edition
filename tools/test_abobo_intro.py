"""Check the Abobo opening against a local DD2 USA Rev 1 cartridge."""
import argparse
from pathlib import Path
import struct
import tempfile
import zlib

from test_characters import harness
from test_fixed_attacks import ROOT, expect
from test_level_select import COOP, NEW_GAME


DISPLAY = ("--smooth", "0", "--overscan", "0,0,0,0", "--present-scale", "1")


def read_rgb(path, dimensions=(256, 240)):
    """Read the host's RGB/RGBA PNG output without an extra dependency."""
    png = path.read_bytes()
    stream = bytearray()
    offset = 8
    while offset < len(png):
        size, kind = struct.unpack_from(">I4s", png, offset)
        data = png[offset + 8:offset + 8 + size]
        if kind == b"IHDR":
            w, h, bits, kind, c, f, interlace = struct.unpack(">IIBBBBB", data)
            expect((w, h, bits, c, f, interlace), (*dimensions, 8, 0, 0, 0), path.name)
            stride = {2: 3, 6: 4}[kind]
        elif kind == b"IDAT":
            stream.extend(data)
        offset += size + 12
    data = zlib.decompress(stream)
    pitch = w * stride
    rows = []
    previous = bytes(pitch)

    def paeth(left, up, diagonal):
        predicted = left + up - diagonal
        return min((left, up, diagonal), key=lambda v: abs(v - predicted))

    for y in range(h):
        line = data[y * (pitch + 1):(y + 1) * (pitch + 1)]
        current = bytearray(pitch)
        for x, value in enumerate(line[1:]):
            left = current[x - stride] if x >= stride else 0
            up = previous[x]
            diagonal = previous[x - stride] if x >= stride else 0
            predictors = (0, left, up, (left + up) // 2, paeth(left, up, diagonal))
            current[x] = (value + predictors[line[0]]) & 255
        rows.append([bytes(current[x:x + 3]) for x in range(0, pitch, stride)])
        previous = current
    return rows


def glyph(rows, x, y):
    return tuple(tuple(row[x:x + 8]) for row in rows[y:y + 8])


def check_caption(rows, rom, lines, title=None):
    cart = rom.read_bytes()
    # The opening font occupies the final 1 KiB CHR bank of the native screen.
    bank = 16 + cart[4] * 16384 + 0x6D * 1024
    punctuation = {"-": 0xF4, ".": 0xF6, ",": 0xF7, "'": 0xF7}
    black, purple = bytes(3), bytes.fromhex("a77aff")
    layout = list(zip(lines, range(156, 229, 16)))
    if title:
        layout.append((title, 220))
    for line, y in layout:
        advances = {" ": 3, ".": 4, "I": 6} if len(line) > 30 else {}
        width = sum(advances.get(char, 8) for char in line)
        left = (256 - width) // 2 if title else 48
        expected = [[black] * 256 for _ in range(8)]
        for char in line:
            col = left
            left += advances.get(char, 8)
            if char == " ":
                continue
            if "0" <= char <= "9":
                tile = 0xEA + int(char)
            else:
                tile = punctuation.get(char, 0xD0 + ord(char) - ord("A"))
            offset = bank + (tile & 0x3F) * 16
            rise = 3 if char == "'" else 0
            for row in range(8 - rise):
                bits = cart[offset + row + rise] | cart[offset + row + rise + 8]
                for x in range(8):
                    if bits & (0x80 >> x):
                        expected[row][col + x] = purple
        expect(rows[y:y + 8] == expected, True, f"caption at {y}: {line}")


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    select(0, 0)
    baseline = play(NEW_GAME, 840, 1660, *DISPLAY, "--present-out", "native.png",
                    "--present-every", "110")

    presses = "".join(f"{n} {button}\n{n+8} -\n"
                      for n, button in zip(range(1000, 1661, 110), "ABABABA"))
    route = NEW_GAME + presses
    select(4, 0)
    frames = play(route, 840, 1800, *DISPLAY, "--present-out", "abobo.png",
                  "--present-every", "110", "--save-state", "1200:abobo.state")
    expect([(frames[n][0xFC], frames[n][0x444]) for n in range(1100, 1651, 110)],
           [(slide, 74) for slide in range(1, 7)], "six illustrated slides")
    expect((frames[1800][0x35] & 2, frames[1800][0x422], frames[1800][0x438]),
           (0, 0, 4), "manual advance starts mission 1 as Abobo")

    native_image = read_rgb(tmp / "native_00990.png")
    opening = read_rgb(tmp / "abobo_00990.png")
    next_native = read_rgb(tmp / "native_01650.png")
    edited_rows = set(range(168, 176)) | set(range(184, 192))
    expect(all(opening[y] == native_image[y] for y in range(240) if y not in edited_rows),
           True, "only the last two lines change")
    expect(opening[168:176] == native_image[184:192], True, "BILLY AND JIMMY LEE...")
    for row in range(8):
        # The stock second screen has the phrase without a space before !.
        source = next_native[112 + row]
        expected = source[48:192] + [bytes(3)] * 8 + source[192:200]
        actual = opening[184 + row]
        expect(actual[24:184] == expected, True, "THE DOUBLE DRAGONS ! in the native font")
        expect(all(pixel == bytes(3) for pixel in actual[:24] + actual[184:]),
               True, "last line has no leftover characters")

    panel = read_rgb(tmp / "abobo_01100.png")
    check_caption(panel, rom, (
        "THE SHADOW WARRIORS,",
        "THE TOP CRIME GANG,",
        "KIDNAPPED MARIAN,",
        "BILLY'S GIRLFRIEND,",
        "TO LURE HIM INTO A TRAP.",
    ))
    ending = read_rgb(tmp / "abobo_01650.png")
    check_caption(ending, rom, (
        "THE WAREHOUSE WAS EMPTY.",
        "NO SIGN OF MARIAN.",
        "ABOBO HAD ASKED NICELY.",
        "NOW HIS FISTS WILL DO THE TALKING.",
    ), title="MISION 1 - LOVE HURTS")
    native_i = glyph(native_image, 24, 40)
    expect(any(bytes.fromhex("a77aff") in row for row in native_i), True, "original lilac glyph")
    expect(glyph(panel, 56, 204), native_i, "caption uses the same original I tile and ink")
    print("PASS opening, native lettering, six slides, Love Hurts caption and mission 1", flush=True)

    play(route, 1201, 1210, *DISPLAY, "--load-state", "abobo.state", "--present-out", "restored.png")
    expect((tmp / "restored.png").read_bytes() == (tmp / "abobo_01210.png").read_bytes(), True,
           "restored slide preserves art and caption")
    skipped = play(NEW_GAME + "1000 A\n1008 -\n1150 START\n1158 -\n", 1100, 1260)
    expect(skipped[1100][0xFC], 1, "Start exercised after entering an illustrated slide")
    expect(skipped[1260][0x35] & 2, 0, "Start skips the introduction")
    natural = play(NEW_GAME, 840, 4900)
    def first_advance(frames):
        return next(n for n, r in frames.items() if r[0x35] & 2 and r[0xFC] == 1)

    expect(first_advance(natural), first_advance(baseline), "identical native opening duration")
    observed = list(dict.fromkeys(r[0xFC] for r in natural.values() if r[0x35] & 2))
    expect(observed[:7], list(range(7)), "automatic native timing advances every slide")
    expect(natural[4900][0x35] & 2, 0, "automatic playback ends")
    print("PASS reload, Start skip and automatic playback", flush=True)

    select(0, 4)
    other = play(COOP + "1000 A\n1008 -\n", 1010, 1100)
    expect(other[1100][0x444], 0, "Abobo in P2 retains P1's standard prologue")
    select(4, 0, 2)
    later = play(NEW_GAME, 1030, 1400)
    expect((later[1400][0x422], later[1400][0x35] & 2), (1, 0),
           "level selector does not play the campaign opening over mission 2")
    print("PASS shared P1 prologue and level-select compatibility", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--evidence", type=Path, help="keep the verification captures in this directory")
    args = parser.parse_args()
    exe = args.exe.resolve(strict=True)
    rom = args.rom.resolve(strict=True)
    if args.evidence:
        args.evidence.mkdir(parents=True)
        check(exe, rom, args.evidence.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix="dd2-abobo-intro-") as folder:
            check(exe, rom, Path(folder))
