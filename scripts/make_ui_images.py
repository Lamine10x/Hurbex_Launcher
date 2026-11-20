"""Draws the two pre-drawn images of the home screen (run: python scripts/make_ui_images.py).

Why images and not CSS gradients: on a modest graphics chip (Intel UHD 600) a full-screen
radial gradient and a blurred box-shadow are computed again for every pixel at every frame,
which halved the frame rate (bench/README.md). A small texture stretched by the GPU costs
almost nothing. The RmlUi DX11 backend reads uncompressed 32-bit TGA only.

- ambient-vignette.tga: black, transparent in the middle, the same stops as the former
  radial-gradient(ellipse farthest-corner at 55% 42%, transparent 0%, #000000b4 55%, #000 100%).
- card-shadow.tga: a soft black ellipse under the selected card (former box-shadow #0008 0 18dp 40dp).
- scanlines.tga: dark lines one row out of two, like an old TV (retro mode, Konami code).
Made by the Hurbex project: same licence as the code (MIT).
"""
import math
import os
import struct

HERE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'assets', 'images')


def write_tga(path, width, height, alpha_of):
    """Black pixels; alpha_of(x, y) gives 0-255. Top-left origin (descriptor bit 5) + 8 alpha bits."""
    header = struct.pack('<BBBHHBHHHHBB', 0, 0, 2, 0, 0, 0, 0, 0, width, height, 32, 0x28)
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            pixels += bytes((0, 0, 0, max(0, min(255, int(round(alpha_of(x, y)))))))
    with open(path, 'wb') as f:
        f.write(header + pixels)


def vignette(width=320, height=200):
    cx, cy = 0.55, 0.42
    # farthest-corner ellipse, in "fraction of the width / height" units (stays right when stretched)
    rx = max(cx, 1 - cx) * math.sqrt(2)
    ry = max(cy, 1 - cy) * math.sqrt(2)
    bayer = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]  # dither: no visible bands

    def alpha(x, y):
        u = (x + 0.5) / width
        v = (y + 0.5) / height
        d = math.hypot((u - cx) / rx, (v - cy) / ry)
        if d <= 0.55:
            a = 180 * d / 0.55
        else:
            a = 180 + (255 - 180) * min(1.0, (d - 0.55) / 0.45)
        return a + (bayer[y % 4][x % 4] / 16 - 0.5)

    write_tga(os.path.join(HERE, 'ambient-vignette.tga'), width, height, alpha)


def card_shadow(width=128, height=56):
    def alpha(x, y):
        u = (x + 0.5) / width * 2 - 1
        v = (y + 0.5) / height * 2 - 1
        d2 = u * u + v * v
        # gaussian-like falloff that reaches exactly 0 at the border
        return 136 * max(0.0, (math.exp(-3 * d2) - math.exp(-3)) / (1 - math.exp(-3)))

    write_tga(os.path.join(HERE, 'card-shadow.tga'), width, height, alpha)


def scanlines(width=4, height=400):
    write_tga(os.path.join(HERE, 'scanlines.tga'), width, height, lambda x, y: 90 if y % 2 == 0 else 0)


if __name__ == '__main__':
    vignette()
    card_shadow()
    scanlines()
    print('ok')
