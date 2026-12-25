/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD C172.OBJ: BIOS A0h function 0xAC.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _card_load
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0xAC
endlabel _card_load
