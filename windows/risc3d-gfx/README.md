# RISC3D GFX

A display driver for Windows 95 and 98 with DirectDraw and Direct3D (up to DirectX 7), for QEMU's `risc3d-gfx` device (`hw/display/d3d`, from patch 49). Whole buffers of triangles, and copies and fills, go to QEMU with one instruction each, and are done outside the emulated processor: the triangles by OpenGL, on the GPU with RISC3D.

| | |
|---|---|
| `rgfx32.c` | the 32-bit half, `rgfx32.dll`: what DirectDraw and Direct3D call |
| `rgfx16.c` | the 16-bit driver's part for DirectDraw, in `rgfx.drv` |
| `rgfx.h` | the memory those two share |
| `vmdisp9x/` | the rest of `rgfx.drv`, and `rgfx.vxd`: from [VMDISP9x](https://github.com/JHRobotics/vmdisp9x) 4bf7e8a, without what isn't used here |
| `tests/squares.c` | a picture with a square for each kind of drawing |
| `tests/lock.c` | a program that writes on the picture the GPU has |
| `mk.sh` | builds it all in `out/`, with the floppy disc that's `!QEMU.Drivers.RISC3DGFX` |

Building needs Open Watcom 2, MinGW-w64 for i686, Python 3, gcc and mtools. The two `.c` files of ours use only MinGW-w64's own DirectX headers.

## Changed in vmdisp9x

- `drvlib.c`, `enable.c`: the screen has a selector in the LDT, where `GetSelectorBase()` looks. DirectDraw's software side wrote elsewhere without it.
- `init.c`: the pointer is the DIB engine's, and a page lock that named the wrong segment is right.
- `vxd_main.c`: registers are kept over a call. `vxd_fbhda.c`: its working memory is made at the start.
- `control.c` and `dddrv.c` are gone: `rgfx16.c` takes their place.
- Windows line endings are gone.

## Not done

- Transforming and lighting: Direct3D does those itself, in the PC.
- W buffers, stencils, bump maps and compressed textures. Programs are told so.
- Screens of 256 colours have no 3D, as on most cards.

MIT licence: ours is (C) 2026 Andrew Youll (`LICENSE`), and `vmdisp9x/` is (C) Jaroslav Hensl, Michal Necasek and others. QEMU's side of the card, `hw/display/d3d`, is GPL 2 or later, as QEMU is.
