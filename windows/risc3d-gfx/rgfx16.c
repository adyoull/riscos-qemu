/*
 * RISC3D GFX: the 16-bit display driver's Control(), and through it what
 * DirectDraw asks of the 16-bit side. Nearly all of DirectDraw's answers are
 * the 32-bit DLL's (rgfx32.c); they share a block of memory (rgfx.h).
 *
 * Copyright (C) 2026 Andrew Youll
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "winhack.h"
#include <gdidefs.h>
#include <dibeng.h>
#include <string.h>
#include "minidrv.h"
#include "drvlib.h"
#include "3d_accel.h"
#include "rgfx.h"

/* GDI's escapes */
#define QUERY_SUPPORT   8
#define MOUSE_TRAILS    39
#define DCI_COMMAND     3075
#define QUERY_DIB       3073

/* DirectDraw's commands, in a DCI one with this version */
#define DDRAW           0x200
#define CMD_CREATE      10
#define CMD_NAME        11
#define CMD_FUNCTIONS   12
#define CMD_VERSION     13

typedef struct { DWORD command, param1, param2, version, reserved; } DciCommand;
typedef struct { char dll[260], entry[64]; DWORD context; } DllName;
typedef BOOL (WINAPI __far *SetInfo)(void __far *info, BOOL reset);

#define DW(p, at) (*(DWORD __far *)((BYTE __far *)(p) + (at)))

static BYTE __far *block = 0;
static DWORD block_linear = 0;
static SetInfo set_info = 0;            /* DirectDraw's, while it's there */

#pragma code_seg( _TEXT )

static DWORD __loadds __far __fastcall destroy_driver(void __far *data)
{
    set_info = 0;                       /* its code is about to go */
    DW(data, 4) = 0;                    /* OK */
    return 1;
}

#pragma code_seg( _INIT )

static BOOL have_block(void)
{
    if (!block) {
        block = drv_malloc(SH_SIZE, &block_linear);
        if (block) {
            _fmemset(block, 0, SH_SIZE);
            DW(block, SH_LINEAR) = block_linear;
            DW(block, SH_FAR) = (DWORD)block;
            DW(block, SH_VRAM) = hda->vram_pm32;
            DW(block, SH_VRAM_SIZE) = hda->vram_size_virt;
        }
    }
    return block != 0;
}

/* Tell DirectDraw about the display as it is now */
BOOL DDCreateDriverObject(int reset)
{
    BYTE __far *info, __far *mode, __far *format;
    DWORD i, n;

    if (!set_info || !block || !DW(block, SH_READY)) {
        return FALSE;
    }
    n = DW(block, SH_MODES);
    mode = block + SH_MODE;
    for (i = 0; i < n; i++, mode += MD_SIZE) {
        if (DW(mode, MD_WIDTH) == hda->width && DW(mode, MD_HEIGHT) == hda->height &&
            DW(mode, MD_BPP) == hda->bpp) {
            break;
        }
    }
    if (i == n) {
        return FALSE;
    }
    info = block + SH_INFO;
    DW(info, IN_PRIMARY) = hda->vram_pm32 + hda->system_surface;
    DW(info, IN_WIDTH) = hda->width;
    DW(info, IN_HEIGHT) = hda->height;
    DW(info, IN_PITCH) = hda->pitch;
    DW(info, IN_MODE) = i;
    DW(info, IN_PDEVICE) = (DWORD)lpDriverPDevice;

    format = info + IN_FORMAT;
    _fmemset(format, 0, 32);
    DW(format, 0) = 32;
    DW(format, 4) = hda->bpp == 8 ? 0x60 : 0x40;        /* RGB, or that by a palette */
    DW(format, 12) = hda->bpp;
    _fmemcpy(format + 16, mode + MD_MASKS, 16);

    DW(block + SH_HEAP, HP_START) = hda->vram_pm32 + hda->system_surface + hda->pitch * hda->height;
    DW(block + SH_HEAP, HP_END) = hda->vram_pm32 + hda->vram_size_virt - RGFX_WINDOW - 1;
    DW(block + SH_DD, DD_DESTROY) = (DWORD)destroy_driver;
    return set_info(info, reset);
}

static LONG ddraw_command(DciCommand __far *c, void __far *out)
{
    switch ((WORD)c->command) {
    case CMD_VERSION:
        _fmemset(out, 0, 12);
        DW(out, 0) = 0x700;             /* made for DirectX 7 */
        return 1;
    case CMD_NAME:
        if (have_block()) {
            DllName __far *n = out;

            _fstrcpy(n->dll, "rgfx32.dll");
            _fstrcpy(n->entry, "DriverInit");
            n->context = block_linear;
            return 1;
        }
        return 0;
    case CMD_FUNCTIONS:
        set_info = (SetInfo)DW(c->param1, 4);
        return 1;
    case CMD_CREATE:
        if (DDCreateDriverObject(0)) {
            DW(out, 0) = DW(block + SH_INFO, IN_INSTANCE);
            return 1;
        }
        return 0;
    }
    return 0;
}

#pragma code_seg( _TEXT )

LONG WINAPI __loadds Control(LPVOID device, UINT function, LPVOID in, LPVOID out)
{
    switch (function) {
    case QUERY_SUPPORT:
        switch (*(LPWORD)in) {
        case DCI_COMMAND:
            return 0x100;               /* the version of this interface */
        case QUERY_SUPPORT:
        case QUERY_DIB:
        case MOUSE_TRAILS:
            return 1;
        }
        return 0;
    case DCI_COMMAND:
        if (in && ((DciCommand __far *)in)->version == DDRAW) {
            return ddraw_command(in, out);
        }
        /* Older DCI: DirectDraw's software side finds the screen with it. */
        return DIB_Control(device, function, in, out);
    case QUERY_DIB:
        return DIB_Control(device, function, in, out);
    case MOUSE_TRAILS:
        return 1;                       /* there are none */
    }
    return -1;
}
