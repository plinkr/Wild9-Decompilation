/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A65.OBJ: BIOS B0h function 0x41.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel format
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x41
endlabel format
