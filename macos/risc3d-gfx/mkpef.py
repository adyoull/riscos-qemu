#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Andrew Youll
"""A PowerPC ELF shared object as a Mac OS file: mkpef.py IN.so OUT.bin NAME TYPE CREATOR FRAGMENT [KIND]

OUT.bin is MacBinary: the PEF container is the data fork, and 'cfrg' 0 is in
the resource fork. KIND is app, or lib (the default). All of the object
becomes one section, code and data, so its code can find its data by
distance; the words that hold addresses are relocated by Mac OS. The names
used: init_vector or main_vector (transition vectors in the object's data)
and the import slots that glue.S makes.
"""
import struct, sys, time

LIBRARIES = {'I': b'InterfaceLib', 'N': b'NameRegistryLib', 'R': b'QuickDraw\xaa 3D Accelerator', 'M': b'MathLib'}


def elf(path):
    b = open(path, 'rb').read()
    assert b[:6] == b'\x7fELF\x01\x02'
    phoff, shoff = struct.unpack_from('>II', b, 28)
    phsize, phnum, shsize, shnum = struct.unpack_from('>HHHH', b, 42)
    image = bytearray()
    for i in range(phnum):
        t, off, va, _, fs, ms = struct.unpack_from('>6I', b, phoff + i * phsize)
        if t == 1:
            image += bytes(max(0, va + ms - len(image)))
            image[va:va + fs] = b[off:off + fs]
    sec = [struct.unpack_from('>10I', b, shoff + i * shsize) for i in range(shnum)]
    relocs, symbols = [], {}
    for s in sec:
        if s[1] == 4:                   # RELA
            for o in range(s[4], s[4] + s[5], 12):
                at, info, add = struct.unpack_from('>III', b, o)
                assert info & 255 == 22, 'relocation %d' % (info & 255)     # R_PPC_RELATIVE
                struct.pack_into('>I', image, at, add)
                relocs.append(at)
        if s[1] == 2:                   # symbols
            st = sec[s[6]]
            for o in range(s[4], s[4] + s[5], 16):
                n, v, _, _, _, shndx = struct.unpack_from('>IIIBBH', b, o)
                if shndx:
                    e = b.index(0, st[4] + n)
                    symbols[b[st[4] + n:e].decode()] = v
    return image, sorted(relocs), symbols


def pef(image, relocs, symbols):
    imports = sorted((v, n) for n, v in symbols.items() if n.startswith('imp$'))
    libs = []
    for _, n in imports:
        l = n.split('$')[1]
        if l not in libs:
            libs.append(l)
    # a library's symbols are together
    order = [(l, v, n.split('$')[2]) for l in libs for v, n in imports if n.split('$')[1] == l]
    names, strings = {}, bytearray()

    def string(s):
        if s not in names:
            names[s] = len(strings)
            strings.extend(s + b'\0')
        return names[s]

    table_l = table_s = b''
    first = 0
    for l in libs:
        k = [x for x in order if x[0] == l]
        table_l += struct.pack('>IIIIIBBH', string(LIBRARIES[l]), 0, 0, len(k), first, 0, 0, 0)
        first += len(k)
    for l, v, n in order:
        table_s += struct.pack('>I', 2 << 24 | string(n.encode()))
    words = []
    at = 0

    def to(o):
        nonlocal at
        while at < o:
            n = min(o - at, 4096)
            words.append(0x8000 | n - 1)
            at += n

    # one word at a time, in order of address; an import by its number
    todo = sorted([(o, None) for o in relocs] + [(x[1], i) for i, x in enumerate(order)])
    for o, i in todo:
        assert o >= at and not o & 3
        to(o)
        if i is None:
            words.append(0x4000)        # add where this section is
        elif i < 512:
            words.append(0x6000 | i)    # RelocSmByImport
        at += 4
    assert len(order) < 512
    strings += bytes(-len(strings) % 4)
    relo = 56 + len(table_l) + len(table_s) + 12
    stro = relo + 2 * len(words)
    stro += stro % 4
    main, init = symbols.get('main_vector'), symbols.get('init_vector')
    loader = struct.pack('>iIiIiIIIIIIIII', -1 if main is None else 0, main or 0, -1 if init is None else 0,
                         init or 0, -1, 0, len(libs), len(order), 1, relo, stro, stro + len(strings), 0, 0)
    loader += table_l + table_s + struct.pack('>HHII', 0, 0, len(words), 0)
    loader += struct.pack('>%dH' % len(words), *words)
    loader += bytes(stro - len(loader)) + strings + bytes(4)
    head = struct.pack('>4s4s4sIIIIIHHI', b'Joy!', b'peff', b'pwpc', 1, int(time.time()) + 2082844800 & 0xffffffff,
                       0, 0, 0, 2, 1, 0)
    a = 40 + 2 * 28
    a += -a % 16
    c = a + len(image)
    c += -c % 16
    # section 0: executable data, each process its own copy
    head += struct.pack('>iIIIIIBBBB', -1, 0, len(image), len(image), len(image), a, 6, 1, 4, 0)
    head += struct.pack('>iIIIIIBBBB', -1, 0, 0, 0, len(loader), c, 4, 1, 4, 0)
    out = head + bytes(a - len(head)) + image
    return out + bytes(c - len(out)) + loader


def cfrg(name, kind, length):
    n = bytes([len(name)]) + name
    m = struct.pack('>4sHBBIIIHBBIIIHHH', b'pwpc', 0, 0, 0, 0, 0, 0, 0, 1 if kind == 'app' else 0, 1, 0, 0, 0, 0, 0, 0)
    size = len(m) + len(n)
    n += bytes(-size % 4)
    m = m[:-2] + struct.pack('>H', len(m) + len(n)) + n
    return struct.pack('>IIHHIIIIHH', 0, 0, 0, 1, 0, 0, 0, 0, 0, 1) + m


def resources(items):
    """[(type, id, data)] as a resource fork"""
    data, refs, types = b'', {}, []
    for t, i, d in items:
        refs.setdefault(t, []).append((i, len(data)))
        data += struct.pack('>I', len(d)) + d
    kinds = list(refs)
    lst = struct.pack('>H', len(kinds) - 1)
    o = 2 + 8 * len(kinds)
    body = b''
    for t in kinds:
        lst += struct.pack('>4sHH', t, len(refs[t]) - 1, o + len(body))
        for i, at in refs[t]:
            body += struct.pack('>hHII', i, 0xffff, at, 0)
    m = lst + body
    mp = bytes(22) + struct.pack('>HHH', 0, 28, 28 + len(m)) + m
    head = struct.pack('>IIII', 256, 256 + len(data), len(data), len(mp))
    return head + bytes(240) + data + head + mp[16:]


def crc(b):
    c = 0
    for x in b:
        c ^= x << 8
        for _ in range(8):
            c = (c << 1 ^ (0x1021 if c & 0x8000 else 0)) & 0xffff
    return c


def macbinary(name, ftype, creator, data, rsrc, flags=0):
    now = int(time.time()) + 2082844800 & 0xffffffff
    h = bytearray(128)
    h[1] = len(name)
    h[2:2 + len(name)] = name
    h[65:69], h[69:73] = ftype, creator
    h[73] = flags >> 8
    struct.pack_into('>IIII', h, 83, len(data), len(rsrc), now, now)
    h[101] = flags & 255
    h[122] = h[123] = 129
    struct.pack_into('>H', h, 124, crc(h[:124]))
    return bytes(h) + data + bytes(-len(data) % 128) + rsrc + bytes(-len(rsrc) % 128)


if __name__ == '__main__':
    so, out, name, ftype, creator, frag = sys.argv[1:7]
    kind = sys.argv[7] if len(sys.argv) > 7 else 'lib'
    p = pef(*elf(so))
    items = [(b'cfrg', 0, cfrg(frag.encode('mac-roman'), kind, len(p)))]
    if kind == 'app':                   # 'SIZE': 32-bit clean, takes events in the background; 4 MB
        items.append((b'SIZE', -1, struct.pack('>HII', 0x58c0, 4 << 20, 2 << 20)))
    open(out, 'wb').write(macbinary(name.encode('mac-roman'), ftype.encode(), creator.encode(), p, resources(items)))
    print('%s: %d bytes' % (out, len(p)))
