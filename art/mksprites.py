#!/usr/bin/env python3
"""!QEMU's sprite files from qemu-1024.png, as Strada's mksprites.py makes its own.

  mksprites.py OUT_DIR    writes !Sprites,ff9 and !Sprites11,ff9

Each holds !qemu and sm!qemu, and for the icon bar icon of a computer that's on
!qemux86, !qemuppc, !qemuarm and !qemum68k: the same picture with a badge in the
corner, the chip of cpu-*.png. (There are no ARM or 68000 computers yet. There's
only room for 68k on that one.) They have 32 bits a pixel with an 8-bit alpha mask (bit 31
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

# The processor's name, drawn dot by dot: shrunk this far the picture's own
# lettering can't be read. By the sprite's width: 40 or 80 pixels.
LETTERS = {40: {
    'x': '... ... #.# .#. #.#',
    '8': '### #.# ### #.# ###',
    '6': '### #.. ### #.# ###',
    'P': '### #.# ### #.. #..',
    'C': '### #.. #.. #.. ###',
    'A': '.#. #.# ### #.# #.#',
    'R': '##. #.# ##. #.# #.#',
    'M': '#...# ##.## #.#.# #...# #...#',
    'k': '#.. #.# ##. ##. #.#'}, 80: {
    'x': '...... ...... ##..## ##..## .####. ..##.. .####. ##..## ##..##',
    '8': '.####. ##..## ##..## ##..## .####. ##..## ##..## ##..## .####.',
    '6': '.####. ##..## ##.... ##.... #####. ##..## ##..## ##..## .####.',
    'P': '#####. ##..## ##..## ##..## #####. ##.... ##.... ##.... ##....',
    'C': '.####. ##..## ##.... ##.... ##.... ##.... ##.... ##..## .####.',
    'A': '.####. ##..## ##..## ##..## ###### ##..## ##..## ##..## ##..##',
    'R': '#####. ##..## ##..## ##..## #####. ####.. ##.##. ##..## ##..##',
    'M': '##....## ###..### ######## ##.##.## ##.##.## ##....## ##....## '
         '##....## ##....##',
    'k': '##.... ##.... ##..## ##.##. ####.. ####.. ##.##. ##..## ##..##'}}

def chip(leaf):
    """The chip alone, square, without its ring and legs, and its lettering painted out."""
    im = Image.open(os.path.join(HERE, leaf)).convert('RGBA')
    k = im.width / 2048                 # as measured on the 2048-pixel picture
    x0, x1, y0, y1 = (round(v * k) for v in (610, 1440, 855, 1210))
    top, bottom = (im.crop((x0, y, x1, y + 1)) for y in (y0, y1))
    for y in range(y0, y1):
        im.paste(Image.blend(top, bottom, (y - y0) / (y1 - y0)), (x0, y))
    return im.crop([round(v * k) for v in (388, 388, 1660, 1660)])

def badge(im, source, text):
    size = im.width * 19 // 40
    x0, y0 = im.width - size, im.height - size
    edge = im.width // 40               # a dark line round it
    im.paste((10, 20, 34, 255), (x0, y0, x0 + size, y0 + size))
    im.alpha_composite(draw(source, size - 2 * edge), (x0 + edge, y0 + edge))
    letters = [LETTERS[im.width][c].split() for c in text]
    x0 += (size - sum(len(c[0]) + 1 for c in letters) + 1) // 2
    y0 += (size - len(letters[0])) // 2
    for c in letters:
        for y, row in enumerate(c):
            for x, dot in enumerate(row):
                if dot == '#':
                    im.putpixel((x0 + x, y0 + y), (255, 255, 255, 255))
        x0 += len(c[0]) + 1
    return im

def draw(source, width):
    height = round(source.height * width / source.width)
    # premultiplied, so that the outline keeps its own colour at the edges
    im = source.convert('RGBa').resize((width, height), Image.LANCZOS)
    im = im.convert('RGBA')
    rgb = im.convert('RGB').filter(ImageFilter.UnsharpMask(0.6, 60, 0))
    rgb.putalpha(im.getchannel('A'))
    return rgb

def sprite(name, source, width, mode, *chip_and_text):
    im = draw(source, width)
    if chip_and_text:
        badge(im, *chip_and_text)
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
    app = art('qemu-1024.png', 128)
    cpus = [(n, chip('cpu-%s.png' % n), t) for n, t in
            (('x86', 'x86'), ('ppc', 'PPC'), ('arm', 'ARM'), ('m68k', '68k'))]
    for leaf, w, mode in ('!Sprites', 40, 0x301680B5), ('!Sprites11', 80, 0x302D0169):
        with open(os.path.join(out, leaf + ',ff9'), 'wb') as f:
            f.write(area([sprite('!qemu', app, w, mode), sprite('sm!qemu', app, w // 2, mode)] +
                         [sprite('!qemu' + n, app, w, mode, c, t) for n, c, t in cpus]))
