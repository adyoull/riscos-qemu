/*
 * RISC3D GFX: the 32-bit half of a display driver for Windows 95 and 98 in
 * QEMU. DirectDraw and Direct3D call it, and it passes the work to QEMU's
 * risc3d-gfx device with one OUT for each request: a whole buffer of
 * triangles, a copy or a fill, all done outside the emulated processor.
 *
 * Built with MinGW-w64's headers alone (Wine's ddrawi.h and d3dhal.h), and
 * loaded above 2 GB, where Windows 95 lets all programs see one copy.
 *
 * Copyright (C) 2026 Andrew Youll
 * SPDX-License-Identifier: MIT
 */
#include <windows.h>
#include <initguid.h>
#include <stddef.h>
#include <ddraw.h>
#include <ddrawi.h>
#include <d3dhal.h>
#include "rgfx.h"

/* ---- what Wine's headers leave out ---------------------------------------- */

typedef struct { LPDDRAWI_DIRECTDRAW_GBL dd; LPDDRAWI_DDRAWSURFACE_LCL surf; DWORD flags; HRESULT ret; } STATUS_DATA;
struct _DDHAL_GETBLTSTATUSDATA { STATUS_DATA s; };
struct _DDHAL_GETFLIPSTATUSDATA { STATUS_DATA s; };
struct _DDHAL_WAITFORVERTICALBLANKDATA { LPDDRAWI_DIRECTDRAW_GBL dd; DWORD flags, in_blank, event; HRESULT ret; };
struct _DDHAL_FLIPTOGDISURFACEDATA { LPDDRAWI_DIRECTDRAW_GBL dd; DWORD to_gdi, reserved; HRESULT ret; };
struct _DDHAL_SETCOLORKEYDATA { LPDDRAWI_DIRECTDRAW_GBL dd; LPDDRAWI_DDRAWSURFACE_LCL surf; DWORD flags; DDCOLORKEY key; HRESULT ret; };
struct _DDHAL_CREATESURFACEEXDATA { DWORD flags; LPDDRAWI_DIRECTDRAW_LCL dd; LPDDRAWI_DDRAWSURFACE_LCL surf; HRESULT ret; };
struct _DDHAL_DESTROYDDLOCALDATA { DWORD flags; LPDDRAWI_DIRECTDRAW_LCL dd; HRESULT ret; };
struct _DDHAL_GETDRIVERSTATEDATA { DWORD flags, context; DWORD *states; DWORD length; HRESULT ret; };
struct _D3DHAL_VALIDATETEXTURESTAGESTATEDATA { ULONG_PTR context; DWORD flags; ULONG_PTR reserved; DWORD passes; HRESULT ret; };
/* DirectX 6 and before */
struct _D3DHAL_TEXTURECREATEDATA { ULONG_PTR context; LPDDRAWI_DDRAWSURFACE_INT surf; DWORD handle; HRESULT ret; };
struct _D3DHAL_TEXTUREDESTROYDATA { ULONG_PTR context; DWORD handle; HRESULT ret; };
struct _D3DHAL_TEXTURESWAPDATA { ULONG_PTR context; DWORD handle1, handle2; HRESULT ret; };
struct _D3DHAL_TEXTUREGETSURFDATA { ULONG_PTR context; LPDDRAWI_DDRAWSURFACE_INT surf; DWORD handle; HRESULT ret; };
#define TEST_BLANK      0x80000006      /* WaitForVerticalBlank: only asks */
#define NO_CONTEXTS     0x201           /* ContextCreate's error */
/* A callback table's flags say which of its entries are 32-bit: one bit for
   each, in their order after the size and the flags. */
#define BIT(type, entry) (1u << (offsetof(type, entry) / 4 - 2))

/* ---- the shared block ------------------------------------------------------ */

#pragma pack(push, 1)
typedef struct {
    DWORD linear, far16, vram, vram_size, ready, modes;
    DDHALINFO info;
    DDHAL_DDCALLBACKS dd;
    DDHAL_DDSURFACECALLBACKS surf;
    DDHAL_DDPALETTECALLBACKS pal;
    VIDMEM heap;
    DDHALMODEINFO mode[RGFX_MAX_MODES];
} Shared;
#pragma pack(pop)

#define AT(what, is) _Static_assert(offsetof(Shared, what) == (is), #what)
AT(info, SH_INFO); AT(info.vmiData.fpPrimary, SH_INFO + IN_PRIMARY); AT(info.vmiData.dwDisplayWidth, SH_INFO + IN_WIDTH);
AT(info.vmiData.dwDisplayHeight, SH_INFO + IN_HEIGHT); AT(info.vmiData.lDisplayPitch, SH_INFO + IN_PITCH);
AT(info.vmiData.ddpfDisplay, SH_INFO + IN_FORMAT); AT(info.dwModeIndex, SH_INFO + IN_MODE);
AT(info.lpPDevice, SH_INFO + IN_PDEVICE); AT(info.hInstance, SH_INFO + IN_INSTANCE); AT(dd, SH_DD);
AT(dd.DestroyDriver, SH_DD + DD_DESTROY); AT(heap, SH_HEAP); AT(heap.fpStart, SH_HEAP + HP_START);
AT(heap.fpEnd, SH_HEAP + HP_END); AT(mode, SH_MODE); AT(mode[0].dwHeight, SH_MODE + MD_HEIGHT);
AT(mode[0].dwBPP, SH_MODE + MD_BPP); AT(mode[0].wFlags, SH_MODE + MD_FLAGS); AT(mode[0].dwRBitMask, SH_MODE + MD_MASKS);
_Static_assert(sizeof(DDHALMODEINFO) == MD_SIZE && sizeof(Shared) == SH_SIZE, "size");

static Shared *sh;
static HINSTANCE instance;
static DWORD said_hello;                /* the memory's address, once QEMU has it */
static BOOL dx7;                        /* DirectX 7 or later is asking */
static BOOL look;                       /* DirectX 6: palettes may have changed */

/* ---- no C library --------------------------------------------------------- */

void *memset(void *d, int c, size_t n)
{
    void *r = d;
    __asm__ volatile("rep stosb" : "+D"(d), "+c"(n) : "a"(c) : "memory");
    return r;
}

void *memcpy(void *d, const void *s, size_t n)
{
    void *r = d;
    __asm__ volatile("rep movsl; movl %3, %%ecx; rep movsb" : "+D"(d), "+S"(s), "+&c"((DWORD){ n / 4 }) : "r"(n & 3) : "memory");
    return r;
}

/* ---- QEMU ------------------------------------------------------------------ */

enum {
    Q_HELLO = 1, Q_SURFACE, Q_GONE, Q_ALL_GONE, Q_CONTEXT, Q_CONTEXT_GONE, Q_DRAW, Q_LOCK, Q_CHANGED,
    Q_FLIP, Q_FILL, Q_WINDOW, Q_COPY
};
#define DONE  1
#define TOUCH 2                         /* some of it is swapped out: read it and ask again */

typedef struct { DWORD op, a[15]; } Request;    /* a[13]: the answer, a[14]: DONE or TOUCH */

static inline void out16(WORD port, WORD v) { __asm__ volatile("outw %0, %1" : : "a"(v), "Nd"(port)); }
static inline void out8(WORD port, BYTE v) { __asm__ volatile("outb %0, %1" : : "a"(v), "Nd"(port)); }
static inline DWORD in32(WORD port) { DWORD v; __asm__ volatile("inl %1, %0" : "=a"(v) : "Nd"(port)); return v; }

static DWORD ask(Request *q)
{
    q->a[14] = 0;
    __asm__ volatile("outl %0, %1" : : "a"(q), "Nd"((WORD)RGFX_PORT) : "memory");
    return q->a[14];
}

static void touch(DWORD at, DWORD n)
{
    DWORD end = at + n;

    for (; n && at < end; at = (at & ~4095) + 4096) {
        (void)*(volatile BYTE *)at;
    }
}

static void hello(void)
{
    if (said_hello != sh->vram) {
        Request q = { Q_HELLO, { sh->vram, sh->vram_size } };

        ask(&q);
        said_hello = sh->vram;
    }
}

#ifdef DEBUG
static void say(const char *s, DWORD v)     /* to QEMU's -debugcon */
{
    int i;

    while (*s) {
        out8(0xE9, *s++);
    }
    for (i = 28; i >= 0; i -= 4) {
        out8(0xE9, "0123456789ABCDEF"[v >> i & 15]);
    }
    out8(0xE9, '\n');
}
#define TRACE(v) say(__func__, (DWORD)(v))
#else
#define say(s, v)
#define TRACE(v)
#endif

/* ---- surfaces -------------------------------------------------------------- */

static const DDPIXELFORMAT *format_of(LPDDRAWI_DDRAWSURFACE_LCL s)
{
    const DDPIXELFORMAT *f = &s->lpGbl->ddpfSurface;

    return s->dwFlags & DDRAWISURF_HASPIXELFORMAT && f->dwFlags ? f : &sh->info.vmiData.ddpfDisplay;
}

static void tell_surface(LPDDRAWI_DDRAWSURFACE_LCL s, DWORD handle, DWORD level)
{
    const DDPIXELFORMAT *f = format_of(s);
    LPDDRAWI_DDRAWSURFACE_GBL g = s->lpGbl;
    Request q = { Q_SURFACE, {
        handle, g->fpVidMem, g->wWidth | (DWORD)g->wHeight << 16, g->lPitch, s->ddsCaps.dwCaps, f->dwFlags,
        f->dwRGBBitCount, f->dwRBitMask, f->dwGBitMask, f->dwBBitMask, f->dwRGBAlphaBitMask, level,
        s->ddckCKSrcBlt.dwColorSpaceLowValue, !!(s->dwFlags & DDRAWISURF_HASCKEYSRCBLT)
    } };

    ask(&q);
}

/* The next smaller picture of a mipmap */
static LPDDRAWI_DDRAWSURFACE_LCL smaller(LPDDRAWI_DDRAWSURFACE_LCL s)
{
    LPATTACHLIST a;

    for (a = s->lpAttachList; a; a = a->lpLink) {
        LPDDRAWI_DDRAWSURFACE_LCL t = a->lpAttached;

        if (t && t->ddsCaps.dwCaps & DDSCAPS_MIPMAP && t->lpGbl->fpVidMem &&
            t->lpGbl->wWidth * t->lpGbl->wHeight < s->lpGbl->wWidth * s->lpGbl->wHeight) {
            return t;
        }
    }
    return NULL;
}

static void tell_all(LPDDRAWI_DDRAWSURFACE_LCL s, DWORD handle)
{
    DWORD level = 0;

    for (; s && level < 12; s = smaller(s)) {
        tell_surface(s, handle, level++);
    }
}

/*
 * A surface has been made, or (with no memory) is about to go. There's one
 * call for a whole flipping chain, and for a picture with its depth buffer,
 * so what's attached is looked through too.
 */
#define CHAIN 16
static DWORD WINAPI create_surface_ex(LPDDHAL_CREATESURFACEEXDATA d)
{
    LPDDRAWI_DDRAWSURFACE_LCL chain[CHAIN];
    LPATTACHLIST a;
    int n = 0, i, k;

    TRACE(d->surf);
    d->ret = DD_OK;
    if (!d->surf || !d->surf->lpSurfMore || !d->surf->lpGbl) {
        return DDHAL_DRIVER_HANDLED;
    }
    hello();
    if (d->surf->ddsCaps.dwCaps & DDSCAPS_EXECUTEBUFFER) {
        return DDHAL_DRIVER_HANDLED;
    }
    if (!d->surf->lpGbl->fpVidMem) {
        Request q = { Q_GONE, { d->surf->lpSurfMore->dwSurfaceHandle } };

        ask(&q);
        return DDHAL_DRIVER_HANDLED;
    }
    chain[n++] = d->surf;
    for (i = 0; i < n; i++) {
        LPDDRAWI_DDRAWSURFACE_LCL s = chain[i];

        if (s->lpSurfMore && s->lpSurfMore->dwSurfaceHandle && s->lpGbl->fpVidMem) {
            tell_all(s, s->lpSurfMore->dwSurfaceHandle);
        }
        for (a = s->lpAttachList; a && n < CHAIN; a = a->lpLink) {
            if (a->lpAttached && !(a->lpAttached->ddsCaps.dwCaps & DDSCAPS_MIPMAP)) {
                for (k = 0; k < n && chain[k] != a->lpAttached; k++) {
                }
                if (k == n) {
                    chain[n++] = a->lpAttached;
                }
            }
        }
    }
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI destroy_dd_local(LPDDHAL_DESTROYDDLOCALDATA d)
{
    Request q = { Q_ALL_GONE };

    TRACE(0);
    if (said_hello) {
        ask(&q);
    }
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

/* ---- DirectX 6 ------------------------------------------------------------- */

/*
 * Before DirectX 7 surfaces have no handles: a driver makes its own, for the
 * textures it's told of, and isn't told of what's drawn on until it's drawn
 * on. A flip there exchanges two surfaces' memory, so what's drawn on goes by
 * its address, and a texture by its surface, which keeps its number.
 */
#define FIRST   0x8000
#define TARGETS 64                      /* the first are for what's drawn on, */
#define OLDS    4000                    /* the rest for textures */
#define CTXS    17                      /* QEMU's contexts, from 1 */
static struct {
    LPDDRAWI_DDRAWSURFACE_INT surf;     /* a texture's */
    DWORD uses;                         /* as a texture */
    DWORD at;                           /* the address QEMU knows, or 0 */
    DWORD stamp;                        /* its palette's contents */
    LPDDRAWI_DDRAWPALETTE_GBL pal;
} old[OLDS];
static struct { LPDDRAWI_DDRAWSURFACE_LCL s, z; DWORD hs, hz; } target[CTXS];

static int old_number(DWORD handle)
{
    return handle >= FIRST && handle < FIRST + OLDS && old[handle - FIRST].uses ? (int)(handle - FIRST) : -1;
}

static int old_free(void)
{
    static int last = TARGETS;
    int n;

    for (n = TARGETS; n < OLDS; n++) {
        last = last + 1 < OLDS ? last + 1 : TARGETS;
        if (!old[last].uses) {
            return last;
        }
    }
    return -1;
}

/* A texture's number, or -1 */
static int old_find(LPDDRAWI_DDRAWSURFACE_LCL s)
{
    DWORD i = s->dwReserved1;

    return i < OLDS && old[i].uses && old[i].surf->lpLcl == s ? (int)i : -1;
}

static void old_gone(int i)
{
    Request q = { Q_GONE, { FIRST + i } };

    if (old[i].at) {
        ask(&q);
    }
    old[i].at = 0;
    old[i].pal = NULL;
}

static void old_tell(int i)
{
    LPDDRAWI_DDRAWSURFACE_LCL s = old[i].surf->lpLcl;

    if (old[i].at != s->lpGbl->fpVidMem) {
        old_gone(i);
        old[i].at = s->lpGbl->fpVidMem;
        if (old[i].at) {
            tell_all(s, FIRST + i);
        }
    }
}

static DWORD old_target(LPDDRAWI_DDRAWSURFACE_LCL s)
{
    DWORD at = s ? s->lpGbl->fpVidMem : 0;
    int i, k = -1;

    if (!at) {
        return 0;
    }
    i = old_find(s);
    if (i >= 0 && old[i].at == at) {
        return FIRST + i;               /* a texture, too */
    }
    for (i = 0; i < TARGETS; i++) {
        if (old[i].at == at) {
            return FIRST + i;
        }
        k = old[i].at ? k : i;
    }
    if (k < 0) {
        return 0;
    }
    i = k;
    old[i].at = at;
    tell_surface(s, FIRST + i, 0);
    return FIRST + i;
}

/* The display is Windows' again: none of its memory is what's drawn on */
static void old_targets_gone(void)
{
    int i;

    for (i = 0; i < TARGETS; i++) {
        old_gone(i);
    }
    for (i = 0; i < CTXS; i++) {
        target[i].hs = target[i].hz = ~0;
    }
}

static void commands(DWORD context, void *cmd, DWORD size)
{
    Request q = { Q_DRAW, { context, (DWORD)cmd, size } };

    ask(&q);
}

/* What's changed since the last drawing */
static void old_look(DWORD context)
{
    static struct { DWORD op, handle, to; } way;
    static struct { DWORD op, pal, flags, surf, op2, pal2; WORD first, n; DWORD c[256]; } p;
    DWORD hs, hz;
    int i;

    if (look) {
        look = FALSE;
        for (i = TARGETS; i < OLDS; i++) {
            LPDDRAWI_DDRAWPALETTE_GBL g;

            if (!old[i].uses) {
                continue;
            }
            old_tell(i);
            if (!old[i].at || !old[i].surf->lpLcl->lpDDPalette) {
                continue;
            }
            g = old[i].surf->lpLcl->lpDDPalette->lpLcl->lpGbl;
            if (g != old[i].pal || g->dwContentsStamp != old[i].stamp) {
                old[i].pal = g;
                old[i].stamp = g->dwContentsStamp;
                p.op = 30 | 1 << 16;    /* D3DDP2OP_SETPALETTE, and _UPDATEPALETTE */
                p.op2 = 31 | 1 << 16;
                p.pal = p.pal2 = 1 + i;
                p.flags = g->dwFlags;
                p.surf = FIRST + i;
                p.first = 0;
                p.n = 256;
                memcpy(p.c, g->lpColorTable, sizeof p.c);
                commands(context, &p, sizeof p);
            }
        }
    }
    if (context < CTXS && target[context].s) {
        hs = old_target(target[context].s);
        hz = old_target(target[context].z);
        if (hs != target[context].hs || hz != target[context].hz) {
            way.op = 41 | 1 << 16;      /* D3DDP2OP_SETRENDERTARGET */
            way.handle = target[context].hs = hs;
            way.to = target[context].hz = hz;
            commands(context, &way, sizeof way);
        }
    }
}

static DWORD WINAPI destroy_surface(LPDDHAL_DESTROYSURFACEDATA d)
{
    DWORD at = d->lpDDSurface->lpGbl->fpVidMem;
    int i;

    TRACE(at);
    if (!dx7 && at) {
        i = old_find(d->lpDDSurface);
        if (i >= 0) {
            old_gone(i);
        }
        for (i = 0; i < TARGETS; i++) {
            if (old[i].at == at) {
                old_gone(i);
            }
        }
        for (i = 0; i < CTXS; i++) {
            if (target[i].z == d->lpDDSurface) {
                target[i].z = NULL;
            }
            if (target[i].s == d->lpDDSurface) {
                target[i].s = NULL;
            }
        }
        look = TRUE;
    }
    return DDHAL_DRIVER_NOTHANDLED;
}

static DWORD WINAPI texture_create(LPD3DHAL_TEXTURECREATEDATA d)
{
    int i;

    TRACE(d->surf);
    hello();
    d->ret = DDERR_OUTOFMEMORY;
    i = old_find(d->surf->lpLcl);
    if (i < 0) {
        i = old_free();
    }
    if (i >= 0) {
        d->surf->lpLcl->dwReserved1 = i;
        old[i].surf = d->surf;
        old[i].uses++;
        old_tell(i);
        d->handle = FIRST + i;
        d->ret = DD_OK;
        look = TRUE;
    }
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI texture_destroy(LPD3DHAL_TEXTUREDESTROYDATA d)
{
    int i = old_number(d->handle);

    TRACE(d->handle);
    if (i >= 0 && !--old[i].uses) {
        old_gone(i);
        old[i].surf = NULL;
    }
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI texture_swap(LPD3DHAL_TEXTURESWAPDATA d)
{
    int i = old_number(d->handle1), k = old_number(d->handle2);

    TRACE(d->handle1);
    if (i >= 0 && k >= 0) {
        LPDDRAWI_DDRAWSURFACE_INT t = old[i].surf;

        old_gone(i);
        old_gone(k);
        old[i].surf = old[k].surf;
        old[k].surf = t;
        old[i].surf->lpLcl->dwReserved1 = i;
        old[k].surf->lpLcl->dwReserved1 = k;
        old_tell(i);
        old_tell(k);
        look = TRUE;
    }
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI texture_get_surf(LPD3DHAL_TEXTUREGETSURFDATA d)
{
    int i = old_number(d->handle);

    d->surf = i >= 0 ? old[i].surf : NULL;
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI scene_capture(LPD3DHAL_SCENECAPTUREDATA d)
{
    look = TRUE;
    d->ddrval = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI set_render_target(LPD3DHAL_SETRENDERTARGETDATA d)
{
    TRACE(d->lpDDS);
    if (!dx7 && d->dwhContext < CTXS) {
        target[d->dwhContext].s = ((LPDDRAWI_DDRAWSURFACE_INT)d->lpDDS)->lpLcl;
        target[d->dwhContext].z = d->lpDDSZ ? ((LPDDRAWI_DDRAWSURFACE_INT)d->lpDDSZ)->lpLcl : NULL;
    }
    d->ddrval = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

/* ---- */

static DWORD WINAPI set_color_key(LPDDHAL_SETCOLORKEYDATA d)
{
    LPDDRAWI_DDRAWSURFACE_LCL s = d->surf;

    TRACE(d->flags);
    if (dx7 && d->flags & DDCKEY_SRCBLT && said_hello && s->lpSurfMore && s->lpSurfMore->dwSurfaceHandle &&
        s->lpGbl->fpVidMem) {
        s->ddckCKSrcBlt = d->key;
        s->dwFlags |= DDRAWISURF_HASCKEYSRCBLT;
        tell_all(s, s->lpSurfMore->dwSurfaceHandle);
    } else if (!dx7 && d->flags & DDCKEY_SRCBLT) {
        int i;

        s->ddckCKSrcBlt = d->key;
        s->dwFlags |= DDRAWISURF_HASCKEYSRCBLT;
        i = old_find(s);
        if (i >= 0 && old[i].at) {
            tell_all(s, FIRST + i);
        }
    }
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

/* Anything but these formats is refused */
static BOOL known_format(const DDPIXELFORMAT *f)
{
    DWORD bits = f->dwRGBBitCount;

    if (f->dwFlags & (DDPF_FOURCC | DDPF_STENCILBUFFER | DDPF_BUMPDUDV | DDPF_BUMPLUMINANCE)) {
        return FALSE;
    }
    if (f->dwFlags & DDPF_ZBUFFER) {
        return bits == 16 || bits == 32;
    }
    if (f->dwFlags & (DDPF_PALETTEINDEXED1 | DDPF_PALETTEINDEXED2 | DDPF_PALETTEINDEXED4 | DDPF_PALETTEINDEXEDTO8)) {
        return FALSE;
    }
    return bits == 8 || bits == 16 || bits == 24 || bits == 32;
}

static DWORD WINAPI can_create_surface(LPDDHAL_CANCREATESURFACEDATA d)
{
    TRACE(d->lpDDSurfaceDesc->ddsCaps.dwCaps);
    d->ddRVal = !d->bIsDifferentPixelFormat || known_format(&d->lpDDSurfaceDesc->ddpfPixelFormat) ?
                DD_OK : DDERR_INVALIDPIXELFORMAT;
    return DDHAL_DRIVER_HANDLED;
}

/*
 * A lock of all of a picture the GPU has newer gives an address in QEMU's
 * window (see d3d.c there): only what's read or written of it is moved.
 */
static DWORD WINAPI lock(LPDDHAL_LOCKDATA d)
{
    DWORD at = d->lpDDSurface->lpGbl->fpVidMem;

    TRACE(at);
    if (said_hello && at) {
        Request q = { d->bHasRect ? Q_LOCK : Q_WINDOW, {
            at, !!d->bHasRect, d->rArea.left, d->rArea.top, d->rArea.right, d->rArea.bottom
        } };

        ask(&q);
        if (!d->bHasRect && q.a[13]) {
            d->lpSurfData = (void *)q.a[13];
            d->ddRVal = DD_OK;
            return DDHAL_DRIVER_HANDLED;
        }
    }
    return DDHAL_DRIVER_NOTHANDLED;     /* the address is the surface's own */
}

static DWORD WINAPI unlock(LPDDHAL_UNLOCKDATA d)
{
    Request q = { Q_CHANGED, { d->lpDDSurface->lpGbl->fpVidMem, 0 } };

    TRACE(q.a[0]);
    if (said_hello && q.a[0]) {
        ask(&q);
    }
    return DDHAL_DRIVER_NOTHANDLED;
}

/* ---- copies and fills ------------------------------------------------------ */

#define B_FILL    1
#define B_KEYED   2
#define B_MIRROR  4                     /* left to right */
#define B_FLIPPED 8                     /* top to bottom */

static DWORD pack(LONG x, LONG y)
{
    return (x & 0xffff) | (DWORD)y << 16;
}

static BOOL turned(LONG *a, LONG *b)    /* puts them in order */
{
    LONG t = *a;

    if (t <= *b) {
        return FALSE;
    }
    *a = *b;
    *b = t;
    return TRUE;
}

static DWORD WINAPI blt(LPDDHAL_BLTDATA d)
{
    LPDDRAWI_DDRAWSURFACE_LCL dst = d->lpDDDestSurface, src = d->lpDDSrcSurface;
    const DDPIXELFORMAT *f = format_of(dst);
    RECTL to = d->IsClipped ? d->rOrigDest : d->rDest, from = d->IsClipped ? d->rOrigSrc : d->rSrc;
    DWORD flags = d->dwFlags, tries, i;
    Request q = { Q_COPY, { dst->lpGbl->fpVidMem, dst->lpGbl->lPitch } };

    TRACE(flags);
    hello();
    q.a[10] = f->dwRGBBitCount / 8;
    if (flags & (DDBLT_COLORFILL | DDBLT_DEPTHFILL)) {
        q.a[8] = B_FILL;
        q.a[9] = d->bltFX.dwFillColor;  /* (the same place as the depth) */
    } else if (flags & DDBLT_ROP && d->bltFX.dwROP == SRCCOPY && src) {
        if (flags & DDBLT_KEYSRCOVERRIDE) {
            q.a[8] |= B_KEYED;
            q.a[9] = d->bltFX.ddckSrcColorkey.dwColorSpaceLowValue;
        } else if (flags & (DDBLT_KEYDESTOVERRIDE | DDBLT_KEYDEST)) {
            return DDHAL_DRIVER_NOTHANDLED;
        }
        if (flags & DDBLT_DDFX) {
            if (d->bltFX.dwDDFX & ~(DDBLTFX_MIRRORLEFTRIGHT | DDBLTFX_MIRRORUPDOWN | DDBLTFX_NOTEARING |
                                    DDBLTFX_ARITHSTRETCHY)) {
                return DDHAL_DRIVER_NOTHANDLED;
            }
            q.a[8] |= (d->bltFX.dwDDFX & DDBLTFX_MIRRORLEFTRIGHT ? B_MIRROR : 0) |
                      (d->bltFX.dwDDFX & DDBLTFX_MIRRORUPDOWN ? B_FLIPPED : 0);
        }
        q.a[8] ^= turned(&from.left, &from.right) != turned(&to.left, &to.right) ? B_MIRROR : 0;
        q.a[8] ^= turned(&from.top, &from.bottom) != turned(&to.top, &to.bottom) ? B_FLIPPED : 0;
        q.a[4] = src->lpGbl->fpVidMem;
        q.a[5] = src->lpGbl->lPitch;
        q.a[6] = pack(from.left, from.top);
        q.a[7] = pack(from.right, from.bottom);
        if (format_of(src)->dwRGBBitCount != f->dwRGBBitCount || format_of(src)->dwGBitMask != f->dwGBitMask) {
            return DDHAL_DRIVER_NOTHANDLED;
        }
    } else {
        say(" unknown ", d->bltFX.dwROP);
        return DDHAL_DRIVER_NOTHANDLED; /* DirectDraw does it itself */
    }
    q.a[2] = pack(to.left, to.top);
    q.a[3] = pack(to.right, to.bottom);
    for (i = 0; i < (d->IsClipped ? d->dwRectCnt : 1); i++) {
        LONG top = to.top, bottom = to.bottom;

        if (d->IsClipped) {             /* the parts of it that show */
            const RECT *c = &((const RECT *)d->prDestRects)[i];

            q.a[11] = pack(c->left, c->top);
            q.a[12] = pack(c->right, c->bottom);
            top = max(top, c->top);
            bottom = min(bottom, c->bottom);
        }
        for (tries = 0; ask(&q) == TOUCH && tries < 8; tries++) {
            if (top >= 0 && top < bottom) {
                touch(q.a[0] + top * q.a[1], (bottom - top) * q.a[1]);
            }
            if (!(q.a[8] & B_FILL)) {
                touch(q.a[4] + from.top * q.a[5], (from.bottom - from.top) * q.a[5]);
            }
        }
        if (!q.a[13]) {
            say(" not done ", flags);
            return DDHAL_DRIVER_NOTHANDLED;
        }
    }
    d->ddRVal = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI get_blt_status(LPDDHAL_GETBLTSTATUSDATA d)
{
    d->s.ret = DD_OK;                   /* always finished */
    return DDHAL_DRIVER_HANDLED;
}

/* ---- the display ----------------------------------------------------------- */

#define FRAME 16667                     /* microseconds */
static DWORD last_flip;

static void show(DWORD offset)
{
    DWORD bytes = sh->info.vmiData.ddpfDisplay.dwRGBBitCount / 8, pitch = sh->info.vmiData.lDisplayPitch;
    Request q = { Q_FLIP, { offset } };

    if (bytes && pitch) {
        out16(0x1CE, 8);                /* the Bochs display's X and Y offsets */
        out16(0x1CF, offset % pitch / bytes);
        out16(0x1CE, 9);
        out16(0x1CF, offset / pitch);
    }
    if (said_hello) {
        ask(&q);
    }
}

static BOOL too_soon(void)
{
    return in32(RGFX_CLOCK) - last_flip < FRAME;
}

static DWORD WINAPI flip(LPDDHAL_FLIPDATA d)
{
    TRACE(d->lpSurfTarg->lpGbl->fpVidMem);
    look = TRUE;
    if (!(d->dwFlags & 0x8) && too_soon()) {    /* (8: don't wait for the display) */
        d->ddRVal = DDERR_WASSTILLDRAWING;
        return DDHAL_DRIVER_HANDLED;
    }
    last_flip = in32(RGFX_CLOCK);
    show(d->lpSurfTarg->lpGbl->fpVidMem - sh->vram);
    d->ddRVal = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI get_flip_status(LPDDHAL_GETFLIPSTATUSDATA d)
{
    d->s.ret = d->s.flags == DDGFS_CANFLIP && too_soon() ? DDERR_WASSTILLDRAWING : DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

/* The display's blank period: the last tenth of each sixtieth of a second */
static DWORD WINAPI wait_for_vertical_blank(LPDDHAL_WAITFORVERTICALBLANKDATA d)
{
#define IN_BLANK (in32(RGFX_CLOCK) % FRAME >= FRAME * 9 / 10)
    d->ret = DD_OK;
    if (d->flags == TEST_BLANK) {
        d->in_blank = IN_BLANK;
    } else if (d->flags & (DDWAITVB_BLOCKBEGIN | DDWAITVB_BLOCKEND)) {
        while (IN_BLANK) {
        }
        while (d->flags & DDWAITVB_BLOCKBEGIN && !IN_BLANK) {
        }
    } else {
        d->ret = DDERR_UNSUPPORTED;
    }
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI set_exclusive_mode(LPDDHAL_SETEXCLUSIVEMODEDATA d)
{
    TRACE(d->dwEnterExcl);
    if (!d->dwEnterExcl) {
        old_targets_gone();
        show(0);                        /* back to Windows' own picture */
    }
    d->ddRVal = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI flip_to_gdi_surface(LPDDHAL_FLIPTOGDISURFACEDATA d)
{
    TRACE(d->to_gdi);
    if (d->to_gdi) {
        old_targets_gone();
        show(0);
    }
    d->ret = DD_OK;
    return DDHAL_DRIVER_NOTHANDLED;     /* DirectDraw has its own part to do */
}

/* ---- Direct3D -------------------------------------------------------------- */

static DWORD handle_of(LPDDRAWI_DDRAWSURFACE_LCL s)
{
    return s && s->lpSurfMore ? s->lpSurfMore->dwSurfaceHandle : 0;
}

static DWORD WINAPI context_create(LPD3DHAL_CONTEXTCREATEDATA d)
{
    Request q = { Q_CONTEXT, { dx7 ? handle_of(d->lpDDSLcl) : 0, dx7 ? handle_of(d->lpDDSZLcl) : 0 } };
    LPDDRAWI_DDRAWSURFACE_LCL s = NULL, z = NULL;

    hello();
    if (!dx7) {
        s = d->lpDDS ? ((LPDDRAWI_DDRAWSURFACE_INT)d->lpDDS)->lpLcl : NULL;
        z = d->lpDDSZ ? ((LPDDRAWI_DDRAWSURFACE_INT)d->lpDDSZ)->lpLcl : NULL;
        q.a[0] = old_target(s);
        q.a[1] = old_target(z);
    }
    TRACE(q.a[0]);
    ask(&q);
    d->dwhContext = q.a[13];
    if (!dx7 && q.a[13] < CTXS) {
        target[q.a[13]].s = s;
        target[q.a[13]].z = z;
        target[q.a[13]].hs = q.a[0];
        target[q.a[13]].hz = q.a[1];
        look = TRUE;
    }
    d->ddrval = q.a[13] ? DD_OK : NO_CONTEXTS;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI context_destroy(LPD3DHAL_CONTEXTDESTROYDATA d)
{
    Request q = { Q_CONTEXT_GONE, { d->dwhContext } };

    TRACE(q.a[0]);
    if (d->dwhContext < CTXS) {
        target[d->dwhContext].s = target[d->dwhContext].z = NULL;
    }
    ask(&q);
    d->ddrval = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI context_destroy_all(LPD3DHAL_CONTEXTDESTROYALLDATA d)
{
    d->ddrval = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD vertex_size(DWORD fvf)
{
    static const BYTE position[8] = { 0, 12, 16, 16, 20, 24, 28, 32 };
    static const BYTE coords[4] = { 8, 12, 16, 4 };
    DWORD n = position[fvf >> 1 & 7], i;

    n += (fvf & D3DFVF_NORMAL ? 12 : 0) + (fvf & D3DFVF_RESERVED1 ? 4 : 0) + (fvf & D3DFVF_DIFFUSE ? 4 : 0) +
         (fvf & D3DFVF_SPECULAR ? 4 : 0);
    for (i = 0; i < (fvf >> 8 & 15); i++) {
        n += coords[fvf >> (16 + i * 2) & 3];
    }
    return n;
}

static DWORD WINAPI draw_primitives2(LPD3DHAL_DRAWPRIMITIVES2DATA d)
{
    DWORD at = 0, size = d->dwVertexType ? vertex_size(d->dwVertexType) : 0, tries;
    Request q = { Q_DRAW, {
        d->dwhContext, d->lpDDCommands->lpGbl->fpVidMem + d->dwCommandOffset, d->dwCommandLength, 0,
        d->dwVertexLength, 0, d->dwVertexType, (DWORD)d->lpdwRStates
    } };

    TRACE(d->dwCommandLength);
    if (!dx7) {
        old_look(d->dwhContext);
    }
    if (!size) {
        size = d->dwVertexSize;
    }
    if (d->dwFlags & D3DHALDP2_USERMEMVERTICES) {
        at = (DWORD)d->lpVertices;
    } else if (d->lpDDVertex) {
        at = d->lpDDVertex->lpGbl->fpVidMem;
    }
    if (at) {
        q.a[3] = at + d->dwVertexOffset;
    }
    q.a[5] = size;
    for (tries = 0; ask(&q) == TOUCH && tries < 8; tries++) {
        touch(q.a[1], q.a[2]);
        touch(q.a[3], q.a[4] * size);
    }
    d->ddrval = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI validate_texture_stage_state(LPD3DHAL_VALIDATETEXTURESTAGESTATEDATA d)
{
    d->passes = 1;
    d->ret = DD_OK;
    return DDHAL_DRIVER_HANDLED;
}

static DWORD WINAPI get_driver_state(LPDDHAL_GETDRIVERSTATEDATA d)
{
    d->ret = DDERR_UNSUPPORTED;
    return DDHAL_DRIVER_HANDLED;
}

/* What QEMU's drawing thread can do (d3d-gl.c) */
#define COMPARE (D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL | D3DPCMPCAPS_LESSEQUAL | \
                 D3DPCMPCAPS_GREATER | D3DPCMPCAPS_NOTEQUAL | D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS)
#define BLEND   (D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE | D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR | \
                 D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA | D3DPBLENDCAPS_DESTCOLOR | \
                 D3DPBLENDCAPS_INVDESTCOLOR | D3DPBLENDCAPS_DESTALPHA | D3DPBLENDCAPS_INVDESTALPHA | \
                 D3DPBLENDCAPS_SRCALPHASAT | D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA)
#define PRIMITIVES { \
    .dwSize = sizeof(D3DPRIMCAPS), \
    .dwMiscCaps = D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW, \
    .dwRasterCaps = D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX | \
                    D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_ZBIAS | \
                    D3DPRASTERCAPS_MIPMAPLODBIAS | D3DPRASTERCAPS_SUBPIXEL, \
    .dwZCmpCaps = COMPARE, .dwAlphaCmpCaps = COMPARE, .dwSrcBlendCaps = BLEND, .dwDestBlendCaps = BLEND, \
    .dwShadeCaps = D3DPSHADECAPS_COLORFLATRGB | D3DPSHADECAPS_COLORGOURAUDRGB | \
                   D3DPSHADECAPS_SPECULARFLATRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB | \
                   D3DPSHADECAPS_ALPHAFLATBLEND | D3DPSHADECAPS_ALPHAGOURAUDBLEND | \
                   D3DPSHADECAPS_FOGFLAT | D3DPSHADECAPS_FOGGOURAUD, \
    .dwTextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_POW2 | D3DPTEXTURECAPS_ALPHA | \
                     D3DPTEXTURECAPS_TRANSPARENCY | D3DPTEXTURECAPS_ALPHAPALETTE, \
    .dwTextureFilterCaps = D3DPTFILTERCAPS_NEAREST | D3DPTFILTERCAPS_LINEAR | D3DPTFILTERCAPS_MIPNEAREST | \
                           D3DPTFILTERCAPS_MIPLINEAR | D3DPTFILTERCAPS_LINEARMIPNEAREST | \
                           D3DPTFILTERCAPS_LINEARMIPLINEAR | D3DPTFILTERCAPS_MINFPOINT | \
                           D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR | \
                           D3DPTFILTERCAPS_MAGFPOINT | D3DPTFILTERCAPS_MAGFLINEAR, \
    .dwTextureBlendCaps = D3DPTBLENDCAPS_DECAL | D3DPTBLENDCAPS_MODULATE | D3DPTBLENDCAPS_DECALALPHA | \
                          D3DPTBLENDCAPS_MODULATEALPHA | D3DPTBLENDCAPS_COPY | D3DPTBLENDCAPS_ADD, \
    .dwTextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP | \
                            D3DPTADDRESSCAPS_INDEPENDENTUV, \
}
#define RGB16(name, a, r, g, b) { \
    .dwSize = sizeof(DDSURFACEDESC), .dwFlags = DDSD_CAPS | DDSD_PIXELFORMAT, .ddsCaps.dwCaps = DDSCAPS_TEXTURE, \
    .ddpfPixelFormat = { sizeof(DDPIXELFORMAT), DDPF_RGB | (a ? DDPF_ALPHAPIXELS : 0), 0, { 16 }, { r }, { g }, \
                         { b }, { a } } }
#define RGB32(a) { \
    .dwSize = sizeof(DDSURFACEDESC), .dwFlags = DDSD_CAPS | DDSD_PIXELFORMAT, .ddsCaps.dwCaps = DDSCAPS_TEXTURE, \
    .ddpfPixelFormat = { sizeof(DDPIXELFORMAT), DDPF_RGB | (a ? DDPF_ALPHAPIXELS : 0), 0, { 32 }, { 0xff0000 }, \
                         { 0xff00 }, { 0xff }, { a } } }

static DDSURFACEDESC textures[] = {
    RGB16("565", 0, 0xf800, 0x07e0, 0x001f), RGB16("1555", 0x8000, 0x7c00, 0x03e0, 0x001f),
    RGB16("4444", 0xf000, 0x0f00, 0x00f0, 0x000f), RGB16("555", 0, 0x7c00, 0x03e0, 0x001f),
    RGB32(0xff000000), RGB32(0),
    { .dwSize = sizeof(DDSURFACEDESC), .dwFlags = DDSD_CAPS | DDSD_PIXELFORMAT, .ddsCaps.dwCaps = DDSCAPS_TEXTURE,
      .ddpfPixelFormat = { sizeof(DDPIXELFORMAT), DDPF_RGB | DDPF_PALETTEINDEXED8, 0, { 8 } } },
};

static D3DHAL_GLOBALDRIVERDATA d3d_global = {
    .dwSize = sizeof(D3DHAL_GLOBALDRIVERDATA),
    .hwCaps = {
        .dwSize = sizeof(D3DDEVICEDESC),
        .dwFlags = D3DDD_COLORMODEL | D3DDD_DEVCAPS | D3DDD_LINECAPS | D3DDD_TRICAPS | D3DDD_DEVICERENDERBITDEPTH |
                   D3DDD_DEVICEZBUFFERBITDEPTH | D3DDD_BCLIPPING,
        .dcmColorModel = D3DCOLOR_RGB,
        .dwDevCaps = D3DDEVCAPS_FLOATTLVERTEX | D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
                     D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX | D3DDEVCAPS_CANRENDERAFTERFLIP |
                     D3DDEVCAPS_DRAWPRIMITIVES2 | D3DDEVCAPS_DRAWPRIMITIVES2EX,
        .dtcTransformCaps = { sizeof(D3DTRANSFORMCAPS), 0 },
        .bClipping = TRUE,
        .dlcLightingCaps = { sizeof(D3DLIGHTINGCAPS), 0, 0, 0 },
        .dpcLineCaps = PRIMITIVES, .dpcTriCaps = PRIMITIVES,
        .dwDeviceRenderBitDepth = DDBD_16 | DDBD_32, .dwDeviceZBufferBitDepth = DDBD_16 | DDBD_32,
    },
    .dwNumTextureFormats = sizeof textures / sizeof *textures, .lpTextureFormats = textures,
};

static D3DHAL_CALLBACKS d3d_callbacks = {
    .dwSize = sizeof(D3DHAL_CALLBACKS),
    .ContextCreate = context_create, .ContextDestroy = context_destroy, .ContextDestroyAll = context_destroy_all,
    .SceneCapture = scene_capture, .TextureCreate = texture_create, .TextureDestroy = texture_destroy,
    .TextureSwap = texture_swap, .TextureGetSurf = texture_get_surf,
};

static const D3DHAL_CALLBACKS2 d3d_callbacks2 = {
    sizeof(D3DHAL_CALLBACKS2), BIT(D3DHAL_CALLBACKS2, SetRenderTarget), .SetRenderTarget = set_render_target,
};

static const D3DHAL_CALLBACKS3 d3d_callbacks3 = {
    sizeof(D3DHAL_CALLBACKS3),
    BIT(D3DHAL_CALLBACKS3, ValidateTextureStageState) | BIT(D3DHAL_CALLBACKS3, DrawPrimitives2),
    .ValidateTextureStageState = validate_texture_stage_state, .DrawPrimitives2 = draw_primitives2,
};

static const DDHAL_DDMISCELLANEOUS2CALLBACKS misc2 = {
    sizeof(DDHAL_DDMISCELLANEOUS2CALLBACKS),
    BIT(DDHAL_DDMISCELLANEOUS2CALLBACKS, CreateSurfaceEx) | BIT(DDHAL_DDMISCELLANEOUS2CALLBACKS, GetDriverState) |
    BIT(DDHAL_DDMISCELLANEOUS2CALLBACKS, DestroyDDLocal),
    .CreateSurfaceEx = create_surface_ex, .GetDriverState = get_driver_state, .DestroyDDLocal = destroy_dd_local,
};

static const D3DHAL_D3DEXTENDEDCAPS more_caps = {
    .dwSize = sizeof(D3DHAL_D3DEXTENDEDCAPS),
    .dwMinTextureWidth = 1, .dwMinTextureHeight = 1, .dwMaxTextureWidth = 2048, .dwMaxTextureHeight = 2048,
    .dwMaxTextureRepeat = 2048, .dwMaxTextureAspectRatio = 2048,
    .dvGuardBandLeft = -4096, .dvGuardBandTop = -4096, .dvGuardBandRight = 4096, .dvGuardBandBottom = 4096,
    .dwFVFCaps = 2,                     /* pairs of texture coordinates */
    .dwTextureOpCaps = D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
                       D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X | D3DTEXOPCAPS_ADD |
                       D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_ADDSIGNED2X | D3DTEXOPCAPS_SUBTRACT |
                       D3DTEXOPCAPS_ADDSMOOTH | D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
                       D3DTEXOPCAPS_BLENDFACTORALPHA | D3DTEXOPCAPS_BLENDCURRENTALPHA,
    .wMaxTextureBlendStages = 2, .wMaxSimultaneousTextures = 2, .dvMaxVertexW = 1e10f,
};

static const struct { DWORD n; DDPIXELFORMAT f[2]; } depths = { 2, {
    { sizeof(DDPIXELFORMAT), DDPF_ZBUFFER, 0, { .dwZBufferBitDepth = 16 }, { .dwStencilBitDepth = 0 },
      { .dwZBitMask = 0xffff } },
    { sizeof(DDPIXELFORMAT), DDPF_ZBUFFER, 0, { .dwZBufferBitDepth = 32 }, { .dwStencilBitDepth = 0 },
      { .dwZBitMask = 0xffffffff } },
} };

static BOOL same(const GUID *a, const GUID *b)
{
    const DWORD *p = (const DWORD *)a, *q = (const DWORD *)b;

    return p[0] == q[0] && p[1] == q[1] && p[2] == q[2] && p[3] == q[3];
}

static DWORD WINAPI get_driver_info(LPDDHAL_GETDRIVERINFODATA d)
{
    static const struct { const GUID *guid; const void *data; DWORD size; } answers[] = {
        { &GUID_D3DCallbacks2, &d3d_callbacks2, sizeof d3d_callbacks2 },
        { &GUID_D3DCallbacks3, &d3d_callbacks3, sizeof d3d_callbacks3 },
        { &GUID_Miscellaneous2Callbacks, &misc2, sizeof misc2 },
        { &GUID_D3DExtendedCaps, &more_caps, sizeof more_caps },
        { &GUID_ZPixelFormats, &depths, sizeof depths },
    };
    DWORD i;

    d->ddRVal = DDERR_CURRENTLYNOTAVAIL;
    if (same(&d->guidInfo, &GUID_Miscellaneous2Callbacks)) {
        dx7 = TRUE;                     /* nothing older knows of it */
    }
    if (same(&d->guidInfo, &GUID_D3DParseUnknownCommandCallback)) {
        d->ddRVal = DD_OK;              /* Direct3D's own function: not needed */
        return DDHAL_DRIVER_HANDLED;
    }
    for (i = 0; i < sizeof answers / sizeof *answers; i++) {
        if (same(&d->guidInfo, answers[i].guid)) {
            d->dwActualSize = answers[i].size;
            memcpy(d->lpvData, answers[i].data, min(d->dwExpectedSize, answers[i].size));
            d->ddRVal = DD_OK;
            break;
        }
    }
    return DDHAL_DRIVER_HANDLED;
}

/* ---- the start ------------------------------------------------------------- */

static void find_modes(void)
{
    DEVMODEA m;
    DWORD i, n = 0;

    memset(&m, 0, sizeof m);
    m.dmSize = sizeof m;
    for (i = 0; n < RGFX_MAX_MODES && EnumDisplaySettingsA(NULL, i, &m); i++) {
        DDHALMODEINFO *o = &sh->mode[n];
        DWORD bits = m.dmBitsPerPel, pitch = (m.dmPelsWidth * (bits / 8) + 3) & ~3;

        if ((bits != 8 && bits != 16 && bits != 32) || pitch * m.dmPelsHeight > sh->vram_size - RGFX_WINDOW) {
            continue;
        }
        memset(o, 0, sizeof *o);
        o->dwWidth = m.dmPelsWidth;
        o->dwHeight = m.dmPelsHeight;
        o->lPitch = pitch;
        o->dwBPP = bits;
        if (bits == 8) {
            o->wFlags = DDMODEINFO_PALETTIZED;
        } else {
            o->dwRBitMask = bits == 16 ? 0xf800 : 0xff0000;
            o->dwGBitMask = bits == 16 ? 0x07e0 : 0x00ff00;
            o->dwBBitMask = bits == 16 ? 0x001f : 0x0000ff;
        }
        n++;
    }
    sh->modes = n;
}

/* DirectDraw calls this with the block's address before it asks the 16-bit
   side for the rest. Pointers in what's passed on are 16:16, bar functions'. */
DWORD WINAPI DriverInit(DWORD context)
{
    DDHALINFO *h;

    sh = (Shared *)context;
    say("DriverInit ", context);
#define FAR16(what) ((void *)(sh->far16 + offsetof(Shared, what)))
    h = &sh->info;
    if (!sh->modes) {
        find_modes();
    }
    h->dwSize = sizeof *h;
    h->lpDDCallbacks = FAR16(dd);
    h->lpDDSurfaceCallbacks = FAR16(surf);
    h->lpDDPaletteCallbacks = FAR16(pal);
    h->vmiData.dwOffscreenAlign = h->vmiData.dwTextureAlign = h->vmiData.dwZBufferAlign = 8;
    h->vmiData.dwNumHeaps = 1;
    h->vmiData.pvmList = FAR16(heap);
    sh->heap.dwFlags = VIDMEM_ISLINEAR;
    h->dwNumModes = sh->modes;
    h->lpModeInfo = FAR16(mode);
    h->dwMonitorFrequency = 60;
    h->hInstance = (DWORD)instance;
    h->dwFlags = DDHALINFO_ISPRIMARYDISPLAY;

    h->ddCaps.dwSize = sizeof h->ddCaps;
    h->ddCaps.dwCaps = DDCAPS_GDI | DDCAPS_BLT | DDCAPS_BLTSTRETCH | DDCAPS_BLTCOLORFILL | DDCAPS_COLORKEY |
                       DDCAPS_CANBLTSYSMEM;
    h->ddCaps.dwCKeyCaps = DDCKEYCAPS_SRCBLT;
    h->ddCaps.dwFXCaps = DDFXCAPS_BLTSTRETCHX | DDFXCAPS_BLTSTRETCHY | DDFXCAPS_BLTSHRINKX | DDFXCAPS_BLTSHRINKY |
                         DDFXCAPS_BLTMIRRORLEFTRIGHT | DDFXCAPS_BLTMIRRORUPDOWN;
    h->ddCaps.dwRops[(SRCCOPY >> 16 & 255) / 32] = 1u << (SRCCOPY >> 16 & 31);
    h->ddCaps.dwSVBCaps = h->ddCaps.dwVSBCaps = h->ddCaps.dwCaps & ~(DDCAPS_GDI | DDCAPS_CANBLTSYSMEM);
    h->ddCaps.dwSVBCKeyCaps = h->ddCaps.dwVSBCKeyCaps = h->ddCaps.dwCKeyCaps;
    h->ddCaps.dwSVBFXCaps = h->ddCaps.dwVSBFXCaps = h->ddCaps.dwFXCaps;
    memcpy(h->ddCaps.dwSVBRops, h->ddCaps.dwRops, sizeof h->ddCaps.dwRops);
    memcpy(h->ddCaps.dwVSBRops, h->ddCaps.dwRops, sizeof h->ddCaps.dwRops);
    h->ddCaps.ddsCaps.dwCaps = DDSCAPS_BACKBUFFER | DDSCAPS_COMPLEX | DDSCAPS_FLIP |
                               DDSCAPS_FRONTBUFFER | DDSCAPS_OFFSCREENPLAIN | DDSCAPS_PRIMARYSURFACE |
                               DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;

    sh->dd.dwSize = sizeof sh->dd;
    sh->dd.WaitForVerticalBlank = wait_for_vertical_blank;
    sh->dd.CanCreateSurface = can_create_surface;
    sh->dd.SetExclusiveMode = set_exclusive_mode;
    sh->dd.FlipToGDISurface = flip_to_gdi_surface;
    sh->dd.dwFlags = BIT(DDHAL_DDCALLBACKS, WaitForVerticalBlank) | BIT(DDHAL_DDCALLBACKS, CanCreateSurface) |
                     BIT(DDHAL_DDCALLBACKS, SetExclusiveMode) | BIT(DDHAL_DDCALLBACKS, FlipToGDISurface);
#define SURF(entry, function) sh->surf.entry = function; sh->surf.dwFlags |= BIT(DDHAL_DDSURFACECALLBACKS, entry)
    sh->surf.dwSize = sizeof sh->surf;
    sh->surf.dwFlags = 0;
    SURF(DestroySurface, destroy_surface);
    SURF(Flip, flip);
    SURF(Lock, lock);
    SURF(Unlock, unlock);
    SURF(Blt, blt);
    SURF(SetColorKey, set_color_key);
    SURF(GetBltStatus, get_blt_status);
    SURF(GetFlipStatus, get_flip_status);
    sh->pal.dwSize = sizeof sh->pal;

    if (in32(RGFX_PORT) == RGFX_MAGIC) {
        h->ddCaps.dwCaps |= DDCAPS_3D | DDCAPS_BLTDEPTHFILL;
        h->ddCaps.dwCaps2 = DDCAPS2_WIDESURFACES | DDCAPS2_FLIPNOVSYNC;
        h->ddCaps.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE | DDSCAPS_TEXTURE | DDSCAPS_ZBUFFER | DDSCAPS_MIPMAP;
        h->ddCaps.dwZBufferBitDepths = DDBD_16 | DDBD_32;
        h->GetDriverInfo = get_driver_info;
        h->dwFlags |= DDHALINFO_GETDRIVERINFOSET;
        h->lpD3DGlobalDriverData = (ULONG_PTR)&d3d_global;
        h->lpD3DHALCallbacks = (ULONG_PTR)&d3d_callbacks;
        sh->ready = 1;
        return 1;
    }
    say("no device ", 0);
    return 0;                           /* DirectDraw does without us */
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD why, void *reserved)
{
    instance = h;
    return TRUE;
}
