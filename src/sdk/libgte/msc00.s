/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBGTE MSC00.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

/* The version record of the library, which nothing reads. */
dlabel D_8005CE84, local
    .word 0x21097350
    .word 0x004242AD
enddlabel D_8005CE84

glabel InitGeom
    lui        $at, %hi(s_InitGeomRa)
    sw         $ra, %lo(s_InitGeomRa)($at)
    jal        _patch_gte
     nop
    lui        $ra, %hi(s_InitGeomRa)
    lw         $ra, %lo(s_InitGeomRa)($ra)
    nop
    mfc0       $v0, $12
    lui        $v1, (0x40000000 >> 16)
    or         $v0, $v0, $v1
    mtc0       $v0, $12
    nop
    addiu      $t0, $zero, 0x155
    ctc2       $t0, $29
    nop
    addiu      $t0, $zero, 0x100
    ctc2       $t0, $30
    nop
    addiu      $t0, $zero, 0x3E8
    ctc2       $t0, $26
    nop
    addiu      $t0, $zero, -0x1062
    ctc2       $t0, $27
    nop
    lui        $t0, (0x1400000 >> 16)
    ctc2       $t0, $28
    nop
    ctc2       $zero, $24
    ctc2       $zero, $25
    nop
    jr         $ra
     nop
endlabel InitGeom

.section .data, "wa"

dlabel s_InitGeomRa, local
    .word 0
enddlabel s_InitGeomRa
