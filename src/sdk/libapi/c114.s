/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI C114.OBJ: BIOS A0h function 0x72.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

/* The version record of the library, which nothing reads. */
dlabel D_80057FB4, local
    .word 0x21007350
    .word 0x004236AD
enddlabel D_80057FB4

glabel _96_remove
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0x72
endlabel _96_remove
