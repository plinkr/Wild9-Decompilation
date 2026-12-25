/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI C73.OBJ: BIOS A0h function 0x49.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel GPU_cw
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0x49
endlabel GPU_cw
