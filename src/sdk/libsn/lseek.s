/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN LSEEK.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel PClseek
    addu       $a3, $a2, $zero
    addu       $a2, $a1, $zero
    addu       $a1, $a0, $zero
    break      0, 263
    beqz       $v0, .LPClseek_1
     addu      $v0, $v1, $zero
    addiu      $v0, $zero, -0x1
  .LPClseek_1:
    jr         $ra
     nop
endlabel PClseek
