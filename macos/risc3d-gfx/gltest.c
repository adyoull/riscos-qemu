/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * GLTest: draws with OpenGL in each of the ways that programs use it, in a
 * window, and measures. A click moves on.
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
HIDE void ExitToShell(void);
HIDE void Microseconds(u32 *t);
HIDE u8 WaitNextEvent(u16 mask, Event *e, u32 sleep, void *region);

HIDE void *aglChoosePixelFormat(const void *devices, i32 n, const i32 *a);
HIDE void *aglCreateContext(void *f, void *share);
HIDE u8 aglSetDrawable(void *c, void *port);
HIDE u8 aglSetCurrentContext(void *c);
HIDE void aglSwapBuffers(void *c);
HIDE u8 aglDestroyContext(void *c);
HIDE const char *glGetString(u32 name);
HIDE u32 glGetError(void);
HIDE void glGetIntegerv(u32 name, i32 *v);
HIDE void glClear(u32 what);
HIDE void glEnable(u32 what);
HIDE void glDisable(u32 what);
HIDE void glMatrixMode(u32 m);
HIDE void glLoadIdentity(void);
HIDE void glPushMatrix(void);
HIDE void glPopMatrix(void);
HIDE void glViewport(i32 x, i32 y, i32 w, i32 h);
HIDE void glBegin(u32 mode);
HIDE void glEnd(void);
HIDE void glTexImage2D(u32 target, i32 level, i32 inside, i32 w, i32 h, i32 border, u32 format, u32 type, const void *v);
HIDE void glGenTextures(i32 n, u32 *v);
HIDE void glBindTexture(u32 target, u32 name);
HIDE void glTexParameteri(u32 target, u32 name, i32 v);
HIDE void glTexEnvi(u32 target, u32 name, i32 v);
HIDE void glVertexPointer(i32 size, u32 type, i32 stride, const void *v);
HIDE void glNormalPointer(u32 type, i32 stride, const void *v);
HIDE void glColorPointer(i32 size, u32 type, i32 stride, const void *v);
HIDE void glTexCoordPointer(i32 size, u32 type, i32 stride, const void *v);
HIDE void glEnableClientState(u32 what);
HIDE void glDisableClientState(u32 what);
HIDE void glDrawElements(u32 mode, i32 n, u32 type, const void *v);
HIDE void glDrawArrays(u32 mode, i32 first, i32 n);
HIDE void glLightfv(u32 light, u32 name, const float *v);
HIDE void glBlendFunc(u32 a, u32 b);
HIDE void glFogfv(u32 name, const float *v);
HIDE void glFogi(u32 name, i32 v);
HIDE u32 glGenLists(i32 n);
HIDE void glNewList(u32 l, u32 mode);
HIDE void glEndList(void);
HIDE void glCallList(u32 l);
HIDE void glReadPixels(i32 x, i32 y, i32 w, i32 h, u32 format, u32 type, void *v);
HIDE void glFinish(void);
HIDE void glVertex3fv(const float *v);
HIDE void glNormal3fv(const float *v);
HIDE void glColor4ubv(const u8 *v);
HIDE void glColor3ub(i32 r, i32 g, i32 b);
/* Floats: a Mac's are in the same registers as ours */
HIDE void glClearColor(float r, float g, float b, float a);
HIDE void glRotatef(float a, float x, float y, float z);
HIDE void glTranslatef(float x, float y, float z);
HIDE void glVertex2f(float x, float y);
HIDE void glVertex3f(float x, float y, float z);
HIDE void glTexCoord2f(float s, float t);
HIDE void glColor3f(float r, float g, float b);
HIDE void glColor4f(float r, float g, float b, float a);
HIDE void glLineWidth(float w);
HIDE void glPointSize(float w);
HIDE void gluPerspective(double y, double aspect, double near, double far);
HIDE void gluOrtho2D(double l, double r, double b, double t);
HIDE i32 gluBuild2DMipmaps(u32 target, i32 inside, i32 w, i32 h, u32 format, u32 type, const void *v);
HIDE void *gluNewQuadric(void);

#define W 512
#define H 384
#define RINGS 40
#define SIDES 64

static Globals globals;
static u8 line[256];
static i16 row = 20;

static void add(const char *s)
{
    while (s && *s && line[0] < 90) {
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

static float t_sin(float x)
{
    float y;

    while (x > 3.1415927f) {
        x -= 6.2831853f;
    }
    y = 1.2732395f * x - 0.4052847f * x * (x < 0 ? -x : x);
    return 0.775f * y + 0.225f * y * (y < 0 ? -y : y);
}

static float t_cos(float x)
{
    return t_sin(x + 1.5707963f);
}

typedef struct {
    float p[3], n[3], t[2];
    u8 c[4];
} Vertex;

static Vertex donut[(RINGS + 1) * (SIDES + 1)];
static u16 corners[RINGS * SIDES * 6];
static u8 texels[64 * 64 * 4];
static u16 texels16[32 * 32];
static u32 texture[2], list;

static void make(void)
{
    u32 i, j, n = 0, x, y;

    for (i = 0; i <= RINGS; i++) {
        float a = 6.2831853f * i / RINGS, ca = t_cos(a), sa = t_sin(a);

        for (j = 0; j <= SIDES; j++) {
            float b = 6.2831853f * j / SIDES, cb = t_cos(b), sb = t_sin(b);
            Vertex *v = &donut[i * (SIDES + 1) + j];

            v->n[0] = ca * cb;
            v->n[1] = ca * sb;
            v->n[2] = sa;
            v->p[0] = (1 + 0.42f * ca) * cb;
            v->p[1] = (1 + 0.42f * ca) * sb;
            v->p[2] = 0.42f * sa;
            v->t[0] = 8.0f * j / SIDES;
            v->t[1] = 3.0f * i / RINGS;
            v->c[0] = 128 + 127 * cb;
            v->c[1] = 128 + 127 * sb;
            v->c[2] = 128 + 127 * sa;
            v->c[3] = 255;
            if (i < RINGS && j < SIDES) {
                u32 k = i * (SIDES + 1) + j;

                corners[n++] = k;
                corners[n++] = k + 1;
                corners[n++] = k + SIDES + 1;
                corners[n++] = k + SIDES + 1;
                corners[n++] = k + 1;
                corners[n++] = k + SIDES + 2;
            }
        }
    }
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 64; x++) {
            u8 *t = &texels[(y * 64 + x) * 4];
            u32 d = x < 32 ? 32 - x : x - 31, up = 63 - y;
            int in = up < 30 ? d < up : d < 10 && up < 60;

            t[0] = in ? 255 : 255 - x * 4;
            t[1] = in ? 255 : x * 4;
            t[2] = in ? 255 : 0;
            t[3] = in ? 255 : (x ^ y) & 8 ? 128 : 255;
        }
    }
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 32; x++) {      /* 1555, the top bit first */
            texels16[y * 32 + x] = 0x8000 | (x ^ y & 8 ? x : 31 - x) << 10 | y << 5 | 31 - y;
        }
    }
}

static void flat(void)
{
    glMatrixMode(0x1701);
    glLoadIdentity();
    gluOrtho2D(0, W, 0, H);
    glMatrixMode(0x1700);
    glLoadIdentity();
}

static void deep(void)
{
    glMatrixMode(0x1701);
    glLoadIdentity();
    gluPerspective(45, (double)W / H, 0.5, 100);
    glMatrixMode(0x1700);
    glLoadIdentity();
}

static void arrays(void)
{
    glVertexPointer(3, 0x1406, sizeof(Vertex), donut[0].p);
    glNormalPointer(0x1406, sizeof(Vertex), donut[0].n);
    glTexCoordPointer(2, 0x1406, sizeof(Vertex), donut[0].t);
    glColorPointer(4, 0x1401, sizeof(Vertex), donut[0].c);
    glEnableClientState(0x8074);
}

static void scene(float turn)
{
    static const float light[4] = { 1, 1, 2, 0 }, fog[4] = { 0.1f, 0.1f, 0.3f, 1 };
    static const float flats[4][2] = { { 20, 20 }, { 100, 20 }, { 60, 90 } };
    i32 i;

    glClearColor(0.1f, 0.1f, 0.3f, 1);
    glClear(0x4100);

    /* 1: a floor of textures, going into fog */
    deep();
    glEnable(0x0b71);
    glEnable(0x0de1);
    glBindTexture(0x0de1, texture[0]);
    glEnable(0x0b60);
    glFogi(0x0b65, 0x0800);
    glFogfv(0x0b66, fog);
    {
        static const float density = 0.06f;

        glFogfv(0x0b62, &density);
    }
    glColor3f(1, 1, 1);
    glBegin(7);
    glTexCoord2f(0, 0);
    glVertex3f(-8, -1.5f, -2);
    glTexCoord2f(16, 0);
    glVertex3f(8, -1.5f, -2);
    glTexCoord2f(16, 32);
    glVertex3f(8, -1.5f, -34);
    glTexCoord2f(0, 32);
    glVertex3f(-8, -1.5f, -34);
    glEnd();
    glDisable(0x0b60);

    /* 2: a donut from arrays, lit and textured */
    arrays();
    glEnableClientState(0x8075);
    glEnableClientState(0x8078);
    glEnable(0x0b50);
    glEnable(0x4000);
    glLightfv(0x4000, 0x1203, light);
    glPushMatrix();
    glTranslatef(-1.3f, 0.5f, -5);
    glRotatef(turn, 0.3f, 1, 0.1f);
    glDrawElements(4, RINGS * SIDES * 6, 0x1403, corners);
    glPopMatrix();
    glDisable(0x0b50);
    glDisable(0x0de1);
    glDisableClientState(0x8075);
    glDisableClientState(0x8078);

    /* 3: one with its corners' colours, from a list */
    glPushMatrix();
    glTranslatef(1.5f, 0.6f, -5.5f);
    glRotatef(-turn, 1, 0.4f, 0);
    glCallList(list);
    glPopMatrix();
    glDisableClientState(0x8074);

    /* 4: on the flat: a triangle, a picture to be seen through, lines, points */
    flat();
    glDisable(0x0b71);
    glBegin(4);
    for (i = 0; i < 3; i++) {
        glColor3ub(i == 0 ? 255 : 0, i == 1 ? 255 : 0, i == 2 ? 255 : 0);
        glVertex2f(flats[i][0], flats[i][1]);
    }
    glEnd();
    glEnable(0x0de1);
    glEnable(0x0be2);
    glBlendFunc(0x0302, 0x0303);
    glColor4f(1, 1, 1, 0.8f);
    glBegin(5);
    glTexCoord2f(0, 0);
    glVertex2f(120, 20);
    glTexCoord2f(1, 0);
    glVertex2f(190, 20);
    glTexCoord2f(0, 1);
    glVertex2f(120, 90);
    glTexCoord2f(1, 1);
    glVertex2f(190, 90);
    glEnd();
    glDisable(0x0be2);
    glBindTexture(0x0de1, texture[1]);
    glBegin(5);
    glTexCoord2f(0, 0);
    glVertex2f(210, 20);
    glTexCoord2f(1, 0);
    glVertex2f(280, 20);
    glTexCoord2f(0, 1);
    glVertex2f(210, 90);
    glTexCoord2f(1, 1);
    glVertex2f(280, 90);
    glEnd();
    glDisable(0x0de1);
    for (i = 0; i < 5; i++) {
        glLineWidth(1 + i);
        glColor3f(1, 1 - i * 0.2f, 0);
        glBegin(1);
        glVertex2f(300, 20 + i * 15);
        glVertex2f(400, 30 + i * 15);
        glEnd();
        glPointSize(2 + 2 * i);
        glBegin(0);
        glVertex2f(420 + i * 18, 40);
        glEnd();
    }
}

static u32 rate(void *c, i32 donuts)
{
    u32 from[2], to[2], n = 0;
    i32 i;

    glEnable(0x0b71);
    glEnable(0x0de1);
    glEnable(0x0b50);
    glBindTexture(0x0de1, texture[0]);
    arrays();
    glEnableClientState(0x8075);
    glEnableClientState(0x8078);
    glFinish();
    Microseconds(from);
    do {
        if (!donuts) {
            scene(n * 3);
        } else {
            glClear(0x4100);
            deep();
            for (i = 0; i < donuts; i++) {
                glPushMatrix();
                glTranslatef(i & 1 ? 1.2f : -1.2f, i & 2 ? 1 : -1, -6);
                glRotatef(n * 3 + i * 40, 1, 1, 0);
                glDrawElements(4, RINGS * SIDES * 6, 0x1403, corners);
                glPopMatrix();
            }
        }
        aglSwapBuffers(c);
        n++;
        Microseconds(to);
    } while (to[1] - from[1] < 5000000);
    glFinish();
    Microseconds(to);
    glDisable(0x0b50);
    glDisable(0x0de1);
    glDisableClientState(0x8075);
    glDisableClientState(0x8078);
    return n * 1000 / ((to[1] - from[1]) / 10000);
}

static u32 one_by_one(void *c)
{
    u32 from[2], to[2], n = 0, i;

    glEnable(0x0b71);
    glDisable(0x0b50);
    glFinish();
    Microseconds(from);
    do {
        glClear(0x4100);
        deep();
        glTranslatef(0, 0, -4);
        glRotatef(n * 3, 1, 1, 0);
        glBegin(4);
        for (i = 0; i < 6000; i++) {
            const Vertex *v = &donut[corners[i]];

            glColor4ubv(v->c);
            glVertex3fv(v->p);
        }
        glEnd();
        aglSwapBuffers(c);
        n++;
        Microseconds(to);
    } while (to[1] - from[1] < 5000000);
    glFinish();                         /* before QuickDraw draws there */
    Microseconds(to);
    return n * 1000 / ((to[1] - from[1]) / 10000);
}

static void tenths(const char *what, u32 n, u32 triangles)
{
    add(what);
    add_n(n / 10);
    add(".");
    add_n(n % 10);
    add(" pictures a second");
    if (triangles) {
        add(", ");
        add_n(n * triangles / 10);
        add(" triangles");
    }
    say();
}

static void main(void)
{
    static const Rect at = { 60, 60, 60 + H, 60 + W };
    static const i32 want[] = { 4, 5, 12, 16, 0 };
    void *w, *f, *c;
    i32 v = 0;
    u32 i, a, b, d;
    u8 pixel[4] = { 1, 2, 3, 4 };

    InitGraf(globals.opaque + 202);
    InitFonts();
    InitWindows();
    InitCursor();
    w = NewCWindow(NULL, &at, (const u8 *)"\006GLTest", 1, 4, (void *)-1, 0, 0);
    SetPort(w);
    f = aglChoosePixelFormat(NULL, 0, want);
    c = f ? aglCreateContext(f, NULL) : NULL;
    if (!c || !aglSetDrawable(c, w) || !aglSetCurrentContext(c)) {
        add("No OpenGL context. Click to go.");
        say();
        click();
        ExitToShell();
    }
    for (i = 0; i < 3; i++) {
        add(glGetString(0x1f00 + i));
        say();
    }
    glGetIntegerv(0x0d33, &v);
    add("Largest texture: ");
    add_n(v);
    make();
    glGenTextures(2, texture);
    glBindTexture(0x0de1, texture[0]);
    glTexParameteri(0x0de1, 0x2801, 0x2703);
    v = gluBuild2DMipmaps(0x0de1, 4, 64, 64, 0x1908, 0x1401, texels);
    add("; mipmaps: ");
    add_n(v);
    glBindTexture(0x0de1, texture[1]);
    glTexParameteri(0x0de1, 0x2801, 0x2601);
    glTexImage2D(0x0de1, 0, 0x8057, 32, 32, 0, 0x80e1, 0x8366, texels16);
    list = glGenLists(1);
    arrays();
    glEnableClientState(0x8076);
    glNewList(list, 0x1300);
    glDrawElements(4, RINGS * SIDES * 6, 0x1403, corners);
    glEndList();
    glDisableClientState(0x8076);
    glClearColor(0.25f, 0.5f, 0.75f, 1);
    glClear(0x4100);
    glReadPixels(5, 5, 1, 1, 0x1908, 0x1401, pixel);
    add("; a pixel read: ");
    for (i = 0; i < 4; i++) {
        add_n(pixel[i]);
        add(" ");
    }
    say();
    add("Errors: ");
    add_n(glGetError());
    add(". Click to draw.");
    say();
    click();
    scene(50);
    aglSwapBuffers(c);
    click();
    HideCursor();
    a = rate(c, 0);
    b = rate(c, 1);
    d = rate(c, 4);
    v = one_by_one(c);
    InitCursor();
    EraseRect(&(Rect){ 0, 0, H, W });
    row = 20;
    tenths("The picture: ", a, 0);
    tenths("A lit donut: ", b, RINGS * SIDES * 2);
    tenths("Four: ", d, RINGS * SIDES * 8);
    tenths("2000 triangles, corner by corner: ", v, 2000);
    add("Errors: ");
    add_n(glGetError());
    add(". Click to go.");
    say();
    click();
    aglDestroyContext(c);
    ExitToShell();
}
HIDE const Vector main_vector = { (void *)main, 0 };
