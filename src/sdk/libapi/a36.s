/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A36.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel EnterCriticalSection
    addiu      $a0, $zero, 0x1
    syscall    0
    jr         $ra
     nop
endlabel EnterCriticalSection
