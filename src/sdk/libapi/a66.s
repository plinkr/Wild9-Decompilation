/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A66.OBJ: BIOS B0h function 0x42.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel firstfile2
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x42
endlabel firstfile2
