/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN SNWRITE.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _SN_write
    break      0, 262
    beqz       $v0, .L_SN_write_1
     addu      $v0, $v1, $zero
    addiu      $v0, $zero, -0x1
  .L_SN_write_1:
    jr         $ra
     nop
endlabel _SN_write
