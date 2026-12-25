/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD END.OBJ.
 * The labels are those of psy-q-decomp src/card/gnu/end.s (MIT, (c) 2024 the
 * psy-q-decomp contributors).
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _ExitCard
    lui        $at, %hi(s_ExitCardRa)
    sw         $ra, %lo(s_ExitCardRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x56
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    lw         $v0, 0x18($v0)
    lui        $t2, %hi(.L_clr_vector)
    addiu      $t2, $t2, %lo(.L_clr_vector)
    lui        $t1, %hi(.L_c_vend)
    addiu      $t1, $t1, %lo(.L_c_vend)
  .L_ExitCard_1:
    lw         $v1, 0x0($t2)
    nop
    sw         $v1, 0x70($v0)
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .L_ExitCard_1
     addiu     $v0, $v0, 0x4
    jal        FlushCache
     nop
    jal        ExitCriticalSection
     nop
    lui        $ra, %hi(s_ExitCardRa)
    lw         $ra, %lo(s_ExitCardRa)($ra)
    nop
    jr         $ra
     nop
endlabel _ExitCard

/* The three words _ExitCard puts back in the kernel. */
.L_clr_vector:
    nop
    nop
    nop
.L_c_vend:

.section .bss, "wa", @nobits

dlabel s_ExitCardRa, local
    .space 4
enddlabel s_ExitCardRa
