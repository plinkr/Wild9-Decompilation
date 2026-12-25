/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI C68.OBJ: BIOS A0h function 0x44.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel FlushCache
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0x44
endlabel FlushCache
