/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A80.OBJ: BIOS B0h function 0x50.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _new_card
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x50
endlabel _new_card
