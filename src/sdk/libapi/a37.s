/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI A37.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel ExitCriticalSection
    addiu      $a0, $zero, 0x2
    syscall    0
    jr         $ra
     nop
endlabel ExitCriticalSection
