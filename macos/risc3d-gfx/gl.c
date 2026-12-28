/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * OpenGL for Mac OS 9 in QEMU: the shared library OpenGLLibrary, with what
 * Apple's has (OpenGL 1.2 and AGL). Each call goes into memory shared with
 * QEMU's card, and the computer that QEMU runs on does it with its own
 * OpenGL. The Mac's processor doesn't turn, light or draw anything.
 *
 * Calls without an answer are only put in the queue. What an array or a
 * picture has is copied, as OpenGL says it's read at once. A few things are
 * known here, so that asking doesn't have to wait: the arrays, how pictures
 * are packed, and new names for textures and lists.
 */
#include "queue.h"

typedef struct {
    u32 size, type, stride;
    const u8 *p;
    u8 on, sent;                        /* SENT: while it's locked */
} Array;

typedef struct {
    i32 align, row, skip_rows, skip;
} Store;

typedef struct {
    Array a[A_N];
    u32 unit;
    Store in, out;
} Client;

typedef struct {
    u32 full, twice, depth, stencil, alpha;
} Format;

#define DISPATCHES 512

typedef struct {
    /* As Apple's begins. Programs can use it, and OpenGLUtility does */
    void *rend;
    const Vector *disp[DISPATCHES];
    /* Ours */
    u32 number;
    Format f;
    Port *port;
    i32 w, h, full;                     /* FULL: the whole screen, W by H */
    u32 sized, shown, lock_first, lock_count, interval, depth;
    Client c, pushed[8];
} Context;

/* Apple's has this variable too, and OpenGLUtility looks at it */
HIDE Context *x_glc_cc;
#define C x_glc_cc

static Context *mine[GL_CONTEXTS];       /* this program's */
static u32 agl_error, trash[64];
static u8 textures[8192];               /* bits: the names in use */
static u32 next_texture = 1, next_list = 1;

/* ---- the queue ---------------------------------------------------------- */

static u32 *gput(u32 fn, u32 n)
{
    Shared *s = shared;
    u32 at, *p;

    if (!C) {
        return trash;
    }
    if (s->gl != C) {
        s->gl = C;
        gput(X_USE, 1)[0] = C->number;
    }
    at = s->used;
    if (at + 4 * n + 4 > room) {
        run();
        at = 0;
    }
    p = (u32 *)(s->queue + at);
    s->used = at + 4 * n + 4;
    *p = W_GL | fn << 16 | (n + 1);
    return p + 1;
}

#define GUEST
#include "gl-gen.h"

#define CHUNK 0x20000

/* N bytes for the next command */
static void send(const u8 *from, u32 bytes)
{
    u32 at, n, *p;

    for (at = 0; at < bytes; at += n) {
        n = bytes - at < CHUNK ? bytes - at : CHUNK;
        p = gput(X_DATA, 3 + (n + 3) / 4);
        p[0] = at;
        p[1] = bytes;
        p[2] = n;
        copy(p + 3, from + at, (n + 3) / 4);
    }
}

/* The answer to what's been put, when it's done */
static const u32 *answer(void)
{
    run();
    (void)reg[W_WAIT / 4];
    return (const u32 *)(mem + W_REPLY);
}

/* ---- arrays ------------------------------------------------------------- */

static u32 type_size(u32 type)
{
    switch (type) {
    case 0x1400: case 0x1401:
        return 1;
    case 0x1402: case 0x1403:
        return 2;
    case 0x140a:
        return 8;
    }
    return 4;
}

static void send_array(u32 which, Array *a, u32 first, u32 count)
{
    u32 bytes = a->size * type_size(a->type), stride = a->stride ? a->stride : bytes, *p, i, k, n, w;
    const u8 *from = a->p + first * stride;

    if (stride >= 2 * bytes || stride & 3) {        /* only its own */
        w = (bytes + 3) / 4;
        for (i = 0; i < count; i += n) {
            n = CHUNK / (w * 4);
            n = count - i < n ? count - i : n;
            p = gput(X_DATA, 3 + n * w);
            p[0] = i * w * 4;
            p[1] = count * w * 4;
            p[2] = n * w * 4;
            p += 3;
            if (w == 3) {
                for (k = 0; k < n; k++, from += stride, p += 3) {
                    float x = ((const float *)from)[0], y = ((const float *)from)[1], z = ((const float *)from)[2];

                    ((float *)p)[0] = x;
                    ((float *)p)[1] = y;
                    ((float *)p)[2] = z;
                }
            } else if (w == 2) {
                for (k = 0; k < n; k++, from += stride, p += 2) {
                    *(double *)p = *(const double *)from;
                }
            } else {
                for (k = 0; k < n; k++, from += stride) {
                    const u32 *f = (const u32 *)from;
                    u32 j;

                    for (j = 0; j < w; j++) {
                        *p++ = f[j];
                    }
                }
            }
        }
        stride = w * 4;
    } else {
        send(from, stride * (count - 1) + bytes);
    }
    p = gput(X_ARRAY, 6);
    p[0] = which;
    p[1] = a->size;
    p[2] = a->type;
    p[3] = first;
    p[4] = count;
    p[5] = stride;
}

static int send_arrays(u32 first, u32 count)
{
    Array *a = C->c.a;
    u32 i;

    if (C->lock_count) {
        first = C->lock_first;
        count = C->lock_count;
    }
    for (i = 0; i < A_N; i++, a++) {
        if (a->on && a->p && !a->sent) {
            send_array(i, a, first, count);
            a->sent = C->lock_count != 0;
        }
    }
    return C->c.a[A_VERTEX].on;
}

static void set_array(u32 i, u32 size, u32 type, i32 stride, const void *v)
{
    if (C && i < A_N) {
        Array *a = &C->c.a[i];

        a->size = size;
        a->type = type;
        a->stride = stride;
        a->p = v;
        a->sent = 0;
    }
}

static void enable_array(u32 i, u32 on)
{
    if (C && i < A_N && C->c.a[i].on != on) {
        C->c.a[i].on = on;
        C->c.a[i].sent = 0;
        if (!on) {
            gput(X_ARRAY_OFF, 1)[0] = i;
        }
    }
}

static u32 which_array(u32 name)
{
    switch (name) {
    case 0x8074:
        return A_VERTEX;
    case 0x8075:
        return A_NORMAL;
    case 0x8076:
        return A_COLOR;
    case 0x8078:
        return A_TEX + C->c.unit;
    }
    return A_N;                         /* colour numbers and edges */
}

HIDE void glEnableClientState(u32 name)
{
    if (C) {
        enable_array(which_array(name), 1);
    }
}

HIDE void glDisableClientState(u32 name)
{
    if (C) {
        enable_array(which_array(name), 0);
    }
}

HIDE void glClientActiveTexture(u32 unit)
{
    if (C && unit - 0x84c0 < 8) {
        C->c.unit = unit - 0x84c0;
    }
}

HIDE void glVertexPointer(i32 size, u32 type, i32 stride, const void *v)
{
    set_array(A_VERTEX, size, type, stride, v);
}

HIDE void glNormalPointer(u32 type, i32 stride, const void *v)
{
    set_array(A_NORMAL, 3, type, stride, v);
}

HIDE void glColorPointer(i32 size, u32 type, i32 stride, const void *v)
{
    set_array(A_COLOR, size, type, stride, v);
}

HIDE void glTexCoordPointer(i32 size, u32 type, i32 stride, const void *v)
{
    if (C) {
        set_array(A_TEX + C->c.unit, size, type, stride, v);
    }
}

HIDE void glGetPointerv(u32 name, const void **v)
{
    u32 i = name == 0x808e ? A_VERTEX : name == 0x808f ? A_NORMAL : name == 0x8090 ? A_COLOR :
            name == 0x8092 && C ? A_TEX + C->c.unit : A_N;

    *v = C && i < A_N ? C->c.a[i].p : NULL;
}

HIDE void glInterleavedArrays(u32 format, i32 stride, const u8 *v)
{
    /* texture's size, colour's (5: 4 bytes), normal or not, vertex's */
    static const u8 is[14][4] = {
        { 0, 0, 0, 2 }, { 0, 0, 0, 3 }, { 0, 5, 0, 2 }, { 0, 5, 0, 3 }, { 0, 3, 0, 3 }, { 0, 0, 1, 3 },
        { 0, 4, 1, 3 }, { 2, 0, 0, 3 }, { 4, 0, 0, 4 }, { 2, 5, 0, 3 }, { 2, 3, 0, 3 }, { 2, 0, 1, 3 },
        { 2, 4, 1, 3 }, { 4, 4, 1, 4 }
    };
    const u8 *f = is[format - 0x2a20 < 14 ? format - 0x2a20 : 0];
    u32 c = f[1] == 5 ? 4 : f[1] * 4;

    if (!C || format - 0x2a20 >= 14) {
        return;
    }
    if (!stride) {
        stride = f[0] * 4 + c + f[2] * 12 + f[3] * 4;
    }
    set_array(A_TEX + C->c.unit, f[0], 0x1406, stride, v);
    enable_array(A_TEX + C->c.unit, f[0] != 0);
    v += f[0] * 4;
    set_array(A_COLOR, f[1] == 5 ? 4 : f[1], f[1] == 5 ? 0x1401 : 0x1406, stride, v);
    enable_array(A_COLOR, f[1] != 0);
    v += c;
    set_array(A_NORMAL, 3, 0x1406, stride, v);
    enable_array(A_NORMAL, f[2]);
    v += f[2] * 12;
    set_array(A_VERTEX, f[3], 0x1406, stride, v);
    enable_array(A_VERTEX, 1);
}

HIDE void glLockArraysEXT(i32 first, i32 count)
{
    u32 i;

    if (C && count > 0) {
        C->lock_first = first;
        C->lock_count = count;
        for (i = 0; i < A_N; i++) {
            C->c.a[i].sent = 0;
        }
    }
}

HIDE void glUnlockArraysEXT(void)
{
    u32 i;

    if (C) {
        C->lock_count = 0;
        for (i = 0; i < A_N; i++) {
            C->c.a[i].sent = 0;
        }
    }
}

HIDE void glDrawArrays(u32 mode, i32 first, i32 count)
{
    u32 *p;

    if (C && count > 0 && send_arrays(first, count)) {
        p = gput(X_DRAW_ARRAYS, 3);
        p[0] = mode;
        p[1] = first;
        p[2] = count;
    }
}

HIDE void glDrawRangeElements(u32 mode, u32 from, u32 to, i32 count, u32 type, const void *v)
{
    u32 *p;

    if (C && count > 0 && to >= from && send_arrays(from, to - from + 1)) {
        send(v, count * type_size(type));
        p = gput(X_DRAW_ELEMENTS, 3);
        p[0] = mode;
        p[1] = count;
        p[2] = type;
    }
}

HIDE void glDrawElements(u32 mode, i32 count, u32 type, const void *v)
{
    u32 lo = ~0, hi = 0, k;
    i32 i;

    if (!C || count <= 0) {
        return;
    }
    if (C->lock_count) {
        lo = C->lock_first;
        hi = lo + C->lock_count - 1;
    } else {
        for (i = 0; i < count; i++) {
            k = type == 0x1403 ? ((const u16 *)v)[i] : type == 0x1405 ? ((const u32 *)v)[i] : ((const u8 *)v)[i];
            lo = k < lo ? k : lo;
            hi = k > hi ? k : hi;
        }
    }
    glDrawRangeElements(mode, lo, hi, count, type, v);
}

static void element(const Array *a, u32 n, float *f, int colour)
{
    const u8 *v = a->p + n * (a->stride ? a->stride : a->size * type_size(a->type));
    u32 i;

    f[0] = f[1] = f[2] = 0;
    f[3] = 1;
    for (i = 0; i < a->size; i++) {
        switch (a->type) {
        case 0x1400:
            f[i] = colour ? (2 * ((const signed char *)v)[i] + 1) * (1 / 255.0f) : ((const signed char *)v)[i];
            break;
        case 0x1401:
            f[i] = v[i] * (1 / 255.0f);
            break;
        case 0x1402:
            f[i] = colour ? (2 * ((const i16 *)v)[i] + 1) * (1 / 65535.0f) : ((const i16 *)v)[i];
            break;
        case 0x1403:
            f[i] = ((const u16 *)v)[i] * (1 / 65535.0f);
            break;
        case 0x1404:
            f[i] = colour ? ((const i32 *)v)[i] * (1 / 2147483648.0f) : ((const i32 *)v)[i];
            break;
        case 0x1405:
            f[i] = ((const u32 *)v)[i] * (1 / 4294967296.0f);
            break;
        case 0x1406:
            f[i] = ((const float *)v)[i];
            break;
        case 0x140a:
            f[i] = ((const double *)v)[i];
            break;
        }
    }
}

HIDE void glArrayElement(i32 n)
{
    const Array *a;
    float f[4];
    u32 i;

    if (!C) {
        return;
    }
    a = C->c.a;
    if (a[A_COLOR].on) {
        element(&a[A_COLOR], n, f, 1);
        glColor4f(f[0], f[1], f[2], f[3]);
    }
    if (a[A_NORMAL].on) {
        element(&a[A_NORMAL], n, f, 1);
        glNormal3f(f[0], f[1], f[2]);
    }
    for (i = 0; i < 8; i++) {
        if (a[A_TEX + i].on) {
            element(&a[A_TEX + i], n, f, 0);
            glMultiTexCoord4fv(0x84c0 + i, f);
        }
    }
    if (a[A_VERTEX].on) {
        element(&a[A_VERTEX], n, f, 0);
        glVertex4f(f[0], f[1], f[2], f[3]);
    }
}

HIDE void glPushClientAttrib(u32 what)
{
    if (C && C->depth < 8) {
        C->pushed[C->depth++] = C->c;
    }
}

HIDE void glPopClientAttrib(void)
{
    u32 i;

    if (C && C->depth) {
        for (i = 0; i < A_N; i++) {
            enable_array(i, C->pushed[C->depth - 1].a[i].on);
        }
        C->c = C->pushed[--C->depth];
        for (i = 0; i < A_N; i++) {
            C->c.a[i].sent = 0;
        }
    }
}

/* ---- pictures ----------------------------------------------------------- */

HIDE void glPixelStorei(u32 name, i32 v)
{
    Store *s;

    if (!C) {
        return;
    }
    s = name >= 0xd00 ? &C->c.out : &C->c.in;
    switch (name >= 0xd00 ? name - 0xd00 : name - 0xcf0) {
    case 2:
        s->row = v;
        break;
    case 3:
        s->skip_rows = v;
        break;
    case 4:
        s->skip = v;
        break;
    case 5:
        s->align = v;
        break;
    }
}

HIDE void glPixelStoref(u32 name, float v)
{
    glPixelStorei(name, v);
}

/* A pixel's bits */
static u32 pixel_bits(u32 format, u32 type)
{
    u32 n = 1;

    if (type == 0x1a00) {
        return 1;
    }
    switch (type) {
    case 0x8032: case 0x8362:
        return 8;
    case 0x8033: case 0x8034: case 0x8363: case 0x8364: case 0x8365: case 0x8366: case 0x85ba: case 0x85bb:
        return 16;
    case 0x8035: case 0x8036: case 0x8367: case 0x8368:
        return 32;
    }
    switch (format) {
    case 0x1907: case 0x80e0:
        n = 3;
        break;
    case 0x1908: case 0x80e1: case 0x8000:
        n = 4;
        break;
    case 0x190a:
        n = 2;
        break;
    }
    return n * type_size(type) * 8;
}

typedef struct {
    const u8 *p;
    u32 row, stride;                    /* the bytes that it needs, and to the next */
} Rows;

static Rows rows_of(const Store *s, i32 w, u32 bits, const void *v)
{
    u32 n = (s->row > 0 ? s->row : w), a = s->align ? s->align : 4;
    Rows r;

    r.row = (w * bits + 7) / 8;
    r.stride = ((n * bits + 7) / 8 + a - 1) & ~(a - 1);
    r.p = (const u8 *)v + s->skip_rows * r.stride + s->skip * bits / 8;
    return r;
}

/* Each row goes as a whole number of words */
static void send_picture(i32 w, i32 h, u32 bits, const void *v)
{
    Rows r = rows_of(&C->c.in, w, bits, v);
    u32 out = (r.row + 3) & ~3, y, n, i, *p;

    if (r.stride == out) {
        send(r.p, out * h);
        return;
    }
    for (y = 0; y < h; y += n) {
        n = CHUNK / out ? CHUNK / out : 1;
        n = h - y < n ? h - y : n;
        p = gput(X_DATA, 3 + n * out / 4);
        p[0] = y * out;
        p[1] = h * out;
        p[2] = n * out;
        p += 3;
        for (i = 0; i < n; i++, r.p += r.stride, p += out / 4) {
            copy(p, r.p, out / 4);
        }
    }
}

/* The arguments that a Mac puts on the stack, from the ninth. Ours are called
 * straight from the program */
#define NINTH(i) ((*(u32 **)__builtin_frame_address(0))[14 + (i)])

static void image(u32 dims, u32 target, i32 level, i32 inside, i32 w, i32 h, i32 d, i32 border, u32 format, u32 type,
                  const void *v)
{
    u32 *p;

    if (!C || w < 0 || h < 0 || d < 0 || w > 4096 || h > 4096) {
        return;
    }
    if (v && w && h && d) {
        send_picture(w, h * d, pixel_bits(format, type), v);
    }
    p = gput(X_TEX_IMAGE, 11);
    p[0] = dims;
    p[1] = target;
    p[2] = level;
    p[3] = inside;
    p[4] = w;
    p[5] = h;
    p[6] = d;
    p[7] = border;
    p[8] = format;
    p[9] = type;
    p[10] = v && w && h && d;
}

static void sub_image(u32 dims, u32 target, i32 level, i32 x, i32 y, i32 z, i32 w, i32 h, i32 d, u32 format, u32 type,
                      const void *v)
{
    u32 *p;

    if (!C || w <= 0 || h <= 0 || d <= 0 || !v) {
        return;
    }
    send_picture(w, h * d, pixel_bits(format, type), v);
    p = gput(X_TEX_SUB, 11);
    p[0] = dims;
    p[1] = target;
    p[2] = level;
    p[3] = x;
    p[4] = y;
    p[5] = z;
    p[6] = w;
    p[7] = h;
    p[8] = d;
    p[9] = format;
    p[10] = type;
}

HIDE void glTexImage1D(u32 target, i32 level, i32 inside, i32 w, i32 border, u32 format, u32 type, const void *v)
{
    image(1, target, level, inside, w, 1, 1, border, format, type, v);
}

HIDE void glTexImage2D(u32 target, i32 level, i32 inside, i32 w, i32 h, i32 border, u32 format, u32 type)
{
    image(2, target, level, inside, w, h, 1, border, format, type, (const void *)NINTH(0));
}

HIDE void glTexImage3D(u32 target, i32 level, i32 inside, i32 w, i32 h, i32 d, i32 border, u32 format)
{
    image(3, target, level, inside, w, h, d, border, format, NINTH(0), (const void *)NINTH(1));
}

HIDE void glTexSubImage1D(u32 target, i32 level, i32 x, i32 w, u32 format, u32 type, const void *v)
{
    sub_image(1, target, level, x, 0, 0, w, 1, 1, format, type, v);
}

HIDE void glTexSubImage2D(u32 target, i32 level, i32 x, i32 y, i32 w, i32 h, u32 format, u32 type)
{
    sub_image(2, target, level, x, y, 0, w, h, 1, format, type, (const void *)NINTH(0));
}

HIDE void glTexSubImage3D(u32 target, i32 level, i32 x, i32 y, i32 z, i32 w, i32 h, i32 d)
{
    sub_image(3, target, level, x, y, z, w, h, d, NINTH(0), NINTH(1), (const void *)NINTH(2));
}

HIDE void glCompressedTexImage2D(u32 target, i32 level, u32 inside, i32 w, i32 h, i32 border, i32 bytes, const void *v)
{
    u32 *p;

    if (C && v && bytes > 0) {
        send(v, bytes);
        p = gput(X_TEX_PACKED, 7);
        p[0] = target;
        p[1] = level;
        p[2] = inside;
        p[3] = w;
        p[4] = h;
        p[5] = border;
        p[6] = bytes;
    }
}

HIDE void glCompressedTexSubImage2D(u32 target, i32 level, i32 x, i32 y, i32 w, i32 h, u32 format, i32 bytes)
{
    const void *v = (const void *)NINTH(0);
    u32 *p;

    if (C && v && bytes > 0) {
        send(v, bytes);
        p = gput(X_TEX_PACKED_SUB, 8);
        p[0] = target;
        p[1] = level;
        p[2] = x;
        p[3] = y;
        p[4] = w;
        p[5] = h;
        p[6] = format;
        p[7] = bytes;
    }
}

HIDE void glDrawPixels(i32 w, i32 h, u32 format, u32 type, const void *v)
{
    u32 *p;

    if (C && v && w > 0 && h > 0) {
        send_picture(w, h, pixel_bits(format, type), v);
        p = gput(X_DRAW_PIXELS, 4);
        p[0] = w;
        p[1] = h;
        p[2] = format;
        p[3] = type;
    }
}

HIDE void glBitmap(i32 w, i32 h, u32 u1, u32 u2, u32 u3, u32 u4, const void *v, float x, float y, float dx, float dy)
{
    u32 *p;

    if (C) {
        if (v && w > 0 && h > 0) {
            send_picture(w, h, 1, v);
        }
        p = gput(X_BITMAP, 7);
        p[0] = w;
        p[1] = h;
        ((float *)p)[2] = x;
        ((float *)p)[3] = y;
        ((float *)p)[4] = dx;
        ((float *)p)[5] = dy;
        p[6] = v && w > 0 && h > 0;
    }
}

HIDE void glPolygonStipple(const void *v)
{
    copy(gput(X_STIPPLE, 32), v, 32);
}

HIDE void glPixelMapfv(u32 map, i32 n, const float *v)
{
    u32 *p;

    if (C && n > 0 && n <= 256) {
        p = gput(X_PIXEL_MAP, 2 + n);
        p[0] = map;
        p[1] = n;
        copy(p + 2, v, n);
    }
}

static void rows_back(const u32 *from, const Rows *r, u8 *to, u32 n)
{
    u32 w = (r->row + 3) / 4, i, k;

    for (i = 0; i < n; i++, to += r->stride, from += w) {
        if (r->row & 3) {
            for (k = 0; k < r->row; k++) {
                to[k] = ((const u8 *)from)[k];
            }
        } else {
            copy((u32 *)to, from, w);
        }
    }
}

HIDE void glReadPixels(i32 x, i32 y, i32 w, i32 h, u32 format, u32 type, void *v)
{
    Rows r;
    i32 at, n;
    u32 *p;

    if (!C || w <= 0 || h <= 0 || w > 4096) {
        return;
    }
    r = rows_of(&C->c.out, w, pixel_bits(format, type), v);
    for (at = 0; at < h; at += n) {
        n = W_REPLY_SIZE / ((r.row + 3) & ~3);
        n = h - at < n ? h - at : n;
        p = gput(X_READ_PIXELS, 6);
        p[0] = x;
        p[1] = y + at;
        p[2] = w;
        p[3] = n;
        p[4] = format;
        p[5] = type;
        rows_back(answer(), &r, (u8 *)r.p + at * r.stride, n);
    }
}

HIDE void glGetTexLevelParameteriv(u32 target, i32 level, u32 name, i32 *v);

HIDE void glGetTexImage(u32 target, i32 level, u32 format, u32 type, void *v)
{
    i32 w = 0, h = 0, at, n;
    Rows r;
    u32 *p;

    if (!C) {
        return;
    }
    glGetTexLevelParameteriv(target, level, 0x1000, &w);
    glGetTexLevelParameteriv(target, level, 0x1001, &h);
    if (w <= 0 || h <= 0) {
        return;
    }
    r = rows_of(&C->c.out, w, pixel_bits(format, type), v);
    for (at = 0; at < h; at += n) {
        n = W_REPLY_SIZE / ((r.row + 3) & ~3);
        n = h - at < n ? h - at : n;
        p = gput(X_GET_IMAGE, 6);
        p[0] = target;
        p[1] = level;
        p[2] = format;
        p[3] = type;
        p[4] = at;
        p[5] = n;
        rows_back(answer(), &r, (u8 *)r.p + at * r.stride, n);
    }
}

/* ---- names -------------------------------------------------------------- */

HIDE void glGenTextures(i32 n, u32 *v)
{
    while (n-- > 0) {
        while (next_texture < 65535 && textures[next_texture >> 3] >> (next_texture & 7) & 1) {
            next_texture++;
        }
        textures[next_texture >> 3] |= 1 << (next_texture & 7);
        *v++ = next_texture;
    }
}

HIDE void glBindTexture(u32 target, u32 name)
{
    u32 *p = gput(X_BIND, 2);

    p[0] = target;
    p[1] = name;
    if (name < 65536) {
        textures[name >> 3] |= 1 << (name & 7);
    }
}

HIDE void glDeleteTextures(i32 n, const u32 *v)
{
    u32 *p;

    for (; C && n > 0; n--, v++) {
        p = gput(X_DELETE_TEXTURES, 2);
        p[0] = 1;
        p[1] = *v;
        if (*v && *v < 65536) {
            textures[*v >> 3] &= ~(1 << (*v & 7));
            next_texture = *v < next_texture ? *v : next_texture;
        }
    }
}

HIDE u8 glAreTexturesResident(i32 n, const u32 *v, u8 *is)
{
    return 1;
}

HIDE u32 glGenLists(i32 n)
{
    u32 l = next_list;

    if (!C || n <= 0) {
        return 0;
    }
    next_list += n;
    return l;
}

HIDE void glNewList(u32 list, u32 mode)
{
    u32 *p = gput(X_NEW_LIST, 2);

    p[0] = list;
    p[1] = mode;
    next_list = list >= next_list ? list + 1 : next_list;
}

HIDE void glDeleteLists(u32 first, i32 n)
{
    u32 *p = gput(X_DELETE_LISTS, 2);

    p[0] = first;
    p[1] = n;
}

HIDE void glCallLists(i32 n, u32 type, const u8 *v)
{
    u32 *p, k, i;

    for (; C && n > 0; n -= k) {
        k = n < 1024 ? n : 1024;
        p = gput(X_CALL_LISTS, 1 + k);
        *p++ = k;
        for (i = 0; i < k; i++) {
            switch (type) {
            case 0x1400:
                *p++ = *(const signed char *)v;
                v++;
                break;
            case 0x1401:
                *p++ = *v++;
                break;
            case 0x1402:
                *p++ = *(const i16 *)v;
                v += 2;
                break;
            case 0x1403: case 0x1407:
                *p++ = *(const u16 *)v;
                v += 2;
                break;
            case 0x1406:
                *p++ = (i32)*(const float *)v;
                v += 4;
                break;
            case 0x1408:
                *p++ = v[0] << 16 | v[1] << 8 | v[2];
                v += 3;
                break;
            default:
                *p++ = *(const u32 *)v;
                v += 4;
                break;
            }
        }
    }
}

/* ---- questions ---------------------------------------------------------- */

static u32 how_many(u32 name)
{
    switch (name) {
    case 0x0ba6: case 0x0ba7: case 0x0ba8:
        return 16;
    case 0x0b00: case 0x0b03: case 0x0b04: case 0x0b06: case 0x0b07: case 0x0b53: case 0x0b66: case 0x0b80:
    case 0x0ba2: case 0x0c10: case 0x0c22: case 0x0c23: case 0x0dd2: case 0x8005:
        return 4;
    case 0x0b02:
        return 3;
    case 0x0b12: case 0x0b22: case 0x0b40: case 0x0b70: case 0x0d3a: case 0x0dd0: case 0x0dd3: case 0x846d:
    case 0x846e:
        return 2;
    }
    return 1;
}

/* What's only known here */
static int known(u32 name, i32 *v)
{
    const Store *s = name >= 0xd00 ? &C->c.out : &C->c.in;
    const Array *a = C->c.a;

    switch (name) {
    case 0xcf0: case 0xcf1: case 0xd00: case 0xd01:
        *v = 0;
        return 1;
    case 0xcf2: case 0xd02:
        *v = s->row;
        return 1;
    case 0xcf3: case 0xd03:
        *v = s->skip_rows;
        return 1;
    case 0xcf4: case 0xd04:
        *v = s->skip;
        return 1;
    case 0xcf5: case 0xd05:
        *v = s->align;
        return 1;
    case 0x84e1:
        *v = 0x84c0 + C->c.unit;
        return 1;
    case 0x8074: case 0x8075: case 0x8076: case 0x8078:
        *v = a[which_array(name)].on;
        return 1;
    case 0x807a: case 0x807b: case 0x807c:
        a += A_VERTEX;
        name -= 0x807a;
        break;
    case 0x807e: case 0x807f:
        a += A_NORMAL;
        name -= 0x807d;
        break;
    case 0x8081: case 0x8082: case 0x8083:
        a += A_COLOR;
        name -= 0x8081;
        break;
    case 0x8088: case 0x8089: case 0x808a:
        a += A_TEX + C->c.unit;
        name -= 0x8088;
        break;
    default:
        return 0;
    }
    *v = name == 0 ? a->size : name == 1 ? a->type : a->stride;
    return 1;
}

static const u32 *get(u32 name, u32 as_float)
{
    u32 *p = gput(X_GET, 2);

    p[0] = name;
    p[1] = as_float;
    return answer();
}

HIDE void glGetIntegerv(u32 name, i32 *v)
{
    if (C && !known(name, v)) {
        copy((u32 *)v, get(name, 0), how_many(name));
    }
}

HIDE void glGetFloatv(u32 name, float *v)
{
    i32 k;

    if (C && known(name, &k)) {
        *v = k;
    } else if (C) {
        copy((u32 *)v, get(name, 1), how_many(name));
    }
}

HIDE void glGetDoublev(u32 name, double *v)
{
    const float *f;
    i32 k;
    u32 i;

    if (C && known(name, &k)) {
        *v = k;
    } else if (C) {
        f = (const float *)get(name, 1);
        for (i = 0; i < how_many(name); i++) {
            v[i] = f[i];
        }
    }
}

HIDE void glGetBooleanv(u32 name, u8 *v)
{
    const float *f;
    i32 k;
    u32 i;

    if (C && known(name, &k)) {
        *v = k != 0;
    } else if (C) {
        f = (const float *)get(name, 1);
        for (i = 0; i < how_many(name); i++) {
            v[i] = f[i] != 0;
        }
    }
}

HIDE u8 glIsEnabled(u32 name)
{
    i32 k = 0;

    if (C && !known(name, &k)) {
        k = *(const float *)get(name, 1) != 0;
    }
    return k != 0;
}

static u32 more(u32 fn, u32 a, u32 b, u32 c, u32 as_float, u32 *v, u32 n)
{
    const u32 *r;
    u32 *p;

    if (!C) {
        return 0;
    }
    p = gput(X_GET_MORE, 5);
    p[0] = fn;
    p[1] = a;
    p[2] = b;
    p[3] = c;
    p[4] = as_float;
    r = answer();
    if (v) {
        copy(v, r, n);
    }
    return r[0];
}

enum { M_LIGHT, M_MATERIAL, M_TEX_ENV, M_TEX, M_TEX_LEVEL, M_IS_LIST, M_IS_TEXTURE, M_RENDER_MODE };

static u32 light_n(u32 name)
{
    return name < 0x1204 ? 4 : name == 0x1204 ? 3 : 1;
}

static u32 material_n(u32 name)
{
    return name == 0x1601 ? 1 : name == 0x1603 ? 3 : 4;
}

HIDE void glGetLightfv(u32 a, u32 name, float *v) { more(M_LIGHT, a, name, 0, 1, (u32 *)v, light_n(name)); }
HIDE void glGetLightiv(u32 a, u32 name, i32 *v) { more(M_LIGHT, a, name, 0, 0, (u32 *)v, light_n(name)); }
HIDE void glGetMaterialfv(u32 a, u32 name, float *v) { more(M_MATERIAL, a, name, 0, 1, (u32 *)v, material_n(name)); }
HIDE void glGetMaterialiv(u32 a, u32 name, i32 *v) { more(M_MATERIAL, a, name, 0, 0, (u32 *)v, material_n(name)); }
HIDE void glGetTexEnvfv(u32 a, u32 name, float *v) { more(M_TEX_ENV, a, name, 0, 1, (u32 *)v, name == 0x2201 ? 4 : 1); }
HIDE void glGetTexEnviv(u32 a, u32 name, i32 *v) { more(M_TEX_ENV, a, name, 0, 0, (u32 *)v, name == 0x2201 ? 4 : 1); }
HIDE void glGetTexParameterfv(u32 a, u32 name, float *v) { more(M_TEX, a, name, 0, 1, (u32 *)v, name == 0x1004 ? 4 : 1); }
HIDE void glGetTexParameteriv(u32 a, u32 name, i32 *v) { more(M_TEX, a, name, 0, 0, (u32 *)v, name == 0x1004 ? 4 : 1); }
HIDE void glGetTexLevelParameterfv(u32 a, i32 l, u32 name, float *v) { more(M_TEX_LEVEL, a, l, name, 1, (u32 *)v, 1); }
HIDE void glGetTexLevelParameteriv(u32 a, i32 l, u32 name, i32 *v) { more(M_TEX_LEVEL, a, l, name, 0, (u32 *)v, 1); }
HIDE u8 glIsList(u32 list) { return more(M_IS_LIST, list, 0, 0, 0, NULL, 0); }
HIDE u8 glIsTexture(u32 name) { return more(M_IS_TEXTURE, name, 0, 0, 0, NULL, 0); }
HIDE i32 glRenderMode(u32 mode) { return more(M_RENDER_MODE, mode, 0, 0, 0, NULL, 0); }

HIDE const char *glGetString(u32 name)
{
    static char text[4][2048];
    char *t = text[name & 3];
    const char *r;
    u32 i;

    if (!C || name < 0x1f00 || name > 0x1f03) {
        return NULL;
    }
    if (!*t) {
        gput(X_STRING, 1)[0] = name;
        r = (const char *)answer();
        for (i = 0; i < sizeof text[0] - 1 && r[i]; i++) {
            t[i] = r[i];
        }
    }
    return t;
}

/* Doesn't wait: it can be a buffer late */
HIDE u32 glGetError(void)
{
    volatile u32 *e = (volatile u32 *)(mem + W_GL_ERROR);
    u32 v;

    if (!C) {
        return 0;
    }
    v = *e;
    if (v) {
        *e = 0;
    }
    return v;
}

HIDE void glEdgeFlagv(const u8 *v)
{
    glEdgeFlag(*v);
}

HIDE void glDrawBuffer(u32 b)
{
    gput(X_DRAW_BUFFER, 1)[0] = b;
}

HIDE void glReadBuffer(u32 b)
{
    gput(X_READ_BUFFER, 1)[0] = b;
}

/* ---- the table in a context ---------------------------------------------- */

HIDE void glFlush(void);
HIDE void glFinish(void);
#define DISPATCHED(f) (const void *)f,
HIDE const void *const dispatch_to[] = { DISPATCH };
#define DISPATCH_N (sizeof dispatch_to / sizeof *dispatch_to)
HIDE extern const u32 dispatch_code[2 * 336];       /* glue.S: two instructions for each */
static Vector dispatch[DISPATCH_N];
VECTOR(not_done);

/* ---- AGL ---------------------------------------------------------------- */

enum { E_NONE, E_ATTRIBUTE = 10000, E_PROPERTY, E_FORMAT, E_RENDERER, E_CONTEXT, E_DRAWABLE, E_DEVICE, E_STATE,
       E_VALUE, E_MATCH, E_ENUM, E_OFFSCREEN, E_FULLSCREEN, E_WINDOW, E_POINTER, E_MODULE, E_ALLOC };
#define RENDERER 0x00525333

static u8 no(u32 error)
{
    agl_error = error;
    return 0;
}

HIDE Format *aglChoosePixelFormat(const void *devices, i32 n, const i32 *a)
{
    Format f = { 0 }, *out;
    int fail = !shared;

    while (a && *a && !fail) {
        switch (*a++) {
        case 2: case 3: case 7: case 8: case 9: case 10: case 14: case 15: case 16: case 17: case 50: case 55:
        case 56: case 82:
            a++;
            break;
        case 5:
            f.twice = 1;
            break;
        case 11:
            f.alpha = *a++;
            break;
        case 12:
            f.depth = *a++;
            break;
        case 13:
            f.stencil = *a++;
            break;
        case 53:                        /* into memory */
            fail = 1;
            break;
        case 54:
            f.full = 1;
            break;
        case 70:
            fail = *a++ != RENDERER;
            break;
        }
    }
    out = fail ? NULL : NewPtrClear(sizeof *out);
    if (!out) {
        no(E_MATCH);
        return NULL;
    }
    *out = f;
    return out;
}

HIDE void aglDestroyPixelFormat(Format *f)
{
    if (f) {
        DisposePtr(f);
    }
}

HIDE void *aglNextPixelFormat(Format *f)
{
    return NULL;
}

HIDE void *aglDevicesOfPixelFormat(Format *f, i32 *n)
{
    static GDevice **main_one;

    main_one = GetMainDevice();
    *n = 1;
    return &main_one;
}

HIDE u8 aglDescribePixelFormat(Format *f, i32 what, i32 *v)
{
    if (!f) {
        return no(E_FORMAT);
    }
    switch (what) {
    case 2:
        *v = 32;
        break;
    case 4: case 54: case 73: case 75: case 80: case 83: case 1: case 72: case 71:
        *v = 1;
        break;
    case 5:
        *v = f->twice;
        break;
    case 8: case 9: case 10: case 11:
        *v = 8;
        break;
    case 12:
        *v = 24;
        break;
    case 13:
        *v = 8;
        break;
    case 50:
        *v = 32;
        break;
    case 70:
        *v = RENDERER;
        break;
    default:
        *v = 0;
        break;
    }
    return 1;
}

HIDE void *aglQueryRendererInfo(const void *devices, i32 n)
{
    return shared ? &agl_error : NULL;
}

HIDE void aglDestroyRendererInfo(void *r)
{
}

HIDE void *aglNextRendererInfo(void *r)
{
    return NULL;
}

HIDE u8 aglDescribeRenderer(void *r, i32 what, i32 *v)
{
    if (!r) {
        return no(E_RENDERER);
    }
    switch (what) {
    case 54: case 73: case 75: case 80: case 83:
        *v = 1;
        break;
    case 70:
        *v = RENDERER;
        break;
    case 100:                           /* one buffer or two */
        *v = 1 | 4 | 8;
        break;
    case 103:                           /* RGB555, RGB888, ARGB8888 */
        *v = 0x200 | 0x4000 | 0x8000;
        break;
    case 105:                           /* 0, 16, 24 */
        *v = 1 | 0x400 | 0x800;
        break;
    case 106:
        *v = 1 | 0x80;
        break;
    case 120: case 121:
        *v = 64 << 20;
        break;
    default:
        *v = 0;
        break;
    }
    return 1;
}

HIDE Context *aglCreateContext(Format *f, Context *share)
{
    Context *c, *was = C;
    u32 n, i, *p;

    if (!f || !shared) {
        no(E_FORMAT);
        return NULL;
    }
    for (n = 1; n < GL_CONTEXTS && shared->gl_used >> n & 1; n++) {
    }
    c = n < GL_CONTEXTS ? NewPtrClear(sizeof *c) : NULL;
    if (!c) {
        no(E_ALLOC);
        return NULL;
    }
    shared->gl_used |= 1 << n;
    mine[n] = c;
    c->number = n;
    for (i = 0; i < DISPATCHES; i++) {
        c->disp[i] = i < DISPATCH_N ? &dispatch[i] : &v_not_done;
    }
    c->f = *f;
    c->c.in.align = c->c.out.align = 4;
    /* This makes it before anything uses it */
    C = c;
    shared->gl = c;
    p = gput(X_CONTEXT, 2);
    p[0] = n;
    p[1] = share ? share->number : 0;
    shared->gl = NULL;
    C = was;
    return c;
}

HIDE u8 aglDestroyContext(Context *c)
{
    Context *was = C == c ? NULL : C;

    if (!c) {
        return no(E_CONTEXT);
    }
    C = c;
    gput(X_GONE, 1)[0] = c->number;
    run();
    (void)reg[W_WAIT / 4];
    shared->gl_used &= ~(1 << c->number);
    mine[c->number] = NULL;
    shared->gl = NULL;
    C = was;
    DisposePtr(c);
    return 1;
}

HIDE u8 aglCopyContext(Context *from, Context *to, u32 what)
{
    return no(E_CONTEXT);
}

/* Where it's drawn now: the rectangle on the screen, and what can be seen of
 * it. 0: nowhere */
static int place(Context *c, PixMap **pm, Rect *r, Rect *clip)
{
    PixMap *screen = *(*GetMainDevice())->pixmap;

    if (c->full) {
        i32 w = screen->bounds.right - screen->bounds.left, h = screen->bounds.bottom - screen->bounds.top;

        r->left = screen->bounds.left + (w > c->w ? (w - c->w) / 2 : 0);
        r->top = screen->bounds.top + (h > c->h ? (h - c->h) / 2 : 0);
        r->right = r->left + c->w;
        r->bottom = r->top + c->h;
        *clip = *r;
        *pm = screen;
    } else if (c->port && (c->port->version & 0xc000) == 0xc000) {
        const Rect *seen = c->port->seen ? (const Rect *)(*c->port->seen + 1) : &c->port->rect;
        i32 x, y;

        *pm = *c->port->pixmap;
        x = -(*pm)->bounds.left;        /* (0, 0) in the window */
        y = -(*pm)->bounds.top;
        *r = c->port->rect;
        clip->left = (seen->left > r->left ? seen->left : r->left) + x;
        clip->right = (seen->right < r->right ? seen->right : r->right) + x;
        clip->top = (seen->top > r->top ? seen->top : r->top) + y;
        clip->bottom = (seen->bottom < r->bottom ? seen->bottom : r->bottom) + y;
        r->left += x;
        r->right += x;
        r->top += y;
        r->bottom += y;
        *pm = screen;
    } else {
        return 0;
    }
    if (clip->left < screen->bounds.left) {
        clip->left = screen->bounds.left;
    }
    if (clip->top < screen->bounds.top) {
        clip->top = screen->bounds.top;
    }
    if (clip->right > screen->bounds.right) {
        clip->right = screen->bounds.right;
    }
    if (clip->bottom > screen->bounds.bottom) {
        clip->bottom = screen->bounds.bottom;
    }
    return 1;
}

static void size_up(Context *c)
{
    Context *was = C;
    Rect r, clip;
    PixMap *pm;
    i32 w, h;
    u32 *p;

    if (!place(c, &pm, &r, &clip)) {
        return;
    }
    w = r.right - r.left;
    h = r.bottom - r.top;
    if (w > 0 && h > 0 && (!c->sized || (!c->full && (w != c->w || h != c->h)))) {
        C = c;
        p = gput(X_SIZE, 4);
        p[0] = c->number;
        p[1] = c->w = w;
        p[2] = c->h = h;
        p[3] = !c->sized;
        c->sized = 1;
        C = was;
    }
}

HIDE u8 aglSetDrawable(Context *c, Port *port)
{
    if (!c) {
        return no(E_CONTEXT);
    }
    c->port = port;
    c->full = 0;
    size_up(c);
    return 1;
}

HIDE Port *aglGetDrawable(Context *c)
{
    return c ? c->port : NULL;
}

HIDE u8 aglSetFullScreen(Context *c, i32 w, i32 h, i32 frequency, i32 device)
{
    PixMap *screen = *(*GetMainDevice())->pixmap;

    if (!c) {
        return no(E_CONTEXT);
    }
    if (w > screen->bounds.right - screen->bounds.left || h > screen->bounds.bottom - screen->bounds.top) {
        return no(E_FULLSCREEN);
    }
    c->full = 1;
    c->w = w;
    c->h = h;
    c->sized = 0;
    size_up(c);
    return 1;
}

HIDE u8 aglSetOffScreen(Context *c, i32 w, i32 h, i32 row, void *base)
{
    return no(E_OFFSCREEN);
}

HIDE u8 aglUpdateContext(Context *c)
{
    if (!c) {
        return no(E_CONTEXT);
    }
    size_up(c);
    return 1;
}

HIDE u8 aglSetCurrentContext(Context *c)
{
    C = c;
    if (c) {
        size_up(c);
    }
    return 1;
}

HIDE Context *aglGetCurrentContext(void)
{
    return C;
}

HIDE void aglSwapBuffers(Context *c)
{
    Context *was = C;
    Rect r, clip;
    PixMap *pm;

    if (!c) {
        return;
    }
    size_up(c);
    if (place(c, &pm, &r, &clip) && clip.right > clip.left && clip.bottom > clip.top) {
        C = c;
        gput(X_NONE, 0);                /* (it's this one's turn) */
        show(W_GLSHOW, c->number, pm, &r, &clip, &c->shown);
        C = was;
    }
}

/* With one buffer, this is when it's seen */
HIDE void glFlush(void)
{
    if (C && !C->f.twice) {
        aglSwapBuffers(C);
    } else if (C) {
        run();
    }
}

HIDE void glFinish(void)
{
    if (C) {
        glFlush();
        (void)reg[W_WAIT / 4];
    }
}

HIDE u8 aglSetVirtualScreen(Context *c, i32 n)
{
    return n == 0;
}

HIDE i32 aglGetVirtualScreen(Context *c)
{
    return 0;
}

HIDE void aglGetVersion(i32 *major, i32 *minor)
{
    *major = 1;
    *minor = 2;
}

HIDE u8 aglConfigure(u32 what, u32 v)
{
    return 1;
}

HIDE u8 aglEnable(Context *c, u32 what)
{
    return c != NULL;
}

HIDE u8 aglDisable(Context *c, u32 what)
{
    return c != NULL;
}

HIDE u8 aglIsEnabled(Context *c, u32 what)
{
    return 0;
}

HIDE u8 aglSetInteger(Context *c, u32 what, const i32 *v)
{
    if (c && what == 222) {
        c->interval = *v;
    }
    return c != NULL;
}

HIDE u8 aglGetInteger(Context *c, u32 what, i32 *v)
{
    if (!c) {
        return no(E_CONTEXT);
    }
    *v = what == 222 ? c->interval : 0;
    return 1;
}

HIDE u8 aglUseFont(Context *c, i32 font, i32 face, i32 size, i32 first, i32 n, i32 base)
{
    return no(E_VALUE);                 /* not done */
}

HIDE u32 aglGetError(void)
{
    u32 e = agl_error;

    agl_error = 0;
    return e;
}

HIDE const char *aglErrorString(u32 e)
{
    static const char *const text[] = {
        "invalid pixel format attribute", "invalid renderer property", "invalid pixel format",
        "invalid renderer info", "invalid context", "invalid drawable", "invalid graphics device",
        "invalid context state", "invalid numerical value", "invalid share context", "invalid enumerant",
        "invalid offscreen drawable", "invalid fullscreen drawable", "invalid window", "invalid pointer",
        "invalid code module", "memory allocation failure"
    };

    return e - 10000 < sizeof text / sizeof *text ? text[e - 10000] : "no error";
}

HIDE void aglResetLibrary(void)
{
}

/* ---- the library -------------------------------------------------------- */

static i16 init(void *block)
{
    u32 i;

    for (i = 0; i < DISPATCH_N; i++) {
        dispatch[i].code = (void *)(dispatch_code + 2 * i);
    }
    attach();
    return 0;
}
HIDE const Vector init_vector = { (void *)init, 0 };

/* Programs end without saying so: what's theirs is given back */
static void finish(void)
{
    u32 i;

    for (i = 1; i < GL_CONTEXTS; i++) {
        if (mine[i]) {
            aglDestroyContext(mine[i]);
        }
    }
}
HIDE const Vector term_vector = { (void *)finish, 0 };

#define EXPORT(name, f) static const Vector e_##name __attribute__((used)) = { (void *)f, 0 };
EXPORTS
#define AGL(X) X(ChoosePixelFormat) X(DestroyPixelFormat) X(NextPixelFormat) X(DescribePixelFormat) \
    X(DevicesOfPixelFormat) X(QueryRendererInfo) X(DestroyRendererInfo) X(NextRendererInfo) X(DescribeRenderer) \
    X(CreateContext) X(DestroyContext) X(CopyContext) X(UpdateContext) X(SetCurrentContext) X(GetCurrentContext) \
    X(SetDrawable) X(SetOffScreen) X(SetFullScreen) X(GetDrawable) X(SetVirtualScreen) X(GetVirtualScreen) \
    X(GetVersion) X(Configure) X(SwapBuffers) X(Enable) X(Disable) X(IsEnabled) X(SetInteger) X(GetInteger) \
    X(UseFont) X(GetError) X(ErrorString) X(ResetLibrary)
#define X(name) EXPORT(agl##name, agl##name)
AGL(X)
