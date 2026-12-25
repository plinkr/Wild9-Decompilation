/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN OPEN.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel PCopen
    addu       $a2, $a1, $zero
    addu       $a1, $a0, $zero
    break      0, 259
    beqz       $v0, .LPCopen_1
     addu      $v0, $v1, $zero
    addiu      $v0, $zero, -0x1
  .LPCopen_1:
    jr         $ra
     nop
endlabel PCopen
