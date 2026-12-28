#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Andrew Youll
"""Two donuts in Apple's 3DMF format, one coloured and one textured, for SimpleText: donuts.py DIR"""
import sys
from math import cos, pi, sin

R, C, W = 25, 49, 64


def donut(textured):
    o = ['3DMetafile ( 1 5 Stream toc> )', 'Container (', 'TriGrid ( %d %d' % (R, C)]
    at = [(2 * pi * i / (R - 1), 2 * pi * j / (C - 1), j / (C - 1), i / (R - 1)) for i in range(R) for j in range(C)]
    for a, b, _, _ in at:
        r = 1 + .42 * cos(a)
        o.append('%.5f %.5f %.5f' % (r * cos(b), r * sin(b), .42 * sin(a)))
    o += [')', 'Container ( VertexAttributeSetList ( %d Exclude 0 )' % (R * C)]
    for a, b, u, v in at:
        n = 'Normal ( %.5f %.5f %.5f )' % (cos(a) * cos(b), cos(a) * sin(b), sin(a))
        if textured:
            k = 'ShadingUV ( %.4f %.4f )' % (u * 4, v * 2)
        else:
            k = 'DiffuseColor ( %.2f %.2f %.2f )' % tuple(.5 + .5 * cos(6.28 * u + p) for p in (0, 2, 4))
        o.append('Container ( AttributeSet ( ) %s %s )' % (n, k))
    o.append(')')
    if textured:
        h = ''
        for y in range(W):
            for x in range(W):
                c = (255, 255, 255) if x < 2 or y < 2 else (230, 90 + 2 * y, 20) if x // 8 + y // 8 & 1 else (30, 60 + x * 2, 200)
                h += 'ff%02x%02x%02x' % c
        o.append('Container ( AttributeSet ( ) Container ( TextureShader ( )\nPixmapTexture ( 64 64 256 32 RGB32 BigEndian BigEndian\n0x%s ) ) )' % h)
    return '\n'.join(o + [')']) + '\n'


for name, textured in ('Colours', False), ('Textured', True):
    open(sys.argv[1] + '/' + name, 'w').write(donut(textured))
