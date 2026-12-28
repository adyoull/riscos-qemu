/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * The few parts of Mac OS and of QuickDraw 3D RAVE that are used here,
 * written from Apple's documentation (Inside Macintosh; "QuickDraw 3D RAVE").
 */
#ifndef MAC_H
#define MAC_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;
typedef short i16;

#define HIDE __attribute__((visibility("hidden")))
#define NULL ((void *)0)

/* A function as Mac OS calls one: a transition vector. Our code finds its
 * own data, so it doesn't mind what's in the second word. */
typedef struct { void *code; void *toc; } Vector;
#define VECTOR(f) static const Vector v_##f = { (void *)f, 0 }

typedef struct { i16 top, left, bottom, right; } Rect;
typedef struct { i16 v, h; } Point;
typedef struct { u16 what; u16 message[2]; u32 when; Point where; u16 modifiers; } __attribute__((packed)) Event;
typedef struct {
    u8 *base;
    i16 row;                            /* bytes, and two flags at the top */
    Rect bounds;
    i16 version, pack;
    i32 pack_size, hres, vres;
    i16 type, size, components, component_size;
} __attribute__((packed)) PixMap;
typedef struct {
    i16 ref, id, type;
    void *itable;
    i16 res;
    void *search, *comp;
    i16 flags;
    PixMap **pixmap;
    i32 ref_con;
    void *next;
    Rect rect;
} __attribute__((packed)) GDevice;

HIDE void *NewPtrClear(i32 size);
HIDE void *NewPtrSys(i32 size);
HIDE void DisposePtr(void *p);
HIDE void DebugStr(const u8 *s);

HIDE void ShieldCursor(const Rect *r, u32 offset);
HIDE void ShowCursor(void);
/* Low memory */
#define LM_MOUSE        ((const volatile Point *)0x830)
#define LM_CURSOR_SEEN  ((const volatile u8 *)0x8cc)
#define LM_TICKS        ((const volatile u32 *)0x16a)

HIDE GDevice **GetMainDevice(void);
typedef struct {
    i16 device;
    PixMap **pixmap;
    i16 version;                        /* the top two bits: it's in colour */
    void *vars;
    i16 extra, pen;
    Rect rect;
    i16 **seen;                         /* a region: its size, a Rect, more if it isn't a rectangle */
} __attribute__((packed)) Port;

/* The Name Registry */
typedef struct { u32 opaque[4]; } RegEntry;
HIDE i16 RegistryEntryIterateCreate(void **cookie);
HIDE i16 RegistryEntryIterateDispose(void **cookie);
HIDE i16 RegistryEntryIterate(void **cookie, u32 op, RegEntry *e, u8 *done);
HIDE i16 RegistryPropertyGet(const RegEntry *e, const char *name, void *value, u32 *size);

/* RAVE */
typedef struct { i32 left, right, top, bottom; } QRect;
typedef struct { i32 type; GDevice **gd; } QDevice;
typedef struct { i32 width, height, row; const u8 *data; } QImage;
typedef struct { float x, y, z, w, r, g, b, a; } QGouraud;
typedef struct { float x, y, z, w, r, g, b, a, u, v, kd[3], ks[3]; } QTexVertex;
typedef struct { u32 flags, v[3]; } QIndexed;
typedef struct QContext QContext;
struct QContext {
    void *priv;
    i32 version;
    const Vector *m[35];                /* in the order of M_... */
};
enum {
    M_SETFLOAT, M_SETINT, M_SETPTR, M_GETFLOAT, M_GETINT, M_GETPTR, M_POINT, M_LINE, M_TRI, M_TEXTRI,
    M_VERTICES, M_TEXVERTICES, M_BITMAP, M_START, M_END, M_ABORT, M_FLUSH, M_SYNC, M_SUBMIT, M_TEXSUBMIT,
    M_MESH, M_TEXMESH, M_SETNOTICE, M_GETNOTICE, M_MULTI, M_DRAWBUF, M_DRAWBUF_END, M_ZBUF, M_ZBUF_END,
    M_CLEAR, M_CLEARZ, M_TEXFROM, M_BMFROM, M_BUSY, M_SWAP
};
enum { Q_OK, Q_ERROR, Q_NOMEM, Q_UNSUPPORTED, Q_OLD, Q_PARAM, Q_UNKNOWN };
HIDE i32 QARegisterEngine(const Vector *method);

#endif
