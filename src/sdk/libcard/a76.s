/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A76.OBJ: BIOS B0h function 0x4C.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel StopCARD2
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x4C
endlabel StopCARD2
