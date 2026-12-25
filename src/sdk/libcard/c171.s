/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD C171.OBJ: BIOS A0h function 0xAB.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _card_info
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0xAB
endlabel _card_info
