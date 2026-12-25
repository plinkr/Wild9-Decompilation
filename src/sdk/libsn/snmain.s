/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBSN SNMAIN.OBJ: SN Systems' start up code. The linker script defines its
 * segment symbols (scripts/link_units.py).
 * The names _ramsize and _stacksize are those of dcb_decomp src/main/main.c
 * (MIT, (c) 2026 ReGame Labs).
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel entrypoint
    lui        $v0, %hi(__sbss_start)
    addiu      $v0, $v0, %lo(__sbss_start)
    lui        $v1, %hi(__bss_end)
    addiu      $v1, $v1, %lo(__bss_end)
  .Lentrypoint_1:
    sw         $zero, 0x0($v0)
    addiu      $v0, $v0, 0x4
    sltu       $at, $v0, $v1
    bnez       $at, .Lentrypoint_1
     nop
    lui        $v0, %hi(_ramsize)
    lw         $v0, %lo(_ramsize)($v0)
    nop
    addi       $v0, $v0, -0x8
    lui        $t0, (0x80000000 >> 16)
    or         $sp, $v0, $t0
    lui        $a0, %hi(__bss_end)
    addiu      $a0, $a0, %lo(__bss_end)
    sll        $a0, $a0, 3
    srl        $a0, $a0, 3
    lui        $v1, %hi(_stacksize)
    lw         $v1, %lo(_stacksize)($v1)
    nop
    subu       $a1, $v0, $v1
    subu       $a1, $a1, $a0
    lui        $at, %hi(g_HeapSize)
    sw         $a1, %lo(g_HeapSize)($at)
    or         $a0, $a0, $t0
    lui        $at, %hi(g_HeapBase)
    sw         $a0, %lo(g_HeapBase)($at)
    lui        $at, %hi(s_EntryRa)
    sw         $ra, %lo(s_EntryRa)($at)
    lui        $gp, %hi(_gp)
    addiu      $gp, $gp, %lo(_gp)
    addu       $fp, $sp, $zero
    jal        InitHeap
     addi      $a0, $a0, 0x4
    lui        $ra, %hi(s_EntryRa)
    lw         $ra, %lo(s_EntryRa)($ra)
    nop
    jal        func_80010334
     nop
    break      0, 1
endlabel entrypoint

glabel __main
    lui        $t0, %hi(g_MainCalled)
    lw         $t0, %lo(g_MainCalled)($t0)
    addiu      $sp, $sp, -0x10
    sw         $s0, 0x4($sp)
    sw         $s1, 0x8($sp)
    sw         $ra, 0xC($sp)
    bnez       $t0, .L__main_1
     ori       $t0, $zero, 0x1
    lui        $at, %hi(g_MainCalled)
    sw         $t0, %lo(g_MainCalled)($at)
    lui        $s0, %hi(__text_start)
    addiu      $s0, $s0, %lo(__text_start)
    lui        $s1, (0x0 >> 16)
    addiu      $s1, $s1, 0x0
    beqz       $s1, .L__main_1
     nop
  .L__main_2:
    lw         $t0, 0x0($s0)
    addiu      $s0, $s0, 0x4
    jalr       $t0
     addiu     $s1, $s1, -0x1
    bnez       $s1, .L__main_2
     nop
  .L__main_1:
    lw         $ra, 0xC($sp)
    lw         $s1, 0x8($sp)
    lw         $s0, 0x4($sp)
    addiu      $sp, $sp, 0x10
    jr         $ra
     nop
endlabel __main

glabel __do_global_dtors
    lui        $t0, %hi(g_MainCalled)
    lw         $t0, %lo(g_MainCalled)($t0)
    addiu      $sp, $sp, -0x10
    sw         $s0, 0x4($sp)
    sw         $s1, 0x8($sp)
    sw         $ra, 0xC($sp)
    beqz       $t0, .L__do_global_dtors_1
     nop
    lui        $s0, %hi(__text_start)
    addiu      $s0, $s0, %lo(__text_start)
    lui        $s1, (0x0 >> 16)
    addiu      $s1, $s1, 0x0
    beqz       $s1, .L__do_global_dtors_1
     nop
  .L__do_global_dtors_2:
    lw         $t0, 0x0($s0)
    addiu      $s0, $s0, 0x4
    jalr       $t0
     addiu     $s1, $s1, -0x1
    bnez       $s1, .L__do_global_dtors_2
     nop
  .L__do_global_dtors_1:
    lw         $ra, 0xC($sp)
    lw         $s1, 0x8($sp)
    lw         $s0, 0x4($sp)
    addiu      $sp, $sp, 0x10
    jr         $ra
     nop
endlabel __do_global_dtors

.section .data, "wa"

/* Whether __main has run. */
dlabel g_MainCalled, global
    .word 0
enddlabel g_MainCalled

/* The heap, from the end of the bss to the stack. InitHeap gets its base + 4. */
dlabel g_HeapBase, global
    .word 0
enddlabel g_HeapBase

dlabel g_HeapSize, global
    .word 0
enddlabel g_HeapSize

/* The start and length of .text, .data and .bss, which nothing reads. */
    .word __text_start, __text_length
    .word __data_start, __data_length
    .word __bss_start, __bss_length

dlabel _stacksize, global
    .word 0x8000
enddlabel _stacksize

dlabel _ramsize, global
    .word 0x800000
enddlabel _ramsize

.section .sbss, "wa", @nobits
.align 2

dlabel s_EntryRa, local
    .space 4
enddlabel s_EntryRa
