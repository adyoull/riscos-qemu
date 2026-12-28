/* SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Andrew Youll
 *
 * Calls from code made by an ordinary ELF compiler to Mac OS's shared
 * libraries: a slot for each import, which the Code Fragment Manager fills
 * with a transition vector, and a stub that goes through it with the stack
 * frame that Mac OS expects. (mkpef.py finds the slots by their names.)
 */
        .section .imports,"aw"
        .globl  __imports
__imports:
        .text
common:
        mflr    0
        stw     0,4(1)
        stwu    1,-80(1)
        lwz     0,0(12)
        lwz     2,4(12)
        mtctr   0
        bctrl
        lwz     0,84(1)
        addi    1,1,80
        mtlr    0
        blr

        .macro  IMPORT library name
        .section .imports,"aw"
        .globl  imp$\library\()$\name
        .hidden imp$\library\()$\name
imp$\library\()$\name:
        .long   0
        .text
        .globl  \name
        .hidden \name
        .type   \name,@function
\name:
        mflr    0
        bcl     20,31,1f
1:      mflr    12
        mtlr    0
        addis   12,12,(imp$\library\()$\name-1b)@ha
        lwz     12,(imp$\library\()$\name-1b)@l(12)
        b       common
        .endm

#include IMPORTS

/* A context's method: METHOD name number */
        .macro  METHOD name number
        .globl  \name
        .hidden \name
        .type   \name,@function
\name:  mflr    0
        lwz     12,(8+4*\number)(3)
        b       common
        .endm
#ifdef METHODS
        METHOD  q_float 0
        METHOD  q_int 1
        METHOD  q_ptr 2
        METHOD  q_point 6
        METHOD  q_line 7
        METHOD  q_tri 8
        METHOD  q_textri 9
        METHOD  q_vertices 10
        METHOD  q_texvertices 11
        METHOD  q_bitmap 12
        METHOD  q_start 13
        METHOD  q_end 14
        METHOD  q_sync 17
        METHOD  q_submit 19
        METHOD  q_mesh 21
#endif
