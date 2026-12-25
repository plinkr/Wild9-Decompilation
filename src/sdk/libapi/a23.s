/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A23.OBJ: BIOS B0h function 0x17.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel ReturnFromException
    addiu      $t2, $zero, 0xB0
    jr         $t2
     addiu     $t1, $zero, 0x17
endlabel ReturnFromException
