/* A picture of triangles, and what a program writes to and reads from it while it's locked.
   Copyright (C) 2026 Andrew Youll. SPDX-License-Identifier: GPL-2.0-or-later */
#define INITGUID
#define CINTERFACE
#define DIRECT3D_VERSION 0x700
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#define TRY(x) do { HRESULT r_ = (x); if (FAILED(r_)) { char b[200]; wsprintfA(b, "%s: %lx", #x, r_); dd ? IDirectDraw7_RestoreDisplayMode(dd) : 0; MessageBoxA(0, b, "lock", 0); ExitProcess(1); } } while (0)
static IDirectDraw7 *dd;
static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM a, LPARAM b)
{
    if (m == WM_KEYDOWN || m == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProcA(w, m, a, b);
}
int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int n)
{
    WNDCLASSA c = { 0, proc, 0, 0, h, 0, 0, 0, 0, "lock" };
    IDirectDrawSurface7 *front, *back; IDirect3D7 *d3; IDirect3DDevice7 *dev;
    DDSURFACEDESC2 d = { sizeof d }; DDSCAPS2 cp = { DDSCAPS_BACKBUFFER }; HWND w; MSG m; int f, x, y;
    HRESULT (WINAPI *make)(GUID *, void **, REFIID, IUnknown *) = (void *)GetProcAddress(LoadLibraryA("ddraw"), "DirectDrawCreateEx");
    RegisterClassA(&c); w = CreateWindowA("lock", "lock", WS_POPUP | WS_VISIBLE, 0, 0, 640, 480, 0, 0, h, 0);
    if (!make) { MessageBoxA(0, "DirectX 7 needed", "lock", 0); return 1; }
    TRY(make(NULL, (void **)&dd, &IID_IDirectDraw7, NULL));
    TRY(IDirectDraw7_SetCooperativeLevel(dd, w, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN));
    TRY(IDirectDraw7_SetDisplayMode(dd, 640, 480, 16, 0, 0));
    d.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT; d.dwBackBufferCount = 1;
    d.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_3DDEVICE;
    TRY(IDirectDraw7_CreateSurface(dd, &d, &front, NULL));
    TRY(IDirectDrawSurface7_GetAttachedSurface(front, &cp, &back));
    TRY(IDirectDraw7_QueryInterface(dd, &IID_IDirect3D7, (void **)&d3));
    TRY(IDirect3D7_CreateDevice(d3, &IID_IDirect3DHALDevice, back, &dev));
    { D3DVIEWPORT7 v = { 0, 0, 640, 480, 0, 1 }; TRY(IDirect3DDevice7_SetViewport(dev, &v)); }
    IDirect3DDevice7_SetRenderState(dev, D3DRENDERSTATE_ZENABLE, 0);
    IDirect3DDevice7_SetRenderState(dev, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    IDirect3DDevice7_SetRenderState(dev, D3DRENDERSTATE_LIGHTING, 0);
    for (f = 0; ; f++) {
        D3DTLVERTEX v[3] = {
            { {320}, {20}, {.5}, {1}, {0xffff0000}, {0}, {0}, {0} }, { {600}, {440}, {.5}, {1}, {0xff00ff00}, {0}, {0}, {0} },
            { {40}, {440}, {.5}, {1}, {0xff0000ff}, {0}, {0}, {0} } };
        WORD *b;
        while (PeekMessageA(&m, 0, 0, 0, PM_REMOVE)) { if (m.message == WM_QUIT) goto out; DispatchMessageA(&m); }
        TRY(IDirect3DDevice7_Clear(dev, 0, NULL, D3DCLEAR_TARGET, 0x404040, 1, 0));
        TRY(IDirect3DDevice7_BeginScene(dev));
        TRY(IDirect3DDevice7_DrawPrimitive(dev, D3DPT_TRIANGLELIST, D3DFVF_TLVERTEX, v, 3, 0));
        TRY(IDirect3DDevice7_EndScene(dev));
        d.dwSize = sizeof d;
        TRY(IDirectDrawSurface7_Lock(back, NULL, &d, DDLOCK_WAIT, NULL));
        b = d.lpSurface;
#define AT(x, y) b[(y) * d.lPitch / 2 + (x)]
        for (y = 0; y < 40; y++) for (x = 0; x < 40; x++)   /* a white ring at the left, with a hole */
            if ((x - 20) * (x - 20) + (y - 20) * (y - 20) < 400 && (x - 20) * (x - 20) + (y - 20) * (y - 20) > 100) AT(100 + x, 100 + y) = 0xffff;
        for (y = 0; y < 40; y++) for (x = 0; x < 40; x++) AT(300 + x, 300 + y) ^= 0xffff;       /* inverted square */
        if (cmd[0] != 'o') ((BYTE *)&AT(200, 50))[1] = 0xf8;                   /* half a pixel */
        for (x = 0; x < 640; x++) *(DWORD *)&AT(x & ~1, 470) = 0x07e007e0;      /* a green line */
        if (cmd[0] == 'a') for (y = 200; y < 260; y++) for (x = 0; x < 640; x++) AT(x, y) = x * 31 / 640 | y << 5;  /* a lot */
        TRY(IDirectDrawSurface7_Unlock(back, NULL));
        TRY(IDirectDrawSurface7_Flip(front, NULL, DDFLIP_WAIT));
    }
out:
    IDirectDraw7_RestoreDisplayMode(dd); ExitProcess(0);
}
void *memset(void *d, int c, size_t n) { BYTE *p = d; while (n--) *p++ = c; return d; }
void *memcpy(void *d, const void *s, size_t n) { BYTE *p = d; const BYTE *q = s; while (n--) *p++ = *q++; return d; }
void start(void) { char *c = GetCommandLineA(); while (*c && *c != ' ') c++; while (*c == ' ') c++; WinMain(GetModuleHandleA(NULL), 0, c, 1); ExitProcess(0); }
