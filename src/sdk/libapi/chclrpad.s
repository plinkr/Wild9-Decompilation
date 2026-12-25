/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI CHCLRPAD.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _remove_ChgclrPAD
    lui        $at, %hi(s_RemoveChgclrPadRa)
    sw         $ra, %lo(s_RemoveChgclrPadRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x57
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    addiu      $t2, $zero, 0x9
    lw         $v0, 0x16C($v0)
    nop
    addi       $v1, $v0, 0x62C
  .L_remove_ChgclrPAD_1:
    sw         $zero, 0x0($v1)
    addiu      $v1, $v1, 0x4
    addiu      $t2, $t2, -0x1
    bnez       $t2, .L_remove_ChgclrPAD_1
     nop
    jal        FlushCache
     nop
    jal        ExitCriticalSection
     nop
    lui        $ra, %hi(s_RemoveChgclrPadRa)
    lw         $ra, %lo(s_RemoveChgclrPadRa)($ra)
    nop
    jr         $ra
     nop
endlabel _remove_ChgclrPAD

.section .bss, "wa", @nobits

dlabel s_RemoveChgclrPadRa, local
    .space 4
enddlabel s_RemoveChgclrPadRa
