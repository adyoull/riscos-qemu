# RISC3D GFX for a Power Mac

A QuickDraw 3D RAVE drawing engine and an OpenGL library for Mac OS 9, for QEMU's `risc3d-gfx-mac` device (`hw/display/d3d/mac.c`, from patch 58). The engine copies the program's triangles, settings and textures as they are into memory shared with the card. Everything else is done outside the emulated processor: one thread there turns them into Direct3D's kind, and another has OpenGL draw them, on the GPU with RISC3D.

The OpenGL library (from patch 60) takes the place of Apple's `OpenGLLibrary`, with every name that Apple's exports. Each call is copied as it is, and QEMU's side (`mac-gl.c`) does it with the computer's own OpenGL, transforming and lighting too. Apple's OpenGLUtility (GLU) works with it. Programs that call through the table in an `AGLContext` (aglMacro.h) work for OpenGL 1.1.

| | |
|---|---|
| `engine.c` | the engine, an extension of type `shlb`, creator `tnsl` |
| `wire.h` | what goes between it and the card; QEMU has the same as `hw/display/d3d/mac-wire.h` |
| `gl.c` | the OpenGL library: what isn't a plain call |
| `gltable.py` | makes the plain calls' two halves, `gl-gen.h` and QEMU's `mac-gl-gen.c.inc`, from Khronos's headers |
| `queue.h` | the card, and the commands waiting to go to it: both libraries have this |
| `sync.sh` | gives QEMU's source its copies |
| `gltest.c` | GLTest: the same for OpenGL as RaveTest does for RAVE |
| `ravetest.c` | RaveTest: lists the engines, draws each kind of thing, and measures |
| `tests/donuts.py` | two models for SimpleText, which draws them with QuickDraw 3D (their type is `3DMF`) |
| `mac.h`, `*.imports` | the parts of Mac OS and RAVE that are used, written from Apple's documentation |
| `glue.S` | calls from here to Mac OS |
| `mkpef.py`, `link.ld` | make a Mac file (PEF, in MacBinary) of a PowerPC ELF object |
| `mk.sh` | builds it all, with the disc that's `!QEMU.Drivers.RISC3DGFXMac` |

Building needs gcc for powerpc-linux-gnu, Python 3, hfsutils, and Mesa's `GL/gl.h` and `glext.h`. No Apple files are used.

## Not done

- Glide.
- In OpenGL: maps and evaluators, selection and feedback, the imaging subset, colour index mode, `aglUseFont`, drawing into memory (`aglSetOffScreen`), and the display's mode for `aglSetFullScreen`. These names are there but do nothing, or say they can't.
- `glGetError` doesn't wait, so an error can come a little late.
- Only the rectangle round what's visible of a window is kept to: a window partly over a corner of it is drawn on.
- Textures and bitmaps with a table of colours; programs are told so.
- Drawing into memory rather than on the screen.
- Scissors, line patterns, multiple textures, and the calls that read the picture or depth back.

MIT licence, (C) 2026 Andrew Youll (`LICENSE`). QEMU's side, `hw/display/d3d`, is GPL 2 or later, as QEMU is.
