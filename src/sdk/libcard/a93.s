/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A93.OBJ: BIOS B0h function 0x5D.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _card_wait
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x5D
endlabel _card_wait
