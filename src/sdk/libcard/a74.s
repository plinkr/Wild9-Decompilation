/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A74.OBJ: BIOS B0h function 0x4A.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel InitCARD2
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x4A
endlabel InitCARD2
