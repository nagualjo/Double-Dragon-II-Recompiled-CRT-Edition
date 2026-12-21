"""Read 32 by 48 RGBA ladder drawings for the MOD."""
import struct
import zlib

WIDTH, HEIGHT = 32, 48


def paeth(left, above, corner):
    guess = left + above - corner
    return min((left, above, corner), key=lambda value: abs(guess - value))


def rgba_rows(path, height=HEIGHT):
    """Read the non-interlaced RGBA export from GIMP using the PNG row filters."""
    data = path.read_bytes()
    header = (WIDTH, height, 8, 6, 0, 0, 0)
    if data[:16] != b"\x89PNG\r\n\x1a\n\x00\x00\x00\x0dIHDR" or len(data) < 33:
        raise ValueError(f"{path.name}: invalid PNG header")
    if struct.unpack_from(">IIBBBBB", data, 16) != header:
        raise ValueError(f"{path.name}: export a {WIDTH}x{height}, 8-bit RGBA PNG without interlace")

    offset, compressed = 8, bytearray()
    while offset + 12 <= len(data):
        size, tag = struct.unpack_from(">I4s", data, offset)
        if offset + size + 12 > len(data):
            raise ValueError(f"{path.name}: truncated PNG chunk")
        if tag == b"IDAT":
            compressed.extend(data[offset + 8:offset + 8 + size])
        if tag == b"IEND":
            break
        offset += size + 12

    raw = zlib.decompress(compressed)
    stride = WIDTH * 4
    if len(raw) != height * (stride + 1):
        raise ValueError(f"{path.name}: unexpected PNG data length")
    previous = bytearray(stride)
    for base in range(0, len(raw), stride + 1):
        mode = raw[base]
        if mode > 4:
            raise ValueError(f"{path.name}: unsupported PNG row filter {mode}")
        row = bytearray(raw[base + 1:base + 1 + stride])
        if mode:
            for i in range(stride):
                left = row[i - 4] if i >= 4 else 0
                above = previous[i]
                corner = previous[i - 4] if i >= 4 else 0
                if mode == 1:
                    delta = left
                elif mode == 2:
                    delta = above
                elif mode == 3:
                    delta = (left + above) // 2
                else:
                    delta = paeth(left, above, corner)
                row[i] = (row[i] + delta) & 255
        yield tuple(tuple(row[i:i + 4]) for i in range(0, stride, 4))
        previous = row


def palette_picture(path, native_inks, height=HEIGHT):
    """Map opaque pixels to exact native palette indices. Keep transparency at 0."""
    picture = []
    for y, row in enumerate(rgba_rows(path, height)):
        indices = []
        for x, (r, g, b, alpha) in enumerate(row):
            if alpha == 0:
                indices.append(0)
            elif alpha != 255 or (r, g, b) not in native_inks:
                raise ValueError(f"{path.name}: unsupported alpha or colour at {x},{y}")
            else:
                indices.append(native_inks[r, g, b])
        picture.append(tuple(indices))
    return tuple(picture)
