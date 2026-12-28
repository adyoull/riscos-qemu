# RISC3D GFX for a Power Mac

A QuickDraw 3D RAVE drawing engine for Mac OS 9, for QEMU's `risc3d-gfx-mac` device (`hw/display/d3d/mac.c`, from patch 58). It copies the program's triangles, settings and textures as they are into memory shared with the card. Everything else is done outside the emulated processor: one thread there turns them into Direct3D's kind, and another has OpenGL draw them, on the GPU with RISC3D.

| | |
|---|---|
| `engine.c` | the engine, an extension of type `shlb`, creator `tnsl` |
| `wire.h` | what goes between it and the card; QEMU has the same as `hw/display/d3d/mac-wire.h` |
| `ravetest.c` | RaveTest: lists the engines, draws each kind of thing, and measures |
| `tests/donuts.py` | two models for SimpleText, which draws them with QuickDraw 3D (their type is `3DMF`) |
| `mac.h`, `*.imports` | the parts of Mac OS and RAVE that are used, written from Apple's documentation |
| `glue.S` | calls from here to Mac OS |
| `mkpef.py`, `link.ld` | make a Mac file (PEF, in MacBinary) of a PowerPC ELF object |
| `mk.sh` | builds it all, with the disc that's `!QEMU.Drivers.RISC3DGFXMac` |

Building needs gcc for powerpc-linux-gnu, Python 3 and hfsutils. No Apple files are used.

## Not done

- OpenGL and Glide programs: only RAVE's.
- Textures and bitmaps with a table of colours; programs are told so.
- Drawing into memory rather than on the screen.
- Scissors, line patterns, multiple textures, and the calls that read the picture or depth back.

MIT licence, (C) 2026 Andrew Youll (`LICENSE`). QEMU's side, `hw/display/d3d`, is GPL 2 or later, as QEMU is.
