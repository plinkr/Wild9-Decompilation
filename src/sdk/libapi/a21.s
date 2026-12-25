/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A21.OBJ: BIOS B0h function 0x15.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel PAD_init2
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x15
endlabel PAD_init2
