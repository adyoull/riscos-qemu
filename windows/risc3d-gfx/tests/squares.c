/* A picture with a square for each thing the driver should do. What each should
   look like is in its comment. squares 8, 16 or 32: the display's depth (16);
   squares b: copied to the display, as in a window, but for a corner, not flipped.
   Copyright (C) 2026 Andrew Youll. SPDX-License-Identifier: MIT */
#define INITGUID
#define CINTERFACE
#define DIRECT3D_VERSION 0x700
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
static IDirectDraw7 *dd; static IDirectDrawSurface7 *front, *back; static IDirect3DDevice7 *dev; static char said[400];
static void check(HRESULT r, const char *what, int line)
{
    if (FAILED(r) && !said[0]) wsprintfA(said, "%s (%d): %lx", what, line, r);
}
#define TRY(x) check(x, #x, __LINE__)
#define RS(n, v) TRY(IDirect3DDevice7_SetRenderState(dev, D3DRENDERSTATE_##n, v))
#define TS(s, n, v) TRY(IDirect3DDevice7_SetTextureStageState(dev, s, D3DTSS_##n, v))
static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM a, LPARAM b)
{
    if (m == WM_KEYDOWN || m == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProcA(w, m, a, b);
}
typedef struct { float x, y, z, w; DWORD c, s; float u, v; } V;
static void quad(int i, DWORD a, DWORD b, float z, DWORD s)      /* square I of 6 a row */
{
    float x = 10 + i % 6 * 105, y = 10 + i / 6 * 105;
    V v[4] = { { x, y, z, 1, a, s, 0, 0 }, { x + 90, y, z, 1, b, s, 1, 0 }, { x, y + 90, z, 1, a, s, 0, 1 },
               { x + 90, y + 90, z, 1, b, s, 1, 1 } };
    TRY(IDirect3DDevice7_DrawPrimitive(dev, D3DPT_TRIANGLESTRIP, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, v, 4, 0));
}
static IDirectDrawSurface7 *surface(DWORD caps, DWORD caps2, int w, int h, DWORD pf, int bits, DWORD r, DWORD g, DWORD b, DWORD a)
{
    DDSURFACEDESC2 d = { sizeof d }; IDirectDrawSurface7 *s = 0;
    d.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT | (bits ? DDSD_PIXELFORMAT : 0); d.ddsCaps.dwCaps = caps; d.ddsCaps.dwCaps2 = caps2;
    d.dwWidth = w; d.dwHeight = h; d.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT); d.ddpfPixelFormat.dwFlags = pf;
    d.ddpfPixelFormat.dwRGBBitCount = bits; d.ddpfPixelFormat.dwRBitMask = r; d.ddpfPixelFormat.dwGBitMask = g;
    d.ddpfPixelFormat.dwBBitMask = b; d.ddpfPixelFormat.dwRGBAlphaBitMask = a;
    TRY(IDirectDraw7_CreateSurface(dd, &d, &s, NULL));
    return s;
}
static void paint(IDirectDrawSurface7 *s, DWORD (*f)(int, int))   /* each pixel */
{
    DDSURFACEDESC2 d = { sizeof d }; int x, y;
    if (!s) return;
    TRY(IDirectDrawSurface7_Lock(s, NULL, &d, DDLOCK_WAIT, NULL));
    for (y = 0; y < d.dwHeight; y++) for (x = 0; x < d.dwWidth; x++) {
        BYTE *p = (BYTE *)d.lpSurface + y * d.lPitch; DWORD c = f(x, y);
        if (d.ddpfPixelFormat.dwRGBBitCount == 8) p[x] = c;
        else if (d.ddpfPixelFormat.dwRGBBitCount == 16) ((WORD *)p)[x] = c; else ((DWORD *)p)[x] = c;
    }
    TRY(IDirectDrawSurface7_Unlock(s, NULL));
}
static DWORD ring(int x, int y) { int r = (x - 16) * (x - 16) + (y - 16) * (y - 16); return r < 225 && r > 60; }
static DWORD ring565(int x, int y) { return ring(x, y) ? 0xffe0 : 0xf81f; }                     /* yellow on pink */
static DWORD ring8(int x, int y) { return ring(x, y) ? 1 : 2 + (x / 8); }
static DWORD ring1555(int x, int y) { return ring(x, y) ? 0xffff : 0x001f; }
static DWORD ring4444(int x, int y) { return ring(x, y) ? 0xff80 : 0x40ff; }
static DWORD ring8888(int x, int y) { return ring(x, y) ? 0xffff8000 : 0x4000ffff; }
static DWORD arrow(int x, int y) { return y < 4 ? 0xf800 : x < 4 ? 0x07e0 : x > y ? 0xffff : 0x001f; }  /* red top, green left */
int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int n)
{
    WNDCLASSA c = { 0, proc, 0, 0, h, 0, 0, 0, 0, "squares" }; int blit = cmd[0] == 'b', depth = cmd[0] == '3' ? 32 : cmd[0] == '8' ? 8 : 16, f;
    IDirect3D7 *d3; DDSURFACEDESC2 d = { sizeof d }; DDSCAPS2 cp = { DDSCAPS_BACKBUFFER }; HWND w; MSG m; DWORD set = 0, set2 = 0;
    IDirectDrawSurface7 *t565, *t8, *t1555, *t4444, *t8888, *off, *zb, *sys; IDirectDrawPalette *pal = 0; IDirectDrawClipper *clip; PALETTEENTRY pe[256];
    HRESULT (WINAPI *make)(GUID *, void **, REFIID, IUnknown *) = (void *)GetProcAddress(LoadLibraryA("ddraw"), "DirectDrawCreateEx");
    if (!make) { MessageBoxA(0, "DirectX 7 needed", "squares", 0); return 1; }
    RegisterClassA(&c); w = CreateWindowA("squares", "squares", WS_POPUP | WS_VISIBLE, 0, 0, 640, 480, 0, 0, h, 0);
    TRY(make(NULL, (void **)&dd, &IID_IDirectDraw7, NULL));
    TRY(IDirectDraw7_SetCooperativeLevel(dd, w, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN));
    TRY(IDirectDraw7_SetDisplayMode(dd, 640, 480, depth, 0, 0));
    if (blit) {
        d.dwFlags = DDSD_CAPS; d.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE; TRY(IDirectDraw7_CreateSurface(dd, &d, &front, NULL));
        back = surface(DDSCAPS_OFFSCREENPLAIN | DDSCAPS_3DDEVICE | DDSCAPS_VIDEOMEMORY, 0, 640, 480, 0, 0, 0, 0, 0, 0);
        TRY(IDirectDraw7_CreateClipper(dd, 0, &clip, NULL)); TRY(IDirectDrawClipper_SetHWnd(clip, 0, w)); TRY(IDirectDrawSurface7_SetClipper(front, clip));
        CreateWindowA("static", "on top", WS_CHILD | WS_VISIBLE, 500, 400, 100, 50, w, 0, h, 0); SetWindowLongA(w, GWL_STYLE, WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN);
        goto made;
    }
    d.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT; d.dwBackBufferCount = 1;
    d.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE;
    TRY(IDirectDraw7_CreateSurface(dd, &d, &front, NULL));
    TRY(IDirectDrawSurface7_GetAttachedSurface(front, &cp, &back));
made:
    zb = surface(DDSCAPS_ZBUFFER | DDSCAPS_VIDEOMEMORY, 0, 640, 480, DDPF_ZBUFFER, depth == 32 ? 32 : 16, 0, depth == 32 ? 0xffffffff : 0xffff, 0, 0);
    TRY(IDirectDrawSurface7_AddAttachedSurface(back, zb));
    TRY(IDirectDraw7_QueryInterface(dd, &IID_IDirect3D7, (void **)&d3));
    TRY(IDirect3D7_CreateDevice(d3, &IID_IDirect3DHALDevice, back, &dev));
    if (said[0]) goto out;
    { D3DVIEWPORT7 v = { 0, 0, 640, 480, 0, 1 }; TRY(IDirect3DDevice7_SetViewport(dev, &v)); }
    t565 = surface(DDSCAPS_TEXTURE, 0, 32, 32, DDPF_RGB, 16, 0xf800, 0x7e0, 0x1f, 0);
    t1555 = surface(DDSCAPS_TEXTURE, 0, 32, 32, DDPF_RGB | DDPF_ALPHAPIXELS, 16, 0x7c00, 0x3e0, 0x1f, 0x8000);
    t4444 = surface(DDSCAPS_TEXTURE, 0, 32, 32, DDPF_RGB | DDPF_ALPHAPIXELS, 16, 0xf00, 0xf0, 0xf, 0xf000);
    t8888 = surface(DDSCAPS_TEXTURE, DDSCAPS2_TEXTUREMANAGE, 32, 32, DDPF_RGB | DDPF_ALPHAPIXELS, 32, 0xff0000, 0xff00, 0xff, 0xff000000);
    t8 = surface(DDSCAPS_TEXTURE, 0, 32, 32, DDPF_RGB | DDPF_PALETTEINDEXED8, 8, 0, 0, 0, 0);
    off = surface(DDSCAPS_OFFSCREENPLAIN | DDSCAPS_VIDEOMEMORY, 0, 32, 32, 0, 0, 0, 0, 0, 0);
    sys = surface(DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY, 0, 32, 32, 0, 0, 0, 0, 0, 0);
    for (f = 0; f < 256; f++) { pe[f].peRed = f * 40; pe[f].peGreen = 255 - f * 40; pe[f].peBlue = f == 1 ? 255 : 0; pe[f].peFlags = 0; }
    TRY(IDirectDraw7_CreatePalette(dd, DDPCAPS_8BIT | DDPCAPS_ALLOW256, pe, &pal, NULL));
    if (t8) TRY(IDirectDrawSurface7_SetPalette(t8, pal));
    paint(t565, ring565); paint(t1555, ring1555); paint(t4444, ring4444); paint(t8888, ring8888); paint(t8, ring8); paint(off, arrow); paint(sys, arrow);
    { DDCOLORKEY k = { 0xf81f, 0xf81f }, w = { 0xffff, 0xffff }; TRY(IDirectDrawSurface7_SetColorKey(t565, DDCKEY_SRCBLT, &k)); TRY(IDirectDrawSurface7_SetColorKey(off, DDCKEY_SRCBLT, &w)); }
    RS(LIGHTING, 0); RS(CULLMODE, D3DCULL_NONE); RS(ZENABLE, 1);
    TRY(IDirect3DDevice7_BeginStateBlock(dev)); RS(SHADEMODE, D3DSHADE_FLAT); TRY(IDirect3DDevice7_EndStateBlock(dev, &set));
    TRY(IDirect3DDevice7_CreateStateBlock(dev, D3DSBT_ALL, &set2));
    for (f = 0; ; f++) {
        RECT r = { 0, 0, 32, 32 }, q; DDBLTFX fx = { sizeof fx };
        while (PeekMessageA(&m, 0, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) goto out; DispatchMessageA(&m); }
        if (said[0]) goto out;
        if (f) {                        /* the depth buffer: by a Blt, then not at all, then the ordinary way */
            fx.dwFillDepth = depth == 32 ? 0xffffffff : 0xffff; TRY(IDirectDrawSurface7_Blt(zb, NULL, NULL, NULL, DDBLT_DEPTHFILL | DDBLT_WAIT, &fx));
            TRY(IDirect3DDevice7_Clear(dev, 0, NULL, D3DCLEAR_TARGET, 0x404040, 1, 0));
        } else TRY(IDirect3DDevice7_Clear(dev, 0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0x404040, 1, 0));
        TRY(IDirect3DDevice7_BeginScene(dev));
        TRY(IDirect3DDevice7_ApplyStateBlock(dev, set2));
        quad(0, 0xffff0000, 0xff0000ff, .5, 0);                                         /* 0: smooth, red to blue */
        TRY(IDirect3DDevice7_ApplyStateBlock(dev, set)); quad(1, 0xffff0000, 0xff0000ff, .5, 0);  /* 1: flat, red and blue halves */
        RS(SHADEMODE, D3DSHADE_GOURAUD);
        RS(FILLMODE, D3DFILL_WIREFRAME); quad(2, 0xffffffff, 0xffffffff, .5, 0); RS(FILLMODE, D3DFILL_SOLID); /* 2: lines */
        quad(3, 0xff00ff00, 0xff00ff00, .3, 0); quad(3, 0xffff0000, 0xffff0000, .6, 0); /* 3: green (red's behind) */
        RS(SPECULARENABLE, 1); quad(4, 0xff800000, 0xff800000, .5, 0xff008000); RS(SPECULARENABLE, 0);  /* 4: dark yellow */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, t565)); quad(5, 0xffffffff, 0xffffffff, .5, 0); /* 5: yellow ring on pink */
        RS(COLORKEYENABLE, 1); quad(6, 0xffffffff, 0xffffffff, .5, 0); RS(COLORKEYENABLE, 0);  /* 6: ring alone */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, t8)); quad(7, 0xffffffff, 0xffffffff, .5, 0); /* 7: 8-bit: ring, four stripes */
        if (pal) { PALETTEENTRY e = { f & 32 ? 255 : 0, 255, 255, 0 }; TRY(IDirectDrawPalette_SetEntries(pal, 0, 1, 1, &e)); }
        quad(8, 0xffffffff, 0xffffffff, .5, 0);                                         /* 8: ring changes, cyan and white */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, t1555)); RS(ALPHATESTENABLE, 1); RS(ALPHAREF, 128); RS(ALPHAFUNC, D3DCMP_GREATEREQUAL);
        quad(9, 0xffffffff, 0xffffffff, .5, 0); RS(ALPHATESTENABLE, 0);                /* 9: white ring alone */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, t4444)); RS(ALPHABLENDENABLE, 1); RS(SRCBLEND, D3DBLEND_SRCALPHA); RS(DESTBLEND, D3DBLEND_INVSRCALPHA);
        quad(10, 0xffffffff, 0xffffffff, .5, 0);                                        /* 10: orange ring, faint cyan */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, t8888)); quad(11, 0xffffffff, 0xffffffff, .5, 0); RS(ALPHABLENDENABLE, 0); /* 11: the same */
        RS(FOGENABLE, 1); RS(FOGCOLOR, 0xffffff); TRY(IDirect3DDevice7_SetTexture(dev, 0, NULL)); quad(12, 0xffff0000, 0xffff0000, .5, 0x80000000); RS(FOGENABLE, 0); /* 12: pink */
        TS(0, ADDRESS, D3DTADDRESS_CLAMP); TRY(IDirect3DDevice7_SetTexture(dev, 0, t565)); TS(0, COLOROP, D3DTOP_SELECTARG1); TS(0, COLORARG1, D3DTA_TEXTURE | D3DTA_COMPLEMENT); quad(13, -1, -1, .5, 0); /* 13: blue ring on green */
        TRY(IDirect3DDevice7_SetTexture(dev, 0, NULL));
        TRY(IDirect3DDevice7_EndScene(dev));
        memset(&fx, 0, sizeof fx); fx.dwSize = sizeof fx;
#define TO(i) (q.left = 10 + (i) % 6 * 105, q.top = 10 + (i) / 6 * 105, q.right = q.left + 90, q.bottom = q.top + 90, &q)
        fx.dwFillColor = 0x07ff; TRY(IDirectDrawSurface7_Blt(back, TO(14), NULL, NULL, DDBLT_COLORFILL | DDBLT_WAIT, &fx));    /* 14: cyan */
        TRY(IDirectDrawSurface7_Blt(back, TO(15), off, &r, DDBLT_WAIT, NULL));          /* 15: red top, green left, white over blue */
        TRY(IDirectDrawSurface7_Blt(back, TO(16), sys, &r, DDBLT_WAIT, NULL));          /* 16: the same, from system memory */
        fx.dwDDFX = DDBLTFX_MIRRORLEFTRIGHT; TRY(IDirectDrawSurface7_Blt(back, TO(17), off, &r, DDBLT_WAIT | DDBLT_DDFX, &fx)); /* 17: green right */
        fx.dwDDFX = DDBLTFX_MIRRORUPDOWN; TRY(IDirectDrawSurface7_Blt(back, TO(18), off, &r, DDBLT_WAIT | DDBLT_DDFX, &fx)); /* 18: red bottom */
        TRY(IDirectDrawSurface7_Blt(back, TO(19), off, &r, DDBLT_WAIT | DDBLT_KEYSRC, NULL)); /* 19: no white */
        TO(20); TRY(IDirectDrawSurface7_BltFast(back, q.left, q.top, off, &r, DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY)); /* 20: small, no white */
        { HDC dc; if (SUCCEEDED(IDirectDrawSurface7_GetDC(back, &dc))) { TO(21); SetBkMode(dc, TRANSPARENT); SetTextColor(dc, 0xffffff); TextOutA(dc, q.left, q.top + 30, "Windows", 7); IDirectDrawSurface7_ReleaseDC(back, dc); } } /* 21: text */
        TO(22); r = q; OffsetRect(&r, -105 * 4, -105 * 3); TRY(IDirectDrawSurface7_Blt(back, TO(22), back, &r, DDBLT_WAIT, NULL)); /* 22: a copy of 0 */
        if (blit) TRY(IDirectDrawSurface7_Blt(front, NULL, back, NULL, DDBLT_WAIT, NULL)); else TRY(IDirectDrawSurface7_Flip(front, NULL, DDFLIP_WAIT));
    }
out:
    if (dd) IDirectDraw7_RestoreDisplayMode(dd);
    if (said[0]) { DestroyWindow(w); MessageBoxA(0, said, "squares", 0); }
    ExitProcess(0);
}
void *memset(void *d, int c, size_t n) { BYTE *p = d; while (n--) *p++ = c; return d; }
void *memcpy(void *d, const void *s, size_t n) { BYTE *p = d; const BYTE *q = s; while (n--) *p++ = *q++; return d; }
void start(void) { char *c = GetCommandLineA(); while (*c && *c != ' ') c++; while (*c == ' ') c++; WinMain(GetModuleHandleA(NULL), 0, c, 1); ExitProcess(0); }
