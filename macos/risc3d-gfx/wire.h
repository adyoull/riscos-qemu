/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * Between the Mac's driver and QEMU's risc3d-gfx-mac: a PCI card with
 * registers (its first range) and memory that both use (its second).
 * Everything is in words, the most significant byte first.
 *
 * The memory has several buffers. The driver fills the one that W_BUFFER
 * names with commands, writes how many bytes to W_RUN, and reads W_BUFFER for
 * the next, which waits if the card isn't done with that one yet. A command's
 * first word is its number << 24 | its words, that one too.
 */
#ifndef RISC3D_WIRE_H
#define RISC3D_WIRE_H

#define W_VENDOR    0x1234
#define W_DEVICE    0x3d47

/* Registers */
#define W_MAGIC     0x00                /* 'R3DG' */
#define W_VERSION   0x04
#define W_SIZE      0x08                /* of the memory; its last page is the driver's */
#define W_BUFFER    0x0c                /* where in the memory to write next */
#define W_ROOM      0x10                /* a buffer's bytes */
#define W_RUN       0x14                /* this many bytes of commands */
#define W_WAIT      0x18                /* a read waits until all is drawn */
#define W_BUSY      0x1c                /* 1 if it isn't */
#define W_MAGIC_IS  0x52334447
#define W_VERSION_IS 1

/* Commands. A context's number is 0 to 15, a texture's 1 to 3000. */
enum {
    W_CONTEXT = 1,      /* context, width, height, flags as RAVE's */
    W_CONTEXT_GONE,     /* context */
    W_USE,              /* context: for what follows */
    W_FLOAT,            /* RAVE's tag, value */
    W_INT,              /* RAVE's tag, value */
    W_BIND,             /* texture, or 0 */
    W_START,            /* clear and begin */
    W_TRIS,             /* corners: 8 words each, as RAVE's TQAVGouraud */
    W_TEXTRIS,          /* corners: 16 words each, as TQAVTexture */
    W_LINES,            /* ends: 8 words each */
    W_POINTS,           /* 8 words each */
    W_CLEAR,            /* 1 picture, 2 depth; left, top, right, bottom */
    W_SHOW,             /* address on the screen, bytes in a row, bits in a
                           pixel; then left, top, right, bottom of each part
                           that can be seen */
    W_TEXTURE,          /* texture, format (RAVE's), width, height, levels */
    W_TEXELS,           /* texture, level, first row, rows; then the rows, each
                           a whole number of words. The last ones finish it */
    W_TEXTURE_GONE,     /* texture */
    W_RECT,             /* a texture as it is: texture, left, top, width,
                           height, depth (a float), alpha (a float) */
};
#define W_WORDS_MAX 0xffffff

#endif
