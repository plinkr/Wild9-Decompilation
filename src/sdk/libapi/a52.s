/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A52.OBJ: BIOS B0h function 0x34.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel read
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x34
endlabel read
