"""Draws Hurbex's application icon (run: python scripts/make_icon.py).

The logo of the header (ui/styles/header.rcss, .mark .square): a white square with rounded
corners, leaning (skewX -12 degrees), here on a dark rounded tile so that it shows on a light
or a dark taskbar. One .ico file with the sizes Windows asks for (16 to 256 pixels), each one a
PNG inside the .ico. Only the Python standard library: no extra tool.

Output: src/app/hurbex.ico (built into hurbex.exe by src/app/hurbex.rc).
Made by the Hurbex project: same licence as the code (MIT).
"""
import math
import os
import struct
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'src', 'app', 'hurbex.ico')

TILE = (17, 17, 17)        # #111111, the screens' black
MARK = (242, 242, 242)     # #f2f2f2, the logo's white
SKEW = math.tan(math.radians(12))


def inside_rounded(x, y, half, radius):
    """Is (x, y) inside a square of side 2*half centred on 0, corners rounded by radius?"""
    cx = min(max(abs(x), 0.0), half - radius)
    cy = min(max(abs(y), 0.0), half - radius)
    if abs(x) > half or abs(y) > half:
        return False
    if abs(x) <= half - radius or abs(y) <= half - radius:
        return True
    return (abs(x) - cx) ** 2 + (abs(y) - cy) ** 2 <= radius * radius


def draw(size):
    """RGBA pixels of the icon at this size (4 x 4 samples per pixel: smooth edges)."""
    samples = 4
    pixels = bytearray()
    tile_half, tile_radius = 0.5, 0.22          # in "fraction of the icon"
    mark_half, mark_radius = 0.27, 0.27 * 6 / 11  # the header: 22 dp square, 6 dp corners
    for py in range(size):
        for px in range(size):
            tile = mark = 0
            for sy in range(samples):
                for sx in range(samples):
                    u = (px + (sx + 0.5) / samples) / size - 0.5
                    v = (py + (sy + 0.5) / samples) / size - 0.5
                    if inside_rounded(u, v, tile_half, tile_radius):
                        tile += 1
                        # skewX(-12deg) moves the top to the right (x + 0.21 y, y up): undo it
                        if inside_rounded(u + SKEW * v, v, mark_half, mark_radius):
                            mark += 1
            n = samples * samples
            alpha = tile / n
            m = mark / tile if tile else 0
            colour = [round(TILE[i] * (1 - m) + MARK[i] * m) for i in range(3)]
            pixels += bytes(colour + [round(255 * alpha)])
    return bytes(pixels)


def png(size, rgba):
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data) & 0xFFFFFFFF)

    rows = b''.join(b'\x00' + rgba[y * size * 4:(y + 1) * size * 4] for y in range(size))
    header = struct.pack('>IIBBBBB', size, size, 8, 6, 0, 0, 0)  # 8 bits, RGBA
    return b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(rows, 9)) + chunk(b'IEND', b'')


def main():
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    images = [png(s, draw(s)) for s in sizes]
    offset = 6 + 16 * len(sizes)
    directory = b''
    for s, data in zip(sizes, images):
        directory += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(data), offset)
        offset += len(data)
    with open(OUT, 'wb') as f:
        f.write(struct.pack('<HHH', 0, 1, len(sizes)) + directory + b''.join(images))
    print('ok', OUT)


if __name__ == '__main__':
    main()
