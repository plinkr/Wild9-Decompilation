/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBCARD PATCH.OBJ.
 * The labels are those of psy-q-decomp src/card/gnu/patch.s (MIT, (c) 2024 the
 * psy-q-decomp contributors).
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel _patch_wait_start
    lhu        $t7, 0xA($v1)
    lui        $t0, (0x0 >> 16)
    or         $t8, $t7, $v0
    ori        $t9, $t8, 0x12
    sh         $t9, 0xA($v1)
    addiu      $t0, $zero, 0x28
  .L_patch_wait_start_1:
    addiu      $t0, $t0, -0x1
    bnez       $t0, .L_patch_wait_start_1
     nop
    jr         $ra
     nop
endlabel _patch_wait_start

glabel _check_dsr
    lw         $v0, 0x1074($v1)
    nop
    andi       $v0, $v0, 0x80
    beqz       $v0, .L_check_dsr_1
     nop
  .L_check_dsr_2:
    lw         $v0, 0x1044($v1)
    nop
    andi       $v0, $v0, 0x80
    bnez       $v0, .L_check_dsr_2
     nop
    lui        $v0, (0x10000 >> 16)
    lw         $v0, -0x2004($v0)
    nop
    jr         $v0
     nop
  .L_check_dsr_1:
    jr         $ra
     nop
endlabel _check_dsr

glabel _dsr_start
    lui        $v0, %hi(0xA000DFAC)
    addiu      $v0, $v0, %lo(0xA000DFAC)
    jr         $v0
     nop
    nop
alabel _wait_start
    lui        $t0, %hi(0xA000DF80)
    addiu      $t0, $t0, %lo(0xA000DF80)
    jalr       $t0
     nop
endlabel _dsr_start

    nop

glabel _patch_card
    lui        $at, %hi(s_PatchCardRa)
    sw         $ra, %lo(s_PatchCardRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x56
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    lw         $v0, 0x18($v0)
    nop
    lw         $v1, 0x70($v0)
    nop
    andi       $t1, $v1, 0xFFFF
    sll        $t1, $t1, 16
    lw         $v1, 0x74($v0)
    nop
    andi       $t2, $v1, 0xFFFF
    addu       $v1, $t1, $t2
    addiu      $v0, $v1, 0x28
    lui        $t2, %hi(_dsr_start)
    addiu      $t2, $t2, %lo(_dsr_start)
    lui        $t1, %hi(_wait_start)
    addiu      $t1, $t1, %lo(_wait_start)
  .L_patch_card_1:
    lw         $v1, 0x0($t2)
    nop
    sw         $v1, 0x0($v0)
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .L_patch_card_1
     addiu     $v0, $v0, 0x4
    lui        $at, (0x10000 >> 16)
    jal        FlushCache
     sw        $v0, -0x2004($at)
    lui        $ra, %hi(s_PatchCardRa)
    lw         $ra, %lo(s_PatchCardRa)($ra)
    nop
    jr         $ra
     nop
endlabel _patch_card

glabel _patch_card2
    lui        $at, %hi(s_PatchCardRa)
    sw         $ra, %lo(s_PatchCardRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x57
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    lw         $v0, 0x16C($v0)
    nop
    lw         $v1, 0x9C8($v0)
    lui        $t2, %hi(_wait_start)
    addiu      $t2, $t2, %lo(_wait_start)
    lui        $t1, %hi(_patch_card)
    addiu      $t1, $t1, %lo(_patch_card)
  .L_patch_card2_1:
    lw         $t0, 0x0($t2)
    nop
    sw         $t0, 0x9C8($v0)
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .L_patch_card2_1
     addiu     $v0, $v0, 0x4
    jal        FlushCache
     nop
    lui        $ra, %hi(s_PatchCardRa)
    lw         $ra, %lo(s_PatchCardRa)($ra)
    nop
    jr         $ra
     nop
endlabel _patch_card2

glabel _copy_memcard_patch
    ori        $v0, $zero, 0xDF80
    lui        $t2, %hi(_patch_wait_start)
    addiu      $t2, $t2, %lo(_patch_wait_start)
    lui        $t1, %hi(_dsr_start)
    addiu      $t1, $t1, %lo(_dsr_start)
  .L_copy_memcard_patch_1:
    lw         $v1, 0x0($t2)
    nop
    sw         $v1, 0x0($v0)
    addiu      $t2, $t2, 0x4
    bne        $t2, $t1, .L_copy_memcard_patch_1
     addiu     $v0, $v0, 0x4
    jr         $ra
     nop
endlabel _copy_memcard_patch

.section .bss, "wa", @nobits

/* The return address of _patch_card and _patch_card2. */
dlabel s_PatchCardRa, local
    .space 4
enddlabel s_PatchCardRa
