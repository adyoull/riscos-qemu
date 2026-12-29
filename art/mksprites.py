#!/usr/bin/env python3
"""!QEMU's sprite files from qemu-1024.png, as Strada's mksprites.py makes its own.

  mksprites.py OUT_DIR    writes !Sprites,ff9 and !Sprites11,ff9

Each holds !qemu and sm!qemu, and !qemux86 and !qemuppc, from cpu-*.png, which
a computer that's on has on the icon bar. (cpu-arm.png and cpu-m68k.png are for
processors that aren't offered yet.) They have 32 bits a pixel with an 8-bit alpha mask (bit 31
of the mode word), so that the outline blends into whatever is behind it. A
sprite is as big as the artwork itself, with no empty rows or columns round it.
!Sprites: 40 and 20 pixels wide at 90 dpi. !Sprites11: 80 and 40 at 180 dpi,
which the Wimp takes in high resolution modes only.

Copyright (C) 2026 Andrew Youll. GPL-2.0-or-later."""
import os, struct, sys
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))

def art(leaf, least):
    """The picture without its surround: what's no more solid than least."""
    im = Image.open(os.path.join(HERE, leaf)).convert('RGBA')
    return im.crop(im.getchannel('A').point(lambda v: 255 if v > least else 0).getbbox())

# The processor's name, drawn dot by dot: shrunk to 40 pixels wide the picture's
# own lettering is hard to read. At 80 it's clear, and is left as it is.
LETTERS = {
    'x': '..... ..... ##.## .###. ..#.. .###. ##.##',
    '8': '.###. ##.## ##.## .###. ##.## ##.## .###.',
    '6': '.###. ##... ##... ####. ##.## ##.## .###.',
    'P': '####. ##.## ##.## ####. ##... ##... ##...',
    'C': '.###. ##.## ##... ##... ##... ##.## .###.'}

def blank(im):
    """The chip with the lettering painted out: from just above to just below."""
    k = im.width / 1846                 # as measured on the 2048-pixel picture
    x0, x1, y0, y1 = (round(v * k) for v in (510, 1340, 755, 1110))
    top, bottom = (im.crop((x0, y, x1, y + 1)) for y in (y0, y1))
    for y in range(y0, y1):
        im.paste(Image.blend(top, bottom, (y - y0) / (y1 - y0)), (x0, y))
    return im

def name(im, text):
    x0, y0 = (im.width - 17) // 2, (im.height - 7) // 2
    for n, c in enumerate(text):
        for y, row in enumerate(LETTERS[c].split()):
            for x, dot in enumerate(row):
                if dot == '#':
                    im.putpixel((x0 + 6 * n + x, y0 + y), (250, 252, 255, 255))
    return im

def draw(source, width):
    height = round(source.height * width / source.width)
    # premultiplied, so that the outline keeps its own colour at the edges
    im = source.convert('RGBa').resize((width, height), Image.LANCZOS)
    im = im.convert('RGBA')
    rgb = im.convert('RGB').filter(ImageFilter.UnsharpMask(0.6, 60, 0))
    rgb.putalpha(im.getchannel('A'))
    return rgb

def sprite(sname, source, width, mode, text=None):
    im = draw(blank(source.copy()) if text and width == 40 else source, width)
    if text and width == 40:
        name(im, text)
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
                       sname.encode().ljust(12, b'\0'), w - 1, height - 1, 0, 31,
                       44, 44 + len(image), mode | 1 << 31) + image + mask

def area(sprites):
    body = b''.join(sprites)
    return struct.pack('<3I', len(sprites), 16, 16 + len(body)) + body

if __name__ == '__main__':
    out = sys.argv[1]
    app = art('qemu-1024.png', 16)
    x86, ppc = (art('cpu-%s.png' % n, 128) for n in ('x86', 'ppc'))
    for leaf, w, mode in ('!Sprites', 40, 0x301680B5), ('!Sprites11', 80, 0x302D0169):
        with open(os.path.join(out, leaf + ',ff9'), 'wb') as f:
            f.write(area([sprite('!qemu', app, w, mode), sprite('sm!qemu', app, w // 2, mode),
                          sprite('!qemux86', x86, w, mode, 'x86'),
                          sprite('!qemuppc', ppc, w, mode, 'PPC')]))
