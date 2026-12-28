/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * RISC3D GFX: a QuickDraw 3D RAVE drawing engine for Mac OS 9 in QEMU.
 *
 * RAVE loads this into each program that uses it. What the program draws goes
 * as it is into memory shared with QEMU's card, which has it drawn by the
 * computer that QEMU runs on: the Mac's processor only copies.
 */
#include "mac.h"
#include "wire.h"

#define CONTEXTS 16
#define TEXTURES 3000
#define TAGS    160

/* What programs that have us share: the commands not sent yet, and which
 * numbers are taken. In system memory, found
 * by a word in the shared memory's last page. */
typedef struct {
    u32 magic;
    u32 used;                           /* bytes, of the buffer at QUEUE */
    u8 *queue;
    void *current;                      /* the context that's in use */
    u8 context[CONTEXTS];
    u8 texture[TEXTURES + 1];
} Shared;

typedef struct {
    u32 number;
    i32 width, height;
} Texture;

typedef union { u32 u; float f; } Word;

typedef struct {
    u32 number, flags;
    GDevice **gd;
    QRect rect;
    Word tag[TAGS];
    const void *ptr[TAGS];              /* 13: the texture */
    const QGouraud *corners;
    const QTexVertex *texcorners;
    const Vector *notice[5];
    void *notice_ref[5];
    u32 shown;                          /* when it last was */
} Private;

static volatile u32 *reg;
static u8 *mem;
static u32 mem_size, room;
static Shared *shared;

/* ---- the queue ---------------------------------------------------------- */

static void run(void)
{
    if (shared->used) {
        reg[W_RUN / 4] = shared->used;
        shared->used = 0;
        shared->queue = mem + reg[W_BUFFER / 4];
    }
}

/* Room for a command of N words after the first */
static u32 *put(u32 op, u32 n)
{
    Shared *s = shared;
    u32 at = s->used, *p;

    if (at + 4 * n + 4 > room) {
        run();
        at = 0;
    }
    p = (u32 *)(s->queue + at);
    s->used = at + 4 * n + 4;
    *p = op << 24 | (n + 1);
    return p + 1;
}

static void use(Private *c)
{
    if (shared->current != c) {
        shared->current = c;
        put(W_USE, 1)[0] = c->number;
    }
}

/* Eight bytes at a time, as doubles: they're only moved */
static void copy(u32 *d, const void *from, u32 words)
{
    const double *s = from;
    double *t = (double *)d;

    for (; words >= 8; words -= 8, s += 4, t += 4) {
        double a = s[0], b = s[1], e = s[2], f = s[3];

        t[0] = a;
        t[1] = b;
        t[2] = e;
        t[3] = f;
    }
    d = (u32 *)t;
    while (words--) {
        *d++ = *(const u32 *)s;
        s = (const double *)((const u32 *)s + 1);
    }
}

/* ---- a context's methods ------------------------------------------------ */

static void set_float(const QContext *q, i32 tag, float v)
{
    Private *c = q->priv;
    u32 *p;

    if ((u32)tag < TAGS && c->tag[tag].f != v) {
        c->tag[tag].f = v;
        use(c);
        p = put(W_FLOAT, 2);
        p[0] = tag;
        p[1] = c->tag[tag].u;
    }
}

static void set_int(const QContext *q, i32 tag, u32 v)
{
    Private *c = q->priv;
    u32 *p;

    if ((u32)tag < TAGS && c->tag[tag].u != v) {
        c->tag[tag].u = v;
        use(c);
        p = put(W_INT, 2);
        p[0] = tag;
        p[1] = v;
    }
}

static void set_ptr(const QContext *q, i32 tag, const void *v)
{
    Private *c = q->priv;

    if ((u32)tag < TAGS) {
        if (tag == 13 && c->ptr[13] != v) {
            use(c);
            put(W_BIND, 1)[0] = v ? ((const Texture *)v)->number : 0;
        }
        c->ptr[tag] = v;
    }
}

static float get_float(const QContext *q, i32 tag)
{
    return (u32)tag < TAGS ? ((Private *)q->priv)->tag[tag].f : 0;
}

static u32 get_int(const QContext *q, i32 tag)
{
    return (u32)tag < TAGS ? ((Private *)q->priv)->tag[tag].u : 0;
}

static const void *get_ptr(const QContext *q, i32 tag)
{
    return (u32)tag < TAGS ? ((Private *)q->priv)->ptr[tag] : NULL;
}

static void draw_point(const QContext *q, const QGouraud *v)
{
    use(q->priv);
    copy(put(W_POINTS, 8), v, 8);
}

static void draw_line(const QContext *q, const QGouraud *a, const QGouraud *b)
{
    u32 *p;

    use(q->priv);
    p = put(W_LINES, 16);
    copy(p, a, 8);
    copy(p + 8, b, 8);
}

static void draw_tri(const QContext *q, const QGouraud *a, const QGouraud *b, const QGouraud *c, u32 flags)
{
    u32 *p;

    use(q->priv);
    p = put(W_TRIS, 24);
    copy(p, a, 8);
    copy(p + 8, b, 8);
    copy(p + 16, c, 8);
}

static void draw_textri(const QContext *q, const QTexVertex *a, const QTexVertex *b, const QTexVertex *c, u32 flags)
{
    u32 *p;

    use(q->priv);
    p = put(W_TEXTRIS, 48);
    copy(p, a, 16);
    copy(p + 16, b, 16);
    copy(p + 32, c, 16);
}

/* Vertices one after another, of SIZE words: points, lines, a line on and on,
 * triangles, a strip, a fan */
static void draw_vertices(const QContext *q, u32 n, i32 mode, const u8 *v, u32 size)
{
    static const u8 corners[6] = { 1, 2, 2, 3, 3, 3 };
    u32 op = mode == 0 ? W_POINTS : mode < 3 ? W_LINES : size == 16 ? W_TEXTRIS : W_TRIS;
    u32 k, i, j, count, w = op == W_TEXTRIS ? 16 : 8, *p;

    if ((u32)mode > 5) {
        return;
    }
    k = corners[mode];
    if (n < k) {
        return;
    }
    count = mode == 0 ? n : mode == 1 ? n / 2 : mode == 2 ? n - 1 : mode == 3 ? n / 3 : n - 2;
    use(q->priv);
    for (i = 0; i < count; i++) {
        p = put(op, k * w);
        for (j = 0; j < k; j++) {
            u32 at = mode == 1 || mode == 3 ? i * k + j : mode == 5 && j == 0 ? 0 : i + j;

            copy(p + j * w, v + at * size * 4, w);
        }
    }
}

static void draw_v(const QContext *q, u32 n, i32 mode, const QGouraud *v, const u32 *flags)
{
    draw_vertices(q, n, mode, (const u8 *)v, 8);
}

static void draw_texv(const QContext *q, u32 n, i32 mode, const QTexVertex *v, const u32 *flags)
{
    draw_vertices(q, n, mode, (const u8 *)v, 16);
}

static void draw_bitmap(const QContext *q, const QGouraud *v, const Texture *b)
{
    Private *c = q->priv;
    Word z, a, x, y;
    u32 *p;

    use(c);
    z.f = v->z;
    a.f = v->a;
    x.f = v->x;
    y.f = v->y;
    p = put(W_RECT, 7);
    p[0] = b->number;
    p[1] = x.u;
    p[2] = y.u;
    p[3] = b->width;
    p[4] = b->height;
    p[5] = z.u;
    p[6] = a.u;
}

static void submit(const QContext *q, u32 n, const QGouraud *v)
{
    ((Private *)q->priv)->corners = v;
}

static void texsubmit(const QContext *q, u32 n, const QTexVertex *v)
{
    ((Private *)q->priv)->texcorners = v;
}

static void mesh(const QContext *q, u32 n, const QIndexed *t)
{
    const QGouraud *v = ((Private *)q->priv)->corners;

    for (; v && n--; t++) {
        draw_tri(q, &v[t->v[0]], &v[t->v[1]], &v[t->v[2]], t->flags);
    }
}

static void texmesh(const QContext *q, u32 n, const QIndexed *t)
{
    const QTexVertex *v = ((Private *)q->priv)->texcorners;

    for (; v && n--; t++) {
        draw_textri(q, &v[t->v[0]], &v[t->v[1]], &v[t->v[2]], t->flags);
    }
}

static void start(const QContext *q, const QRect *dirty, const QContext *first)
{
    use(q->priv);
    put(W_START, 0);
}

static i32 swap(const QContext *q, const QRect *changed)
{
    Private *c = q->priv;
    PixMap *pm = *(*c->gd)->pixmap;
    i32 row = pm->row & 0x3fff, x = LM_MOUSE->h, y = LM_MOUSE->v;
    int near = x > c->rect.left - 32 && x < c->rect.right + 32 && y > c->rect.top - 32 && y < c->rect.bottom + 32;
    int shield = near && *LM_CURSOR_SEEN;
    u32 now = *LM_TICKS, *p;

    /* Mac OS draws the pointer on the picture, and puts back what was under
       it. So it has to be off while the picture changes. While a program has
       it hidden, only a picture that nothing follows has to be waited for:
       it may be shown again after that. */
    if (shield) {
        Rect r = { c->rect.top, c->rect.left, c->rect.bottom, c->rect.right };

        ShieldCursor(&r, 0);
    }
    use(c);
    p = put(W_SHOW, 7);
    p[0] = (u32)pm->base + c->rect.top * row + c->rect.left * (pm->size / 8);
    p[1] = row;
    p[2] = pm->size;
    p[3] = p[4] = 0;
    p[5] = c->rect.right - c->rect.left;
    p[6] = c->rect.bottom - c->rect.top;
    run();
    if (shield || (near && now - c->shown > 10)) {
        (void)reg[W_WAIT / 4];
    }
    if (shield) {
        ShowCursor();
    }
    c->shown = now;
    return Q_OK;
}

static i32 end(const QContext *q, const QRect *changed)
{
    Private *c = q->priv;

    if (!c->tag[32].u) {                /* DontSwap */
        swap(q, changed);
    }
    if (c->notice[0]) {                 /* RenderCompletion */
        ((void (*)(const QContext *, void *))c->notice[0]->code)(q, c->notice_ref[0]);
    }
    return Q_OK;
}

static i32 abort_render(const QContext *q)
{
    return Q_OK;
}

static i32 flush(const QContext *q)
{
    run();
    return Q_OK;
}

static i32 sync(const QContext *q)
{
    run();
    (void)reg[W_WAIT / 4];
    return Q_OK;
}

static i32 busy(const QContext *q)
{
    return reg[W_BUSY / 4];
}

static void clear_some(const QContext *q, u32 what, const QRect *r)
{
    Private *c = q->priv;
    u32 *p;

    use(c);
    p = put(W_CLEAR, 5);
    p[0] = what;
    p[1] = r ? r->left : 0;
    p[2] = r ? r->top : 0;
    p[3] = r ? r->right : c->rect.right - c->rect.left;
    p[4] = r ? r->bottom : c->rect.bottom - c->rect.top;
}

static i32 clear(const QContext *q, const QRect *r, const QContext *first)
{
    clear_some(q, 1, r);
    return Q_OK;
}

static i32 clearz(const QContext *q, const QRect *r, const QContext *first)
{
    clear_some(q, 2, r);
    return Q_OK;
}

static i32 set_notice(const QContext *q, u32 which, const Vector *f, void *ref)
{
    Private *c = q->priv;

    if (which > 4) {
        return Q_PARAM;
    }
    c->notice[which] = f;
    c->notice_ref[which] = ref;
    return which == 0 || !f ? Q_OK : Q_UNSUPPORTED;
}

static i32 get_notice(const QContext *q, u32 which, const Vector **f, void **ref)
{
    Private *c = q->priv;

    if (which > 4) {
        return Q_PARAM;
    }
    *f = c->notice[which];
    *ref = c->notice_ref[which];
    return Q_OK;
}

static i32 not_done(void)
{
    return Q_UNSUPPORTED;
}

static void nothing(void)
{
}

VECTOR(set_float); VECTOR(set_int); VECTOR(set_ptr); VECTOR(get_float); VECTOR(get_int); VECTOR(get_ptr);
VECTOR(draw_point); VECTOR(draw_line); VECTOR(draw_tri); VECTOR(draw_textri); VECTOR(draw_v); VECTOR(draw_texv);
VECTOR(draw_bitmap); VECTOR(start); VECTOR(end); VECTOR(abort_render); VECTOR(flush); VECTOR(sync); VECTOR(submit);
VECTOR(texsubmit); VECTOR(mesh); VECTOR(texmesh); VECTOR(set_notice); VECTOR(get_notice); VECTOR(nothing);
VECTOR(not_done); VECTOR(clear); VECTOR(clearz); VECTOR(busy); VECTOR(swap);

static const Vector *const methods[35] = {
    &v_set_float, &v_set_int, &v_set_ptr, &v_get_float, &v_get_int, &v_get_ptr, &v_draw_point, &v_draw_line,
    &v_draw_tri, &v_draw_textri, &v_draw_v, &v_draw_texv, &v_draw_bitmap, &v_start, &v_end, &v_abort_render,
    &v_flush, &v_sync, &v_submit, &v_texsubmit, &v_mesh, &v_texmesh, &v_set_notice, &v_get_notice, &v_nothing,
    &v_not_done, &v_not_done, &v_not_done, &v_not_done, &v_clear, &v_clearz, &v_not_done, &v_not_done, &v_busy,
    &v_swap
};

/* ---- the engine's methods ----------------------------------------------- */

static i32 check_device(const QDevice *d)
{
    i32 size;

    if (!d) {
        return Q_OK;
    }
    if (d->type != 1 || !d->gd) {       /* a screen; memory isn't done */
        return Q_ERROR;
    }
    size = (*(*d->gd)->pixmap)->size;
    return size == 16 || size == 32 ? Q_OK : Q_ERROR;
}

static i32 context_new(QContext *q, const QDevice *d, const QRect *r, const void *clip, u32 flags)
{
    static const struct { u8 tag; float v; } floats[] = {
        { 5, 1 }, { 7, 1 }, { 22, 0 }, { 23, 1 }, { 24, 1 }, { 25, 1 }, { 112, 1 }
    };
    Private *c;
    u32 i, n, *p;

    if (check_device(d) != Q_OK || !d) {
        return Q_UNSUPPORTED;
    }
    for (n = 0; n < CONTEXTS && shared->context[n]; n++) {
    }
    c = n < CONTEXTS && r->right > r->left && r->bottom > r->top ? NewPtrClear(sizeof *c) : NULL;
    if (!c) {
        return Q_NOMEM;
    }
    shared->context[n] = 1;
    c->number = n;
    c->flags = flags;
    c->gd = d->gd;
    c->rect = *r;
    q->priv = c;
    for (i = 0; i < 35; i++) {
        if (i < 28 || q->version >= 4) {        /* RAVE 1.6 has the rest */
            q->m[i] = methods[i];
        }
    }
    p = put(W_CONTEXT, 4);
    p[0] = n;
    p[1] = r->right - r->left;
    p[2] = r->bottom - r->top;
    p[3] = flags;
    shared->current = NULL;
    for (i = 0; i < sizeof floats / sizeof *floats; i++) {
        set_float(q, floats[i].tag, floats[i].v);
    }
    set_int(q, 0, flags & 1 ? 0 : 1);   /* nearer is in front */
    set_int(q, 27, 15);                 /* all of a pixel, */
    set_int(q, 28, 1);                  /* and its depth */
    return Q_OK;
}

static void context_delete(Private *c)
{
    if (!c) {
        return;
    }
    put(W_CONTEXT_GONE, 1)[0] = c->number;
    run();
    (void)reg[W_WAIT / 4];              /* the screen isn't its any more */
    if (shared->current == c) {
        shared->current = NULL;
    }
    shared->context[c->number] = 0;
    DisposePtr(c);
}

static i32 bytes_of(i32 type)
{
    switch (type) {
    case 1: case 2: case 7: case 10: case 13:
        return 2;
    case 3: case 4:
        return 4;
    case 8:
        return 3;
    case 9: case 12:
        return 1;
    }
    return 0;
}

static i32 texture_new(u32 flags, i32 type, const QImage *image, Texture **out)
{
    i32 b = bytes_of(type), l, levels = 1, w, h, y;
    u32 n, *p;
    Texture *t;

    *out = NULL;
    if (!b) {
        return Q_UNSUPPORTED;
    }
    w = image->width;
    h = image->height;
    if (w < 1 || h < 1 || w > 2048 || h > 2048) {
        return Q_NOMEM;
    }
    if (flags & 2) {                    /* each half as large as the last */
        while (w >> levels || h >> levels) {
            levels++;
        }
    }
    for (n = 1; n <= TEXTURES && shared->texture[n]; n++) {
    }
    t = n <= TEXTURES ? NewPtrClear(sizeof *t) : NULL;
    if (!t) {
        return Q_NOMEM;
    }
    shared->texture[n] = 1;
    t->number = n;
    t->width = w;
    t->height = h;
    p = put(W_TEXTURE, 5);
    p[0] = n;
    p[1] = type;
    p[2] = w;
    p[3] = h;
    p[4] = levels;
    for (l = 0; l < levels; l++) {
        i32 lw = w >> l ? w >> l : 1, lh = h >> l ? h >> l : 1, words = (lw * b + 3) / 4;
        i32 rows = 0;

        for (y = 0; y < lh; y++) {
            i32 from = flags & 0x40 ? lh - 1 - y : y, i;        /* FlipOrigin */
            const u8 *s = image[l].data + from * image[l].row;

            if (!rows) {
                rows = 65536 / (words * 4);
                rows = rows < lh - y ? rows : lh - y;
                p = put(W_TEXELS, 4 + rows * words);
                p[0] = n;
                p[1] = l;
                p[2] = y;
                p[3] = rows;
                p += 4;
            }
            rows--;
            if (lw * b & 3) {           /* not a byte too many */
                for (i = 0; i < lw * b; i++) {
                    ((u8 *)p)[i] = s[i];
                }
                p += words;
            } else {
                for (i = 0; i < words; i++) {
                    *p++ = ((const u32 *)s)[i];
                }
            }
        }
    }
    *out = t;
    return Q_OK;
}

static i32 bitmap_new(u32 flags, i32 type, const QImage *image, Texture **out)
{
    return texture_new(flags & ~2, type, image, out);
}

static i32 texture_detach(Texture *t)
{
    return Q_OK;                        /* it's copied at once */
}

static void texture_delete(Texture *t)
{
    if (t) {
        put(W_TEXTURE_GONE, 1)[0] = t->number;
        shared->texture[t->number] = 0;
        DisposePtr(t);
    }
}

static i32 gestalt(u32 what, void *answer)
{
    static const char name[] = "RISC3D GFX";
    u32 *a = answer, i;

    switch (what) {
    case 0:     /* textures, their quality and colour, blending, its alpha,
                   PerspectiveZ, OpenGL's blending, no clear, fog by alpha and depth,
                   mipmap bias, masks, alpha test, clearing */
        *a = 0x2 | 0x4 | 0x8 | 0x10 | 0x20 | 0x100 | 0x200 | 0x400 | 0x20000 | 0x40000 | 0x100000 | 0x200000 | 0x400000 |
             0x800000 | 0x10000000 | 0x20000000;
        return Q_OK;
    case 1:     /* fast: lines, both kinds of triangle, quality, blending, fog */
        *a = 1 | 2 | 4 | 8 | 0x10 | 0x200 | 0x400;
        return Q_OK;
    case 2:
        *a = 0x52335344;                /* 'R3SD' */
        return Q_OK;
    case 3:
        *a = 1;
        return Q_OK;
    case 4:
        *a = 1;
        return Q_OK;
    case 5:
        *a = sizeof name - 1;
        return Q_OK;
    case 6:
        for (i = 0; i < sizeof name; i++) {
            ((char *)answer)[i] = name[i];
        }
        return Q_OK;
    case 7:
    case 8:
        *a = 64 << 20;
        return Q_OK;
    case 9:
    case 10:
        *a = 1 << 1 | 1 << 2 | 1 << 3 | 1 << 4;
        return Q_OK;
    case 11:
    case 13:
        *a = 1 << 1 | 1 << 2 | 1 << 3 | 1 << 4 | 1 << 7 | 1 << 8 | 1 << 9 | 1 << 10 | 1 << 12;
        return Q_OK;
    case 12:
    case 14:
        *a = 1 << 2 | 1 << 4;
        return Q_OK;
    case 15:                            /* SwapBuffers */
        *a = 0x10 | 0x8;
        return Q_OK;
    case 16:
        *a = 0;
        return Q_OK;
    }
    return Q_UNKNOWN;
}

VECTOR(context_new); VECTOR(context_delete); VECTOR(check_device); VECTOR(gestalt); VECTOR(texture_new);
VECTOR(texture_detach); VECTOR(texture_delete); VECTOR(bitmap_new);

static i32 get_method(i32 tag, const Vector **method)
{
    static const Vector *const m[10] = {
        &v_context_new, &v_context_delete, &v_check_device, &v_gestalt, &v_texture_new, &v_texture_detach,
        &v_texture_delete, &v_bitmap_new, &v_texture_detach, &v_texture_delete
    };

    if ((u32)tag >= 10) {
        return Q_PARAM;                 /* tables of colours */
    }
    *method = m[tag];
    return Q_OK;
}
VECTOR(get_method);

/* ---- the start ---------------------------------------------------------- */

static int find_card(void)
{
    void *cookie;
    RegEntry e;
    u8 done = 0;
    u32 op = 5, id, size, address[6];

    if (RegistryEntryIterateCreate(&cookie)) {
        return 0;
    }
    while (!RegistryEntryIterate(&cookie, op, &e, &done) && !done) {
        op = 1;
        size = 4;
        if (RegistryPropertyGet(&e, "device-id", &id, &size) || id != W_DEVICE) {
            continue;
        }
        size = 4;
        if (RegistryPropertyGet(&e, "vendor-id", &id, &size) || id != W_VENDOR) {
            continue;
        }
        size = sizeof address;
        if (!RegistryPropertyGet(&e, "AAPL,address", address, &size) && size >= 8) {
            reg = (volatile u32 *)address[0];
            mem = (u8 *)address[1];
            break;
        }
    }
    RegistryEntryIterateDispose(&cookie);
    return reg && reg[W_MAGIC / 4] == W_MAGIC_IS && reg[W_VERSION / 4] == W_VERSION_IS;
}

/* Mac OS calls this in each program that RAVE loads it for. An error would
 * have RAVE say so; without the card there's just nothing to register. */
static i16 init(void *block)
{
    u32 *last;

    if (!find_card()) {
        return 0;
    }
    mem_size = reg[W_SIZE / 4];
    room = reg[W_ROOM / 4];
    last = (u32 *)(mem + mem_size - 8);
    if (last[0] == W_MAGIC_IS && last[1]) {
        shared = (Shared *)last[1];
    }
    if (!shared || shared->magic != W_MAGIC_IS) {
        u32 i;

        shared = NewPtrSys(sizeof *shared);
        if (!shared) {
            return 0;
        }
        for (i = 0; i < sizeof *shared; i++) {
            ((u8 *)shared)[i] = 0;
        }
        shared->magic = W_MAGIC_IS;
        shared->queue = mem + reg[W_BUFFER / 4];
        last[0] = W_MAGIC_IS;
        last[1] = (u32)shared;
    }
    QARegisterEngine(&v_get_method);
    return 0;
}
HIDE const Vector init_vector = { (void *)init, 0 };
