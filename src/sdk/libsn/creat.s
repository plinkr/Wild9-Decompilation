/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN CREAT.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel PCcreat
    addu       $a1, $a0, $zero
    addu       $a2, $zero, $zero
    break      0, 258
    beqz       $v0, .LPCcreat_1
     addu      $v0, $v1, $zero
    addiu      $v0, $zero, -0x1
  .LPCcreat_1:
    jr         $ra
     nop
endlabel PCcreat
