#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Andrew Youll
"""gltable.py GL.h GLEXT.h GUEST.h HOST.inc: OpenGL's plain functions, from Khronos's prototypes

GUEST.h has the Mac's side of each (it puts the arguments in the queue) and
the list of all that the library exports. HOST.inc is QEMU's side.

Mac OS and gcc pass arguments differently: on a Mac a float also takes up the
integer registers it would have needed. So where an integer comes after a
float, ours has unused integers in between.
"""
import re, sys

PLAIN = {'GLenum': 'i', 'GLboolean': 'i', 'GLbitfield': 'i', 'GLbyte': 'i', 'GLshort': 'i', 'GLint': 'i', 'GLsizei': 'i',
         'GLubyte': 'i', 'GLushort': 'i', 'GLuint': 'i', 'GLfloat': 'f', 'GLclampf': 'f', 'GLdouble': 'd', 'GLclampd': 'd'}
# written out in gl.c (guest) and mac-gl.c (host)
BY_HAND = '''glIsEnabled glRenderMode glGetError glGetString glIsList glGenLists glAreTexturesResident glIsTexture
 glPolygonStipple glEdgeFlagv glGetBooleanv glGetDoublev glGetFloatv glGetIntegerv glCallLists glVertexPointer
 glNormalPointer glColorPointer glTexCoordPointer glGetPointerv glDrawElements glInterleavedArrays glGetLightfv
 glGetLightiv glGetMaterialfv glGetMaterialiv glPixelMapfv glBitmap glReadPixels glDrawPixels glGetTexEnvfv glGetTexEnviv
 glGetTexParameterfv glGetTexParameteriv glGetTexLevelParameterfv glGetTexLevelParameteriv glTexImage1D glTexImage2D
 glGenTextures glDeleteTextures glTexSubImage1D glTexSubImage2D glDrawRangeElements glTexImage3D glTexSubImage3D
 glCompressedTexImage2D glCompressedTexSubImage2D glDrawArrays glArrayElement glEnableClientState glDisableClientState
 glPushClientAttrib glPopClientAttrib glPixelStoref glPixelStorei glFinish glFlush glClientActiveTexture glNewList
 glDrawBuffer glReadBuffer glBindTexture glDeleteLists glLockArraysEXT glUnlockArraysEXT glGetTexImage'''.split()
# also known as
ALSO = {'glActiveTextureARB': 'glActiveTexture', 'glClientActiveTextureARB': 'glClientActiveTexture',
        'glBlendColorEXT': 'glBlendColor', 'glBlendEquationEXT': 'glBlendEquation',
        'glDrawRangeElementsEXT': 'glDrawRangeElements', 'glCompressedTexImage2DARB': 'glCompressedTexImage2D',
        'glCompressedTexSubImage2DARB': 'glCompressedTexSubImage2D', 'glSampleCoverageARB': 'glSampleCoverage',
        'glSamplePassARB': None, 'glLoadTransposeMatrixfARB': 'glLoadTransposeMatrixf',
        'glMultTransposeMatrixfARB': 'glMultTransposeMatrixf', 'glLoadTransposeMatrixdARB': 'glLoadTransposeMatrixd',
        'glMultTransposeMatrixdARB': 'glMultTransposeMatrixd', 'glPointParameterfARB': 'glPointParameterf',
        'glPointParameterfvARB': 'glPointParameterfv', 'glPointParameterfEXT': 'glPointParameterf',
        'glPointParameterfvEXT': 'glPointParameterfv'}
for t in ('', 'EXT'):
    for x in 'fogCoordf fogCoordfv fogCoordd fogCoorddv secondaryColor3f secondaryColor3fv secondaryColor3ub secondaryColor3ubv secondaryColor3b secondaryColor3bv'.split():
        ALSO['gl' + x[0].upper() + x[1:] + 'EXT'] = 'gl' + x[0].upper() + x[1:]
EXTRA = '''void glFogCoordf (GLfloat coord);
void glFogCoordfv (const GLfloat *coord);
void glFogCoordd (GLdouble coord);
void glFogCoorddv (const GLdouble *coord);
void glPointParameterf (GLenum pname, GLfloat param);
void glPointParameterfv (GLenum pname, const GLfloat *params);
void glBlendFuncSeparate (GLenum a, GLenum b, GLenum c, GLenum d);
void glSecondaryColor3f (GLfloat r, GLfloat g, GLfloat b);
void glSecondaryColor3fv (const GLfloat *v);
void glSecondaryColor3ub (GLubyte r, GLubyte g, GLubyte b);
void glSecondaryColor3ubv (const GLubyte *v);
void glSecondaryColor3b (GLbyte r, GLbyte g, GLbyte b);
void glSecondaryColor3bv (const GLbyte *v);'''
# (names before a pointer, how many it has, by the last name): 1 unless the name is in the list
VECTORS = {'glLight': (2, {0x1200: 4, 0x1201: 4, 0x1202: 4, 0x1203: 4, 0x1204: 3}), 'glLightModel': (1, {0x0b53: 4}),
           'glMaterial': (2, {0x1200: 4, 0x1201: 4, 0x1202: 4, 0x1600: 4, 0x1602: 4, 0x1603: 3}),
           'glTexGen': (2, {0x2501: 4, 0x2502: 4}), 'glTexEnv': (2, {0x2201: 4}), 'glTexParameter': (2, {0x1004: 4}),
           'glFog': (1, {0x0b66: 4}), 'glPointParameter': (1, {0x8129: 3})}
VERTEX = re.compile(r'^gl(Vertex|Normal|Color|TexCoord|RasterPos|Index|MultiTexCoord|Rect|SecondaryColor|FogCoord)(\d?)(b|s|i|f|d|ub|us|ui)(v?)(ARB)?$')
CTYPE = {'b': 'signed char', 's': 'i16', 'i': 'i32', 'f': 'float', 'd': 'double', 'ub': 'u8', 'us': 'u16', 'ui': 'u32'}


def prototypes(text):
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    text = re.sub(r'\\\n', ' ', text)
    out = {}
    for line in re.findall(r'^\s*GLAPI\s[^;]*;', text, flags=re.M):
        m = re.match(r'\s*GLAPI\s+(.*?)\s*(?:GLAPIENTRY|APIENTRY)\s+(gl\w+)\s*\(\s*(.*?)\s*\)\s*;', line, flags=re.S)
        if m:
            out[m[2]] = (' '.join(m[1].split()), args(m[3]))
    return out


def args(s):
    r = []
    for a in ' '.join(s.split()).split(','):
        a = a.strip()
        if a in ('void', ''):
            continue
        m = re.match(r'(const )?(\w+) ?(\**) ?(\w+)(\[\d+\])?$', a)
        assert m, a
        r.append((m[2], len(m[3]) + (m[5] is not None), m[4]))
    return r


gl = prototypes(open(sys.argv[1]).read())
for m in re.finditer(r'void (gl\w+) \((.*?)\);', EXTRA):
    gl[m[1]] = ('void', args(m[2]))
core11 = set()
text = open(sys.argv[1]).read()
cut = text.index('GL_CONSTANT_COLOR')          # where OpenGL 1.2 begins
core11 = set(prototypes(text[:cut])) - {'glDrawRangeElements', 'glTexImage3D', 'glTexSubImage3D', 'glCopyTexSubImage3D'}

guest, host, exports, numbers, late, stubs = [], [], [], [], [], []


def number(n):
    if n not in numbers:
        numbers.append(n)
    return 'G_' + n[2:]


def call(n):
    if n in core11:
        return n
    if n not in late:
        late.append(n)
    return 'p' + n


def declare(n, kinds):
    """The C parameters, in Mac OS's places. kinds: [(kind, name)]"""
    ints, floats, slot, last = [], [], 0, 0
    for k, a in kinds:
        if k == 'i' or k == 'p':
            ints.append((slot, 'u32 ' + a if k == 'i' else 'const void *' + a))
            last = slot + 1
            slot += 1
        else:
            floats.append(('float ' if k == 'f' else 'double ') + a)
            slot += 1 if k == 'f' else 2
    assert last <= 8 and len(floats) <= 8, n
    out = ['u32 unused%d' % i for i in range(last)]
    for i, d in ints:
        out[i] = d
    return ', '.join(out + floats) or 'void'


def words(kinds):
    c = []
    for i, (k, a) in enumerate(kinds):
        c.append('p[%d] = %s;' % (i, a) if k == 'i' else '((float *)p)[%d] = %s;' % (i, a))
    return ' '.join(c)


def plain(n):
    kinds = [(PLAIN[t], a) for t, _, a in gl[n][1]]
    k = number(n)
    if kinds:
        guest.append('HIDE void %s(%s)\n{\n    u32 *p = gput(%s, %d);\n\n    %s\n}' % (n, declare(n, kinds), k, len(kinds), words(kinds)))
    else:
        guest.append('HIDE void %s(void)\n{\n    gput(%s, 0);\n}' % (n, k))
    host.append('    case %s: %s(%s); break;' % (k, call(n), ', '.join(
        ('F(%d)' if x[0] in 'fd' else '(' + t[0] + ')I(%d)') % i for i, (x, t) in enumerate(zip(kinds, gl[n][1])))))


def vertex(n, m):
    """Vertices and what goes with them: those of doubles go as floats, and a
    pointer's contents as if they'd been given one by one"""
    kind, count, t, v, arb = m[1], int(m[2] or 1), m[3], m[4], m[5]
    if kind == 'Rect':
        count = 4
    to = 'gl%s%s%s' % (kind, m[2], 'f' if t == 'd' else t)
    lead = [('i', 'target')] if kind == 'MultiTexCoord' else []
    p = []
    if v:
        if kind == 'Rect':
            c = 'const %s *v, *w' % CTYPE[t]
            get = ['v[0]', 'v[1]', 'w[0]', 'w[1]']
            sig = 'const %s *v, const %s *w' % (CTYPE[t], CTYPE[t])
        else:
            get = ['v[%d]' % i for i in range(count)]
            sig = ('u32 target, ' if lead else '') + 'const %s *v' % CTYPE[t]
        if t == 'f':                            # only moved, so as whole numbers
            get = ['((const u32 *)%s)[%s]' % (g[0], g[2:-1]) for g in get]
        kinds = lead + [('i' if t != 'd' else 'f', g) for g in get]
    else:
        a = [x[2] for x in gl[n][1]][len(lead):]
        kinds = lead + [('f' if t == 'f' else 'd' if t == 'd' else 'i', x) for x in a]
        sig = declare(n, kinds)
    guest.append('HIDE void %s(%s)\n{\n    u32 *p = gput(%s, %d);\n\n    %s\n}' % (n, sig, number(to), len(kinds), words(kinds)))


def vectors(n):
    m = re.match(r'(gl\w+?)([ifd])v$', n)
    lead, counts = VECTORS[m[1]]
    t = 'f' if m[2] == 'd' else m[2]
    to = m[1] + t + 'v'
    names = ['a', 'b'][:lead]
    c = ' || '.join('%s == 0x%x' % (names[-1], k) for k in counts)
    ct = {'i': 'i32', 'f': 'u32', 'd': 'double'}[m[2]]
    put = '((float *)p)[%d + i]' % lead if m[2] == 'd' else 'p[%d + i]' % lead
    guest.append('HIDE void %s(%s, const %s *v)\n{\n    u32 *p = gput(%s, %d), i, n = %s ? %d : 1;\n\n    %s\n'
                 '    for (i = 0; i < 4; i++) {\n        %s = i < n ? v[i] : 0;\n    }\n}' % (
                     n, ', '.join('u32 ' + x for x in names), ct, number(to), lead + 4, c, max(counts.values()),
                     ' '.join('p[%d] = %s;' % (i, x) for i, x in enumerate(names)), put))


def matrix(n):
    t = n[-1]
    to = n[:-1] + 'f'
    k = number(to)
    body = 'copy(p, m, 16);' if t == 'f' else 'u32 i;\n\n    for (i = 0; i < 16; i++) {\n        ((float *)p)[i] = m[i];\n    }'
    guest.append('HIDE void %s(const %s *m)\n{\n    u32 *p = gput(%s, 16)%s\n}' % (
        n, 'float' if t == 'f' else 'double', k, ';\n\n    ' + body if t == 'f' else ', i;\n\n    ' + body.split('\n\n    ')[1]))


taken = set(BY_HAND)
order = sorted(gl)
for n in order:
    ret, a = gl[n]
    m = VERTEX.match(n)
    v = re.match(r'(gl\w+?)([ifd])v$', n)
    if n in ALSO:
        continue
    if n.endswith('ARB') and n[:-3] in gl:
        if ALSO.get(n, 0) is not None:
            ALSO[n] = n[:-3]
        continue
    if n in taken:
        continue
    if re.match(r'gl(Load|Mult)(Transpose)?Matrix[fd]$', n):
        matrix(n)
    elif n == 'glClipPlane':
        guest.append('HIDE void glClipPlane(u32 plane, const double *v)\n{\n    u32 *p = gput(%s, 5);\n\n    p[0] = plane;\n'
                     '    ((float *)p)[1] = v[0];\n    ((float *)p)[2] = v[1];\n    ((float *)p)[3] = v[2];\n'
                     '    ((float *)p)[4] = v[3];\n}' % number(n))
        host.append('    case G_ClipPlane: { GLdouble v[4] = { F(1), F(2), F(3), F(4) }; glClipPlane(I(0), v); break; }')
    elif m and (m[2] or m[1] in ('Rect', 'Index', 'FogCoord')) and not any(x[1] > 1 for x in a):
        if m[1] != 'Index':
            vertex(n, m)
        else:
            stubs.append(n)
            continue
    elif v and v[1] in VECTORS:
        vectors(n)
    elif ret == 'void' and all(p == 0 and t in PLAIN for t, p, _ in a) and not re.search('Convolution|Histogram|Minmax|ColorTable|ColorSubTable|Eval|Map|CopyTexSubImage3D', n):
        plain(n)
    else:
        stubs.append(n)
        continue
    exports.append(n)
exports += sorted(taken & set(gl) | {'glLockArraysEXT', 'glUnlockArraysEXT'})

for n in ('CompressedTexImage1D CompressedTexImage3D CompressedTexSubImage1D CompressedTexSubImage3D '
          'GetCompressedTexImage').split():
    ALSO['gl%sARB' % n] = 'not_done'
for n in '3d 3dv 3i 3iv 3s 3sv 3ui 3uiv 3us 3usv Pointer'.split():
    ALSO['glSecondaryColor%sEXT' % n] = 'not_done'

done = set(re.findall(r'case (G_\w+):', '\n'.join(host)))
for n in list(numbers):                         # the ones that others are sent as
    if 'G_' + n[2:] in done:
        continue
    m, v = VERTEX.match(n), re.match(r'(gl\w+?)([if])v$', n)
    if m:
        lead = 1 if m[1] == 'MultiTexCoord' else 0
        t = m[3]
        c = 4 if m[1] == 'Rect' else int(m[2] or 1)
        ty = {'b': 'GLbyte', 's': 'GLshort', 'i': 'GLint', 'ub': 'GLubyte', 'us': 'GLushort', 'ui': 'GLuint'}
        a = ['I(0)'] * lead + ['F(%d)' % (i + lead) if t == 'f' else '(%s)I(%d)' % (ty[t], i + lead) for i in range(c)]
        host.append('    case G_%s: %s(%s); break;' % (n[2:], call(n), ', '.join(a)))
    elif v:
        lead = VECTORS[v[1]][0]
        host.append('    case G_%s: { GL%s v[4] = { %s }; %s(%s, v); break; }' % (
            n[2:], 'int' if v[2] == 'i' else 'float', ', '.join('%s(%d)' % ('I' if v[2] == 'i' else 'F', lead + i) for i in range(4)),
            call(n), ', '.join('I(%d)' % i for i in range(lead))))
    else:
        host.append('    case G_%s: { GLfloat v[16]; for (int i = 0; i < 16; i++) { v[i] = F(i); } %s(v); break; }' % (n[2:], call(n)))

dispatch = sorted(core11)
assert len(dispatch) == 336, len(dispatch)
note = '/* Made by gltable.py from Khronos\'s prototypes: don\'t change it here */\n'
least = {}
for h in host:
    c = re.match(r'    case (G_\w+):', h)[1]
    least[c] = 16 if 'v[16]' in h else max([int(x) + 1 for x in re.findall(r'[IF]\((\d+)\)', h)] or [0])
with open(sys.argv[3], 'w') as f:
    f.write(note + 'enum {\n    G_first = X_N,\n' + ''.join('    G_%s,\n' % n[2:] for n in numbers) + '    G_N\n};\n\n#ifdef GUEST\n')
    f.write('\n\n'.join(guest) + '\n\nHIDE void not_done(void)\n{\n}\n\n#define EXPORTS \\\n')
    f.write(''.join('    EXPORT(%s, %s) \\\n' % (n, n) for n in exports))
    f.write(''.join('    EXPORT(%s, %s) \\\n' % (n, t) for n, t in sorted(ALSO.items()) if t == 'not_done' or t in exports))
    f.write(''.join('    EXPORT(%s, not_done) \\\n' % n for n in stubs) + '\n#endif\n')
    f.write('\n/* OpenGL 1.1, in alphabetical order, as in the table that begins Apple\'s AGLContext */\n#define DISPATCH \\\n' +
            ''.join('    DISPATCHED(%s) \\\n' % (n if n in exports else 'not_done') for n in dispatch) + '\n')
with open(sys.argv[4], 'w') as f:
    f.write(note + '#ifdef LATE\n' + ''.join('LATE(%s)\n' % n for n in late) + '#elif defined(LEAST)\n' +
            ''.join('    [%s] = %d,\n' % (c, n) for c, n in least.items() if n) + '#else\n' + '\n'.join(host) + '\n#endif\n')
print('%d calls, %d names, %d not done: %s' % (len(numbers), len(exports) + len(ALSO), len(stubs), ' '.join(x[2:] for x in stubs)))
