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
#define W_VERSION_IS 2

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
    W_GLSHOW,           /* address, bytes in a row and bits as W_SHOW; then
                           OpenGL's context; and in its picture the left |
                           top << 16, right and bottom of what's seen */
};
#define W_WORDS_MAX 0xffffff

/* OpenGL's: a command with the top bit set has its number in the next 15 and
 * its words in the last 16. The numbers after X_N are in gl-gen.h. An answer
 * is in the memory from W_REPLY on, once W_WAIT has been read. */
#define W_GL        0x80000000u
#define W_GL_WORDS  0xffff
#define W_REPLY     0x700000
#define W_REPLY_SIZE 0xf0000
#define W_GL_ERROR  0x7ff000            /* the first error since it was last 0 */
#define GL_CONTEXTS 16                  /* 1 to 15 */
enum {
    X_NONE,
    X_CONTEXT,          /* context, one to share with or 0 */
    X_GONE,             /* context */
    X_USE,              /* context, or 0 */
    X_SIZE,             /* context, width, height, first: set the viewport */
    X_DATA,             /* where, all the bytes, bytes in this one; then those.
                           What the next command that needs data uses */
    X_ARRAY,            /* which (A_...), size, type, first, count, bytes from
                           one to the next, bytes before the first: with data */
    X_ARRAY_OFF,        /* which */
    X_DRAW_ARRAYS,      /* mode, first, count */
    X_DRAW_ELEMENTS,    /* mode, count, type: with data */
    X_TEX_IMAGE,        /* dimensions, target, level, format inside, width,
                           height, depth, border, format, type, has data */
    X_TEX_SUB,          /* dimensions, target, level, x, y, z, width, height,
                           depth, format, type: with data */
    X_TEX_PACKED,       /* target, level, format inside, width, height, border,
                           bytes: with data */
    X_TEX_PACKED_SUB,   /* target, level, x, y, width, height, format, bytes */
    X_DRAW_PIXELS,      /* width, height, format, type: with data */
    X_BITMAP,           /* width, height, 4 floats, has data */
    X_STIPPLE,          /* 32 words */
    X_PIXEL_MAP,        /* map, how many; floats */
    X_BIND,             /* target, texture */
    X_DELETE_TEXTURES,  /* how many; names */
    X_DELETE_LISTS,     /* first, how many */
    X_CALL_LISTS,       /* how many; names */
    X_NEW_LIST,         /* list, mode */
    X_DRAW_BUFFER,      /* buffer */
    X_READ_BUFFER,      /* buffer */
    /* with an answer: */
    X_GET,              /* what: 16 words. 0 whole numbers, 1 floats */
    X_GET_MORE,         /* G_..., then up to 3 words, and 0 or 1: 4 words */
    X_READ_PIXELS,      /* x, y, width, height, format, type */
    X_GET_IMAGE,        /* target, level, format, type, first row, rows */
    X_STRING,           /* name: its text */
    X_N
};
enum { A_VERTEX, A_NORMAL, A_COLOR, A_TEX, A_TEX_LAST = A_TEX + 7, A_N };

#endif
