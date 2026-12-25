/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A91.OBJ: BIOS B0h function 0x5B.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel ChangeClearPAD
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x5B
endlabel ChangeClearPAD
