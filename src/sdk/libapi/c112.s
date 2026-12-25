/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI C112.OBJ: BIOS A0h function 0x70.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _bu_init
    addiu      $t2, $zero, 0xA0
    jr         $t2
     addiu     $t1, $zero, 0x70
endlabel _bu_init
