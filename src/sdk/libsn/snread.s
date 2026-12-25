/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN SNREAD.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _SN_read
    break      0, 261
    beqz       $v0, .L_SN_read_1
     addu      $v0, $v1, $zero
    addiu      $v0, $zero, -0x1
  .L_SN_read_1:
    jr         $ra
     nop
endlabel _SN_read
