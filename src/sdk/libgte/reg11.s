/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBGTE REG11.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel SetFarColor
    sll        $a0, $a0, 4
    sll        $a1, $a1, 4
    sll        $a2, $a2, 4
    ctc2       $a0, $21
    ctc2       $a1, $22
    ctc2       $a2, $23
    jr         $ra
     nop
endlabel SetFarColor
