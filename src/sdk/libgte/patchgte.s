/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBGTE PATCHGTE.OBJ.
 * The labels are those of psy-q-decomp src/gte/gnu/patchgte.s (MIT, (c) 2024 the
 * psy-q-decomp contributors).
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _patch_gte
    lui        $at, %hi(s_PatchGteRa)
    sw         $ra, %lo(s_PatchGteRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x56
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    lw         $v0, 0x18($v0)
    nop
    addiu      $v0, $v0, 0x28
    addu       $t7, $v0, $zero
    lui        $t2, %hi(oldbug)
    addiu      $t2, $t2, %lo(oldbug)
    lui        $t1, %hi(newnonbug)
    addiu      $t1, $t1, %lo(newnonbug)
  .L_patch_gte_1:
    lw         $v1, 0x0($t2)
    lw         $t3, 0x0($v0)
    addiu      $t2, $t2, 0x4
    bne        $v1, $t3, .L_patch_gte_2
     addiu     $v0, $v0, 0x4
    bne        $t2, $t1, .L_patch_gte_1
     nop
    addu       $v0, $t7, $zero
    lui        $t2, %hi(newnonbug)
    addiu      $t2, $t2, %lo(newnonbug)
    lui        $t1, %hi(.L_newnonbug_end)
    addiu      $t1, $t1, %lo(.L_newnonbug_end)
  .L_patch_gte_3:
    lw         $v1, 0x0($t2)
    nop
    sw         $v1, 0x0($v0)
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .L_patch_gte_3
     addiu     $v0, $v0, 0x4
  .L_patch_gte_2:
    jal        FlushCache
     nop
    jal        ExitCriticalSection
     nop
    lui        $ra, %hi(s_PatchGteRa)
    lw         $ra, %lo(s_PatchGteRa)($ra)
    nop
    jr         $ra
     nop
endlabel _patch_gte

glabel oldbug
    sw         $at, 0x4($k0)
    sw         $v0, 0x8($k0)
    sw         $v1, 0xC($k0)
    sw         $ra, 0x7C($k0)
    mfc0       $v1, $14
    nop
alabel newnonbug
    sw         $at, 0x4($k0)
    sw         $v0, 0x8($k0)
    mfc0       $v0, $13
    sw         $v1, 0xC($k0)
    mfc0       $v1, $14
    sw         $ra, 0x7C($k0)
.L_newnonbug_end:
endlabel oldbug

.section .bss, "wa", @nobits

dlabel s_PatchGteRa, local
    .space 4
enddlabel s_PatchGteRa
