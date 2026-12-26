#!/usr/bin/env python3
"""!QEMU's sprite files from qemu-1024.png, as Strada's mksprites.py makes its own.

  mksprites.py OUT_DIR    writes !Sprites,ff9 and !Sprites11,ff9

Each holds !qemu and sm!qemu, 32 bits a pixel with an 8-bit alpha mask (bit 31
of the mode word), so that the outline blends into whatever is behind it. A
sprite is as big as the artwork itself, with no empty rows or columns round it.
!Sprites: 40 and 20 pixels wide at 90 dpi. !Sprites11: 80 and 40 at 180 dpi,
which the Wimp takes in high resolution modes only.

Copyright (C) 2026 Andrew Youll. GPL-2.0-or-later."""
import os, struct, sys
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = Image.open(os.path.join(HERE, 'qemu-1024.png')).convert('RGBA')
ART = SOURCE.crop(SOURCE.getchannel('A').point(lambda v: 255 if v > 16 else 0).getbbox())

def draw(width):
    height = round(ART.height * width / ART.width)
    # premultiplied, so that the outline keeps its own colour at the edges
    im = ART.convert('RGBa').resize((width, height), Image.LANCZOS)
    im = im.convert('RGBA')
    rgb = im.convert('RGB').filter(ImageFilter.UnsharpMask(0.6, 60, 0))
    rgb.putalpha(im.getchannel('A'))
    return rgb

def sprite(name, width, mode):
    im = draw(width)
    w, height = im.size
    image, mask = bytearray(), bytearray()
    for y in range(height):
        row = bytearray((w + 3) & ~3)
        for x in range(w):
            r, g, b, a = im.getpixel((x, y))
            row[x] = a
            image += struct.pack('<I', (r | g << 8 | b << 16) if a else 0)
        mask += row
    return struct.pack('<I12s7I', 44 + len(image) + len(mask),
                       name.encode().ljust(12, b'\0'), w - 1, height - 1, 0, 31,
                       44, 44 + len(image), mode | 1 << 31) + image + mask

def area(sprites):
    body = b''.join(sprites)
    return struct.pack('<3I', len(sprites), 16, 16 + len(body)) + body

if __name__ == '__main__':
    out = sys.argv[1]
    for leaf, w, mode in ('!Sprites', 40, 0x301680B5), ('!Sprites11', 80, 0x302D0169):
        with open(os.path.join(out, leaf + ',ff9'), 'wb') as f:
            f.write(area([sprite('!qemu', w, mode), sprite('sm!qemu', w // 2, mode)]))
