/*
 * RISC3D GFX: what the 16-bit display driver and the 32-bit DLL share.
 *
 * The block is made by the 16-bit side, which knows the display's mode. The
 * 32-bit side fills in nearly all of it once, in the form DirectDraw wants;
 * after a change of mode the 16-bit side only corrects what depends on that.
 * It has no DirectDraw header of its own, so it finds things by these offsets,
 * which the 32-bit side checks when it's compiled.
 *
 * Copyright (C) 2026 Andrew Youll
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#ifndef RGFX_H
#define RGFX_H

#define RGFX_PORT       0x5D30          /* IN: the magic number; OUT: a request */
#define RGFX_MAGIC      0x44334451UL
#define RGFX_CLOCK      (RGFX_PORT + 4) /* IN: microseconds */
#define RGFX_WINDOW     0x400000UL      /* the end of the memory isn't memory */

/* The block's start, DWORDs */
#define SH_LINEAR       0               /* its own address, linear and 16:16 */
#define SH_FAR          4
#define SH_VRAM         8               /* linear */
#define SH_VRAM_SIZE    12
#define SH_READY        16              /* the 32-bit side has been here */
#define SH_MODES        20              /* how many */
#define SH_INFO         24              /* DirectDraw's DDHALINFO, and in it: */
#define   IN_PRIMARY    16
#define   IN_WIDTH      24
#define   IN_HEIGHT     28
#define   IN_PITCH      32
#define   IN_FORMAT     36              /* 32 bytes */
#define   IN_MODE       420
#define   IN_PDEVICE    440
#define   IN_INSTANCE   444
#define SH_DD           484             /* DDHAL_DDCALLBACKS, and in it: */
#define   DD_DESTROY    8
#define SH_HEAP         (484 + 48 + 64 + 16)    /* VIDMEM, and in it: */
#define   HP_START      4
#define   HP_END        8
#define SH_MODE         (SH_HEAP + 24)  /* DDHALMODEINFO each: */
#define   MD_SIZE       36
#define   MD_WIDTH      0
#define   MD_HEIGHT     4
#define   MD_BPP        12
#define   MD_FLAGS      16
#define   MD_MASKS      20              /* four */
#define RGFX_MAX_MODES  100
#define SH_SIZE         (SH_MODE + RGFX_MAX_MODES * MD_SIZE)

#endif
