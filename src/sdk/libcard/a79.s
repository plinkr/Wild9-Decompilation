/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD A79.OBJ: BIOS B0h function 0x4F.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _card_read
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x4F
endlabel _card_read
