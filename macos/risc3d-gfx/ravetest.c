/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * RaveTest: says which RAVE engines there are, and for each draws a
 * picture with each kind of thing in it, and measures. A click moves on.
 */
#include "mac.h"

typedef struct { u8 opaque[256]; } Globals;
HIDE void InitGraf(void *port);
HIDE void InitFonts(void);
HIDE void InitWindows(void);
HIDE void InitCursor(void);
HIDE void HideCursor(void);
HIDE void *NewCWindow(void *storage, const Rect *r, const u8 *title, u8 visible, i16 kind, void *behind, u8 go_away, i32 ref);
HIDE void SetPort(void *port);
HIDE void MoveTo(i16 h, i16 v);
HIDE void DrawString(const u8 *s);
HIDE void EraseRect(const Rect *r);
HIDE u8 Button(void);
HIDE u32 TickCount(void);
HIDE void ExitToShell(void);
HIDE void Microseconds(u32 *t);
HIDE GDevice **GetMainDevice(void);
HIDE u8 WaitNextEvent(u16 mask, Event *e, u32 sleep, void *region);

HIDE void *QADeviceGetFirstEngine(const QDevice *d);
HIDE void *QADeviceGetNextEngine(const QDevice *d, void *e);
HIDE i32 QAEngineGestalt(void *e, u32 what, void *answer);
HIDE i32 QADrawContextNew(const QDevice *d, const QRect *r, const void *clip, void *e, u32 flags, QContext **out);
HIDE void QADrawContextDelete(QContext *c);
HIDE i32 QATextureNew(void *e, u32 flags, i32 type, const QImage *image, void **out);

HIDE void q_float(QContext *q, i32 tag, float v);
HIDE void q_int(QContext *q, i32 tag, u32 v);
HIDE void q_ptr(QContext *q, i32 tag, const void *v);
HIDE void q_point(QContext *q, const QGouraud *v);
HIDE void q_line(QContext *q, const QGouraud *a, const QGouraud *b);
HIDE void q_tri(QContext *q, const QGouraud *a, const QGouraud *b, const QGouraud *c, u32 flags);
HIDE void q_textri(QContext *q, const QTexVertex *a, const QTexVertex *b, const QTexVertex *c, u32 flags);
HIDE void q_vertices(QContext *q, u32 n, i32 mode, const QGouraud *v, const u32 *flags);
HIDE void q_texvertices(QContext *q, u32 n, i32 mode, const QTexVertex *v, const u32 *flags);
HIDE void q_bitmap(QContext *q, const QGouraud *v, void *b);
HIDE void q_start(QContext *q, const QRect *r, QContext *first);
HIDE i32 q_end(QContext *q, const QRect *r);
HIDE i32 q_sync(QContext *q);
HIDE void q_submit(QContext *q, u32 n, const QTexVertex *v);
HIDE void q_mesh(QContext *q, u32 n, const QIndexed *t);

#define W 512
#define H 384

static Globals globals;
static u8 line[256];
static i16 row = 20;

static void add(const char *s)
{
    while (*s && line[0] < 250) {
        line[++line[0]] = *s++;
    }
}

static void add_n(u32 n)
{
    char b[12], *p = b + 11;

    *p = 0;
    do {
        *--p = '0' + n % 10;
    } while (n /= 10);
    add(p);
}

static void say(void)
{
    MoveTo(8, row);
    DrawString(line);
    row += 15;
    line[0] = 0;
}

static void click(void)
{
    Event e;

    while (!Button()) {
        WaitNextEvent(0, &e, 2, NULL);
    }
    while (Button()) {
    }
}

static float t_sin(float x)             /* near enough, for -pi to pi */
{
    float y = 1.2732395f * x - 0.4052847f * x * (x < 0 ? -x : x);

    return 0.775f * y + 0.225f * y * (y < 0 ? -y : y);
}

static float t_cos(float x)
{
    x += 1.5707963f;
    return t_sin(x > 3.1415927f ? x - 6.2831853f : x);
}

static QGouraud gv(float x, float y, float z, u32 rgb, float a)
{
    QGouraud v = { x, y, z, 1, (rgb >> 16) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f, a };

    return v;
}

static QTexVertex tv(float x, float y, float z, float u, float v)
{
    /* what's further has less of 1/w */
    float w = 1 - 0.8f * z;
    QTexVertex t = { x, y, z, w, 0, 0, 0, 1, u * w, v * w, { 1, 1, 1 }, { 0, 0, 0 } };

    return t;
}

static u32 texels[64 * 64 + 32 * 32 + 16 * 16 + 8 * 8 + 4 * 4 + 2 * 2 + 1];
static u16 texels16[64 * 64];

/* An arrow up on squares; red at the left, green at the right */
static void make_textures(void)
{
    i32 x, y, l, at = 0;

    for (l = 0; l < 7; l++) {
        i32 n = 64 >> l;

        for (y = 0; y < n; y++) {
            for (x = 0; x < n; x++) {
                i32 px = x << l, py = y << l, d = px < 32 ? 32 - px : px - 31;
                i32 in = py < 30 ? d < py : d < 10 && py < 60;
                u32 c = in ? 0xffffffff : ((px ^ py) & 8 ? 0x80000000 : 0xff000000) | (255 - px * 4) << 16 | px * 4 << 8;

                texels[at++] = c;
            }
        }
    }
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 64; x++) {
            u32 c = texels[y * 64 + x];

            /* ARGB16: one bit of alpha */
            texels16[y * 64 + x] = (c >> 31 & (c >> 30 & 1)) << 15 | (c >> 19 & 31) << 10 | (c >> 11 & 31) << 5 | (c >> 3 & 31);
        }
    }
}

static void quad(QContext *q, float x, float y, float w, float h, float z)
{
    QTexVertex v[4] = { tv(x, y, z, 0, 1), tv(x + w, y, z, 1, 1), tv(x, y + h, z, 0, 0), tv(x + w, y + h, z, 1, 0) };

    q_texvertices(q, 4, 4, v, NULL);
}

static void scene(QContext *q, void *t32, void *t16, void *bitmap, i32 frame)
{
    float turn = (frame % 360) * 0.0174533f - 3.1415927f;
    QGouraud a, b, c, f[8];
    i32 i;

    q_float(q, 1, 1);
    q_float(q, 2, 0.1f);
    q_float(q, 3, 0.1f);
    q_float(q, 4, 0.3f);
    q_start(q, NULL, NULL);

    /* 1: shaded, and one through another (depth) */
    q_ptr(q, 13, NULL);
    a = gv(20, 120, 0.5f, 0xff0000, 1);
    b = gv(120, 120, 0.5f, 0x00ff00, 1);
    c = gv(70, 20, 0.5f, 0x0000ff, 1);
    q_tri(q, &a, &b, &c, 0);
    a = gv(20, 50, 0.1f, 0xffff00, 1);
    b = gv(120, 50, 0.9f, 0xffff00, 1);
    c = gv(70, 110, 0.5f, 0xffff00, 1);
    q_tri(q, &a, &b, &c, 0);

    /* 2: textures as they are; the arrow points up */
    q_int(q, 12, 0);
    q_int(q, 11, 0);
    q_ptr(q, 13, t32);
    quad(q, 140, 20, 100, 100, 0.5f);
    /* 3: smoothed, and lit (modulate) */
    q_int(q, 11, 2);
    q_int(q, 12, 1);
    {
        QTexVertex v[4] = { tv(260, 20, 0.5f, 0, 1), tv(360, 20, 0.5f, 1, 1), tv(260, 120, 0.5f, 0, 0), tv(360, 120, 0.5f, 1, 0) };

        v[0].kd[0] = v[0].kd[1] = v[0].kd[2] = 0;
        v[3].kd[0] = 0;
        q_textri(q, &v[0], &v[1], &v[2], 0);
        q_textri(q, &v[1], &v[3], &v[2], 0);
    }
    /* 4: 16 bits, its see-through squares blended */
    q_int(q, 12, 0);
    q_int(q, 9, 1);
    q_ptr(q, 13, t16);
    quad(q, 380, 20, 100, 100, 0.5f);

    /* 5: a floor going away: perspective and mipmaps */
    q_int(q, 9, 0);
    q_ptr(q, 13, t32);
    {
        QTexVertex v[4];

        v[0] = tv(20, 370, 0, 0, 0);
        v[1] = tv(240, 370, 0, 1, 0);
        v[2] = tv(110, 250, 0.99f, 0, 1);
        v[3] = tv(150, 250, 0.99f, 1, 1);
        for (i = 0; i < 4; i++) {
            v[i].u *= 4;
            v[i].v *= 8;
        }
        q_int(q, 10, 1);
        q_texvertices(q, 4, 4, v, NULL);
        q_int(q, 10, 0);
    }

    /* 6: a wheel (a fan), half to be seen through, over what's there */
    q_ptr(q, 13, NULL);
    q_int(q, 9, 1);
    f[0] = gv(140, 180, 0.05f, 0xffffff, 0.5f);
    for (i = 1; i < 8; i++) {
        float t = turn + i * 1.0471976f;

        t = t > 3.1415927f ? t - 6.2831853f : t;
        t = t > 3.1415927f ? t - 6.2831853f : t;
        f[i] = gv(140 + 70 * t_cos(t), 180 + 70 * t_sin(t), 0.05f, i & 1 ? 0xff00ff : 0x00ffff, 0.5f);
    }
    f[7] = f[1];
    q_vertices(q, 8, 5, f, NULL);
    q_int(q, 9, 0);

    /* 7: a mesh by numbers, turning */
    {
        static const QIndexed t[2] = { { 0, { 0, 1, 2 } }, { 0, { 2, 1, 3 } } };
        QTexVertex v[4];
        float s = 45 * t_sin(turn), k = 45 * t_cos(turn);

        v[0] = tv(330 - k + s, 200 - s - k, 0.4f, 0, 1);
        v[1] = tv(330 + k + s, 200 + s - k, 0.4f, 1, 1);
        v[2] = tv(330 - k - s, 200 - s + k, 0.4f, 0, 0);
        v[3] = tv(330 + k - s, 200 + s + k, 0.4f, 1, 0);
        q_ptr(q, 13, t32);
        q_submit(q, 4, v);
        q_mesh(q, 2, t);
    }
    /* 8: fog, more to the right */
    q_ptr(q, 13, NULL);
    q_int(q, 17, 1);
    q_float(q, 19, 0.8f);
    q_float(q, 20, 0.8f);
    q_float(q, 21, 0.8f);
    f[0] = gv(420, 150, 0.4f, 0xff0000, 1);
    f[1] = gv(500, 150, 0.4f, 0xff0000, 0);
    f[2] = gv(420, 240, 0.4f, 0xff0000, 1);
    f[3] = gv(500, 240, 0.4f, 0xff0000, 0);
    q_vertices(q, 4, 4, f, NULL);
    q_int(q, 17, 0);

    /* 9: lines, thin and thick, and points */
    for (i = 0; i < 5; i++) {
        q_float(q, 5, 1 + i);
        a = gv(270, 280 + i * 15, 0.2f, 0xffffff, 1);
        b = gv(380, 290 + i * 15, 0.2f, 0xff8000, 1);
        q_line(q, &a, &b);
        a = gv(270 + i * 20, 365, 0.2f, 0x00ff00, 1);
        q_point(q, &a);
    }
    /* 10: a bitmap */
    a = gv(410, 280, 0.2f, 0xffffff, 1);
    q_bitmap(q, &a, bitmap);
    q_end(q, NULL);
}

/* N textured triangles of about SIZE pixels a side, each on its own */
static u32 measure(QContext *q, void *t, i32 n, float size)
{
    static QTexVertex v[3 * 64];
    u32 from[2], to[2], frames = 0, i;

    for (i = 0; i < 64; i++) {
        float x = (i * 37) % (u32)(W - size), y = (i * 53) % (u32)(H - size), z = i / 64.0f;

        v[3 * i] = tv(x, y, z, 0, 1);
        v[3 * i + 1] = tv(x + size, y, z, 1, 1);
        v[3 * i + 2] = tv(x, y + size, z, 0, 0);
    }
    q_ptr(q, 13, t);
    q_int(q, 12, 1);
    q_sync(q);
    Microseconds(from);
    do {
        q_start(q, NULL, NULL);
        for (i = 0; i < n; i++) {
            QTexVertex *p = &v[3 * (i & 63)];

            q_textri(q, p, p + 1, p + 2, 0);
        }
        q_end(q, NULL);
        frames++;
        Microseconds(to);
    } while (to[1] - from[1] < 5000000);
    q_sync(q);
    Microseconds(to);
    return frames * 1000 / ((to[1] - from[1]) / 10000);     /* tenths */
}

static void rate(const char *what, u32 tenths, u32 triangles)
{
    add(what);
    add_n(tenths / 10);
    add(".");
    add_n(tenths % 10);
    add(" pictures a second");
    if (triangles) {
        add(", ");
        add_n(tenths * triangles / 10);
        add(" triangles");
    }
    say();
}

static void main(void)
{
    static const Rect at = { 60, 60, 60 + H, 60 + W };
    QDevice dev = { 1 };
    QRect r = { 60, 60 + W, 60, 60 + H };
    QContext *q = NULL;
    QImage image[7];
    void *e, *all[10], *t32 = NULL, *t16 = NULL, *bitmap = NULL, *w;
    i32 i, err, engines = 0, now = 0;

    InitGraf(globals.opaque + 202);
    InitFonts();
    InitWindows();
    InitCursor();
    w = NewCWindow(NULL, &at, (const u8 *)"\010RaveTest", 1, 4, (void *)-1, 0, 0);
    SetPort(w);
    dev.gd = GetMainDevice();
    for (e = QADeviceGetFirstEngine(&dev); e && engines < 10; e = QADeviceGetNextEngine(&dev, e)) {
        char name[64];
        u32 n = 0, o = 0;

        QAEngineGestalt(e, 5, &n);
        for (i = 0; i < 64; i++) {
            name[i] = 0;
        }
        if (n < 63) {
            QAEngineGestalt(e, 6, name);
        }
        QAEngineGestalt(e, 0, &o);
        add("Engine: ");
        add(name);
        add(", can do ");
        add_n(o);
        say();
        all[engines++] = e;
    }
    if (!engines) {
        add("No engine. Click to go.");
        say();
        click();
        ExitToShell();
    }
    make_textures();
    for (i = err = 0; i < 7; i++) {
        image[i].width = image[i].height = 64 >> i;
        image[i].row = 4 * (64 >> i);
        image[i].data = (const u8 *)&texels[err];
        err += (64 >> i) * (64 >> i);
    }
next:
    e = all[now];
    q = NULL;
    t32 = t16 = bitmap = NULL;
    image[0].row = 256;
    image[0].data = (const u8 *)texels;
    add("Engine ");
    add_n(now + 1);
    add(": ");
    err = QADrawContextNew(&dev, &r, NULL, e, 4, &q);
    add("context ");
    add_n(err);
    err = QATextureNew(e, 2, 4, image, &t32);
    add(", textures ");
    add_n(err);
    err = QATextureNew(e, 0, 4, image, &bitmap);
    add_n(err);
    image[0].row = 128;
    image[0].data = (const u8 *)texels16;
    err = QATextureNew(e, 0, 2, image, &t16);
    add_n(err);
    add(". Click to draw.");
    say();
    click();
    if (q && t32 && t16) {
        u32 a, b, c, d, from = TickCount();

        for (i = 0; !Button(); i++) {
            scene(q, t32, t16, bitmap, 45);
        }
        a = i * 600 / (TickCount() - from + 1);
        while (Button()) {
        }
        HideCursor();                   /* as games do */
        b = measure(q, t32, 1000, 16);
        c = measure(q, t32, 5000, 4);
        d = measure(q, t32, 100, 200);
        QADrawContextDelete(q);
        ShowCursor();
        EraseRect(&(Rect){ 0, 0, H, W });
        row = 20;
        rate("The picture: ", a, 0);
        rate("1000 triangles of 16 pixels: ", b, 1000);
        rate("5000 of 4: ", c, 5000);
        rate("100 of 200: ", d, 100);
    }
    if (++now < engines) {
        goto next;
    }
    add("That's all. Click to go.");
    say();
    click();
    ExitToShell();
}
HIDE const Vector main_vector = { (void *)main, 0 };
