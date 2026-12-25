/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A12.OBJ: BIOS B0h function 0xC.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel EnableEvent
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0xC
endlabel EnableEvent
