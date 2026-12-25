/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A18.OBJ: BIOS B0h function 0x12.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel InitPAD2
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x12
endlabel InitPAD2
