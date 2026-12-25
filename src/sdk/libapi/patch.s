/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBAPI PATCH.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel EnablePAD
    lui        $t1, %hi(s_EnablePadFunc)
    lw         $t1, %lo(s_EnablePadFunc)($t1)
    nop
    jr         $t1
     nop
endlabel EnablePAD

glabel DisablePAD
    lui        $t1, %hi(s_DisablePadFunc)
    lw         $t1, %lo(s_DisablePadFunc)($t1)
    nop
    jr         $t1
     nop
endlabel DisablePAD

glabel _patch_pad
    lui        $at, %hi(s_PatchPadRa)
    sw         $ra, %lo(s_PatchPadRa)($at)
    jal        EnterCriticalSection
     nop
    addiu      $t1, $zero, 0x57
    addiu      $t2, $zero, 0xB0
    jalr       $t2
     nop
    lw         $v0, 0x16C($v0)
    addiu      $t1, $zero, 0xB
    addi       $v1, $v0, 0x884
    lui        $at, %hi(s_EnablePadFunc)
    sw         $v1, %lo(s_EnablePadFunc)($at)
    addi       $v1, $v0, 0x894
    lui        $at, %hi(s_DisablePadFunc)
    sw         $v1, %lo(s_DisablePadFunc)($at)
  .L_patch_pad_1:
    sw         $zero, 0x594($v0)
    addiu      $v0, $v0, 0x4
    addiu      $t1, $t1, -0x1
    bnez       $t1, .L_patch_pad_1
     nop
    jal        FlushCache
     nop
    lui        $ra, %hi(s_PatchPadRa)
    lw         $ra, %lo(s_PatchPadRa)($ra)
    nop
    jr         $ra
     nop
endlabel _patch_pad

.section .bss, "wa", @nobits

dlabel s_PatchPadRa, local
    .space 4
enddlabel s_PatchPadRa

/* Not used. */
    .space 4

/* The kernel's functions EnablePAD and DisablePAD jump to. */
dlabel s_EnablePadFunc, local
    .space 4
enddlabel s_EnablePadFunc

dlabel s_DisablePadFunc, local
    .space 4
enddlabel s_DisablePadFunc
