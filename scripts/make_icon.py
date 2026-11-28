"""Draws Hurbex's application icon (run: python scripts/make_icon.py).

The H of the Hurbex logo (docs/brand/hurbex-mark.png, white on black), white on a dark rounded
tile so that it shows on a light or a dark taskbar. Drawn once large (1024 px), then scaled down
to every size Windows asks for (16 to 256 pixels), each one a PNG inside the .ico.

Output: src/app/hurbex.ico (built into hurbex.exe by src/app/hurbex.rc; also the installer's icon).
Needs Pillow (pip install pillow), a development tool only: nothing is added to Hurbex itself.
Made by the Hurbex project: same licence as the code (MIT).
"""
import io
import os
import struct

from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MARK = os.path.join(ROOT, 'docs', 'brand', 'hurbex-mark.png')
OUT = os.path.join(ROOT, 'src', 'app', 'hurbex.ico')

TILE = (17, 17, 17)        # #111111, the screens' black
WHITE = (242, 242, 242)    # #f2f2f2, the logo's white
MASTER = 1024
TILE_RADIUS = 0.22         # corners of the tile, as a fraction of its side
MARK_WIDTH = 0.70          # the H takes this much of the tile's width


def master():
    """The icon at 1024 x 1024: the tile, and the H in the middle (its brightness = its opacity)."""
    icon = Image.new('RGBA', (MASTER, MASTER), (0, 0, 0, 0))
    ImageDraw.Draw(icon).rounded_rectangle(
        (0, 0, MASTER - 1, MASTER - 1), radius=round(MASTER * TILE_RADIUS), fill=TILE + (255,))
    grey = Image.open(MARK).convert('L')
    letter = grey.crop(grey.point(lambda v: 255 if v > 60 else 0).getbbox())
    width = round(MASTER * MARK_WIDTH)
    height = round(letter.height * width / letter.width)
    alpha = letter.resize((width, height), Image.LANCZOS)
    mark = Image.new('RGBA', (width, height), WHITE + (255,))
    mark.putalpha(alpha)
    icon.alpha_composite(mark, ((MASTER - width) // 2, (MASTER - height) // 2))
    return icon


def png(image):
    out = io.BytesIO()
    image.save(out, format='PNG', optimize=True)
    return out.getvalue()


def main():
    big = master()
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    images = [png(big.resize((s, s), Image.LANCZOS)) for s in sizes]
    offset = 6 + 16 * len(sizes)
    directory = b''
    for s, data in zip(sizes, images):
        directory += struct.pack('<BBBBHHII', s % 256, s % 256, 0, 0, 1, 32, len(data), offset)
        offset += len(data)
    with open(OUT, 'wb') as f:
        f.write(struct.pack('<HHH', 0, 1, len(sizes)) + directory + b''.join(images))
    big.resize((256, 256), Image.LANCZOS).save(os.path.join(os.environ.get('TEMP', ROOT), 'hurbex-icon-preview.png'))
    print('ok', OUT)


if __name__ == '__main__':
    main()
