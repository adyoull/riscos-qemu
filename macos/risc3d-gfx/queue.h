/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * The card, and the commands that wait to go to it: for each of our libraries
 */
#ifndef QUEUE_H
#define QUEUE_H

#include "mac.h"
#include "wire.h"

#define SHARED_IS 0x52334432            /* 'R3D2': this layout */
#define CONTEXTS 16
#define TEXTURES 3000

/* What programs that have us share: the commands not sent yet, and which
 * numbers are taken. In system memory, found by a word in the shared
 * memory's last page. */
typedef struct {
    u32 magic;
    u32 used;                           /* bytes, of the buffer at QUEUE */
    u8 *queue;
    void *current;                      /* RAVE's context that's in use */
    void *gl;                           /* and OpenGL's */
    u32 gl_used;                        /* bits: OpenGL's contexts */
    u8 context[CONTEXTS];
    u8 texture[TEXTURES + 1];
} Shared;

static volatile u32 *reg;
static u8 *mem;
static u32 mem_size, room;
static Shared *shared;

/* gcc calls these for large structures */
HIDE __attribute__((used)) void *memcpy(void *to, const void *from, unsigned long n)
{
    u8 *d = to;
    const u8 *s = from;

    while (n--) {
        *d++ = *s++;
    }
    return to;
}

HIDE __attribute__((used)) void *memset(void *to, int v, unsigned long n)
{
    u8 *d = to;

    while (n--) {
        *d++ = v;
    }
    return to;
}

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

/* The picture of R to the screen: OP is W_SHOW, or W_GLSHOW for context N, of
 * which only CLIP is seen. SHOWN is when the last one was. */
static void show(u32 op, u32 n, PixMap *pm, const Rect *r, const Rect *clip, u32 *shown)
{
    i32 row = pm->row & 0x3fff, x = LM_MOUSE->h, y = LM_MOUSE->v;
    int near = x > r->left - 32 && x < r->right + 32 && y > r->top - 32 && y < r->bottom + 32;
    int shield = near && *LM_CURSOR_SEEN;
    u32 now = *LM_TICKS, *p;

    /* Mac OS draws the pointer on the picture, and puts back what was under
       it. So it has to be off while the picture changes. While a program has
       it hidden, only a picture that nothing follows has to be waited for:
       it may be shown again after that. */
    if (shield) {
        ShieldCursor(r, 0);
    }
    p = put(op, 7);
    p[0] = (u32)pm->base + (clip->top - pm->bounds.top) * row + (clip->left - pm->bounds.left) * (pm->size / 8);
    p[1] = row;
    p[2] = pm->size;
    p[3] = op == W_GLSHOW ? n : 0;
    p[4] = op == W_GLSHOW ? clip->left - r->left | clip->top - r->top << 16 : 0;
    p[5] = clip->right - r->left;
    p[6] = clip->bottom - r->top;
    run();
    if (shield || (near && now - *shown > 10)) {
        (void)reg[W_WAIT / 4];
    }
    if (shield) {
        ShowCursor();
    }
    *shown = now;
}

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

/* Finds the card, and what programs share */
static int attach(void)
{
    u32 *last;

    if (!find_card()) {
        return 0;
    }
    mem_size = reg[W_SIZE / 4];
    room = reg[W_ROOM / 4];
    last = (u32 *)(mem + mem_size - 8);
    if (last[0] == SHARED_IS && last[1]) {
        shared = (Shared *)last[1];
    }
    if (!shared || shared->magic != SHARED_IS) {
        u32 i;

        shared = NewPtrSys(sizeof *shared);
        if (!shared) {
            return 0;
        }
        for (i = 0; i < sizeof *shared; i++) {
            ((u8 *)shared)[i] = 0;
        }
        shared->magic = SHARED_IS;
        shared->queue = mem + reg[W_BUFFER / 4];
        last[0] = SHARED_IS;
        last[1] = (u32)shared;
    }
    return 1;
}

#endif
