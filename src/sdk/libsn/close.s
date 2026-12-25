/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN CLOSE.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel PCclose
    addu       $a1, $a0, $zero
    break      0, 260
    jr         $ra
     nop
endlabel PCclose
