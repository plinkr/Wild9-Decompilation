/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A78.OBJ: BIOS B0h function 0x4E.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _card_write
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x4E
endlabel _card_write
