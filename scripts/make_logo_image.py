"""Turns the Hurbex logo (docs/brand/hurbex-logo.png, white on black) into the picture the app
shows on its start-up screen: assets/images/logo.tga (run: python scripts/make_logo_image.py).

White letters (#f2f2f2) on a transparent background: the brightness of each pixel of the logo
becomes its opacity, so the soft edges stay soft. Cropped to the letters, 880 pixels wide.
Uncompressed 32-bit TGA with rows from the top: the only format the RmlUi DX11 backend reads.

Needs Pillow (pip install pillow), a development tool only: nothing is added to Hurbex itself.
Made by the Hurbex project: same licence as the code (MIT).
"""
import os

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = os.path.join(ROOT, 'docs', 'brand', 'hurbex-logo.png')
TARGET = os.path.join(ROOT, 'assets', 'images', 'logo.tga')
WIDTH = 880
WHITE = (242, 242, 242)


def main():
    grey = Image.open(SOURCE).convert('L')
    letters = grey.crop(grey.point(lambda v: 255 if v > 60 else 0).getbbox())
    height = round(letters.height * WIDTH / letters.width)
    alpha = letters.resize((WIDTH, height), Image.LANCZOS)
    picture = Image.new('RGBA', (WIDTH, height), WHITE + (255,))
    picture.putalpha(alpha)

    rgba = picture.tobytes()
    bgra = bytearray(len(rgba))
    bgra[0::4], bgra[1::4], bgra[2::4], bgra[3::4] = rgba[2::4], rgba[1::4], rgba[0::4], rgba[3::4]
    # 18-byte header: uncompressed colour (2), size, 32 bits, rows from the top + 8 alpha bits (0x28).
    header = bytes([0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    WIDTH & 255, WIDTH >> 8, height & 255, height >> 8, 32, 0x28])
    with open(TARGET, 'wb') as out:
        out.write(header + bytes(bgra))
    print(f'{TARGET}: {WIDTH} x {height}')


if __name__ == '__main__':
    main()
