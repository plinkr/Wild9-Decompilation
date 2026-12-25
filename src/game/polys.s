/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * The textured mesh builder (POLY_GT3 and POLY_GT4), handwritten. Called by
 * WorldRenderModel: $a0 is the end of the free primitive buffer, $a1 the MeshNode,
 * $a2 the colours. It builds downwards from $a0 and returns the last primitive
 * written, or $a0 if none.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel MeshDrawTextured
    addiu      $sp, $sp, -0x1C
    sw         $s0, 0x18($sp)
    sw         $s1, 0x14($sp)
    sw         $s2, 0x10($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x8($sp)
    sw         $s5, 0x4($sp)
    sw         $s6, 0x0($sp)
    addiu      $t2, $zero, -0x1
    lui        $s4, (0xFFFF0000 >> 16)
    lui        $at, %hi(g_Screen)
    ori        $at, $at, %lo(g_Screen)
    lw         $t5, 0xC($at)
    lw         $t6, 0x18($at)
    sll        $t4, $t5, 16
    and        $t5, $t5, $s4
    lw         $t8, 0x24($a1)
    lw         $t7, 0x1C($a1)
    addiu      $s5, $t8, 0x0
    lwc2       $1, 0x28($a1)
    ori        $t1, $zero, 0x7
  .LMeshDrawTextured_1:
    mtc2       $s5, $0
    addiu      $t1, $t1, -0x1
    ori        $t3, $zero, 0x0
    rtps
    andi       $at, $t1, 0x1
    bnez       $at, .LMeshDrawTextured_2
     sll       $s5, $t8, 16
    sll        $s5, $t7, 16
  .LMeshDrawTextured_2:
    andi       $at, $t1, 0x2
    srl        $s5, $s5, 16
    bnez       $at, .LMeshDrawTextured_3
     and       $t0, $t8, $s4
    and        $t0, $t7, $s4
  .LMeshDrawTextured_3:
    mfc2       $s6, $14
    or         $s5, $s5, $t0
    slti       $at, $s6, 0x0
    slt        $t0, $t5, $s6
    sll        $at, $at, 2
    sll        $t0, $t0, 3
    or         $t3, $t3, $at
    or         $t3, $t3, $t0
    sll        $s6, $s6, 16
    slti       $at, $s6, 0x0
    slt        $t0, $t4, $s6
    or         $t3, $t3, $at
    mfc2       $s6, $27
    sll        $t0, $t0, 1
    slti       $at, $s6, 0x0
    or         $t3, $t3, $t0
    sll        $at, $at, 4
    slt        $t0, $t6, $s6
    or         $t3, $t3, $at
    sll        $t0, $t0, 5
    addi       $at, $t1, -0x3
    or         $t3, $t3, $t0
    bnez       $at, .LMeshDrawTextured_4
     and       $t2, $t2, $t3
    lwc2       $1, 0x20($a1)
  .LMeshDrawTextured_4:
    beqz       $t2, .LMeshDrawTextured_5
     nop
    bgez       $t1, .LMeshDrawTextured_1
     nop
    b          .LMeshDrawTextured_6
     nop
  .LMeshDrawTextured_5:
    lui        $s6, %hi(g_CurOt)
    ori        $s6, $s6, %lo(g_CurOt)
    lw         $s6, 0x0($s6)
    lui        $t9, (0xFFFFFF >> 16)
    ori        $t9, $t9, (0xFFFFFF & 0xFFFF)
    lui        $at, %hi(g_Screen)
    ori        $at, $at, %lo(g_Screen)
    lh         $s1, 0xE($at)
    lh         $s0, 0xC($at)
    sll        $s1, $s1, 16
    or         $s0, $s0, $s1
    lui        $s1, (0x80008000 >> 16)
    ori        $s1, $s1, (0x80008000 & 0xFFFF)
    lui        $s2, (0x40004000 >> 16)
    ori        $s2, $s2, (0x40004000 & 0xFFFF)
    lh         $s5, 0xE($a1)
    lw         $a3, 0x10($a1)
    beqz       $s5, .LMeshDrawTextured_7
     lui       $t8, (0x9000000 >> 16)
    addiu      $a0, $a0, -0x28
  .LMeshDrawTextured_8:
    lwc2       $0, 0x0($a3)
    lwc2       $1, 0x4($a3)
    lwc2       $2, 0xC($a3)
    lwc2       $3, 0x10($a3)
    lwc2       $4, 0x18($a3)
    lwc2       $5, 0x1C($a3)
    addi       $s5, $s5, -0x1
    nop
    rtpt
    lhu        $t7, 0x0($a2)
    lhu        $t6, 0x2($a2)
    lhu        $t5, 0x4($a2)
    lhu        $t1, 0x1E($a3)
    lw         $t2, 0x14($a3)
    sll        $t0, $t7, 5
    sll        $at, $t7, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    nclip
    lbu        $at, 0x6($a3)
    sh         $t1, 0x24($a0)
    andi       $at, $at, 0x2
    bnez       $at, .LMeshDrawTextured_9
     nop
    mfc2       $at, $24
    nop
    blez       $at, .LMeshDrawTextured_10
  .LMeshDrawTextured_9:
     addiu     $a2, $a2, 0x6
    mfc2       $t0, $12
    mfc2       $s4, $13
    and        $at, $t0, $s1
    mfc2       $t3, $14
    and        $at, $s4, $at
    sw         $t0, 0x8($a0)
    and        $at, $t3, $at
    sub        $t0, $s0, $t0
    bnez       $at, .LMeshDrawTextured_10
     and       $t0, $t0, $s2
    sw         $s4, 0x14($a0)
    sub        $s4, $s0, $s4
    sub        $at, $s0, $t3
    and        $t0, $s4, $t0
    and        $t0, $at, $t0
    sw         $t3, 0x20($a0)
    bnez       $t0, .LMeshDrawTextured_10
     sll       $t0, $t6, 5
    sll        $at, $t6, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    sw         $t2, 0x18($a0)
    avsz3
    sll        $t0, $t5, 5
    sll        $at, $t5, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    lbu        $t2, 0x6($a3)
    mfc2       $s4, $7
    andi       $t2, $t2, 0x4
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawTextured_10
     sll       $s4, $s4, 2
    beqz       $t2, .LMeshDrawTextured_11
     lui       $t2, (0x34000000 >> 16)
    lui        $t2, (0x36000000 >> 16)
  .LMeshDrawTextured_11:
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    mtc2       $t2, $6
    add        $s4, $s4, $s6
    and        $at, $a0, $t9
    dpct
    lw         $t0, 0x0($s4)
    lw         $t3, 0x8($a3)
    sw         $at, 0x0($s4)
    or         $t0, $t0, $t8
    sw         $t3, 0xC($a0)
    sw         $t0, 0x0($a0)
    swc2       $20, 0x4($a0)
    swc2       $21, 0x10($a0)
    swc2       $22, 0x1C($a0)
    addiu      $a0, $a0, -0x28
  .LMeshDrawTextured_10:
    bnez       $s5, .LMeshDrawTextured_8
     addiu     $a3, $a3, 0x20
    addiu      $a0, $a0, 0x28
  .LMeshDrawTextured_7:
    lh         $s5, 0xA($a1)
    lh         $at, 0xE($a1)
    nop
    sub        $s5, $s5, $at
    beqz       $s5, .LMeshDrawTextured_6
     lui       $t8, (0xC000000 >> 16)
    addiu      $a0, $a0, -0x34
  .LMeshDrawTextured_12:
    lwc2       $0, 0x0($a3)
    lwc2       $1, 0x4($a3)
    lwc2       $2, 0xC($a3)
    lwc2       $3, 0x10($a3)
    lwc2       $4, 0x18($a3)
    lwc2       $5, 0x1C($a3)
    lbu        $s3, 0x6($a3)
    addi       $s5, $s5, -0x1
    rtpt
    addiu      $a2, $a2, 0x8
    lw         $t3, 0x8($a3)
    lw         $t2, 0x14($a3)
    lhu        $t1, 0x1E($a3)
    lhu        $at, 0x26($a3)
    sw         $t3, 0xC($a0)
    sw         $t2, 0x18($a0)
    nclip
    sh         $at, 0x30($a0)
    andi       $at, $s3, 0x4
    sh         $t1, 0x24($a0)
    beqz       $at, .LMeshDrawTextured_13
     lui       $t2, (0x3C000000 >> 16)
    lui        $t2, (0x3E000000 >> 16)
  .LMeshDrawTextured_13:
    mfc2       $at, $24
    mfc2       $t0, $12
    neg        $at, $at
    lwc2       $0, 0x20($a3)
    lwc2       $1, 0x24($a3)
    srl        $at, $at, 30
    or         $s3, $s3, $at
    rtps
    sw         $t0, 0x8($a0)
    andi       $at, $s3, 0x2
    bnez       $at, .LMeshDrawTextured_14
     nclip
    mfc2       $at, $24
    nop
    bgez       $at, .LMeshDrawTextured_15
  .LMeshDrawTextured_14:
     mfc2      $s4, $12
    mfc2       $t3, $13
    mfc2       $t1, $14
    sw         $s4, 0x14($a0)
    sw         $t3, 0x20($a0)
    sw         $t1, 0x2C($a0)
    and        $at, $t0, $s1
    and        $at, $s4, $at
    and        $at, $t3, $at
    and        $at, $t1, $at
    bnez       $at, .LMeshDrawTextured_15
     sub       $t0, $s0, $t0
    sub        $s4, $s0, $s4
    sub        $t3, $s0, $t3
    sub        $t1, $s0, $t1
    and        $t0, $t0, $s2
    and        $t0, $s4, $t0
    and        $t0, $t3, $t0
    and        $t0, $t1, $t0
    bnez       $t0, .LMeshDrawTextured_15
     avsz4
    mfc2       $s4, $7
    nop
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawTextured_15
     sll       $s4, $s4, 2
    add        $s4, $s4, $s6
    lw         $t0, 0x0($s4)
    and        $at, $a0, $t9
    or         $t0, $t0, $t8
    sw         $at, 0x0($s4)
    sw         $t0, 0x0($a0)
    lhu        $t4, -0x2($a2)
    lhu        $t5, -0x4($a2)
    lhu        $t6, -0x6($a2)
    lhu        $t7, -0x8($a2)
    sll        $t0, $t4, 5
    sll        $at, $t4, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t4, $t4, 0x7C00
    or         $at, $at, $t0
    sll        $t4, $t4, 8
    or         $t4, $t4, $at
    sll        $t0, $t5, 5
    sll        $at, $t5, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    sll        $t0, $t6, 5
    sll        $at, $t6, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    sll        $t0, $t7, 5
    sll        $at, $t7, 2
    andi       $t0, $t0, 0x7C00
    andi       $at, $at, 0x7C
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    or         $t4, $t4, $t2
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    mtc2       $t4, $6
    nop
    nop
    dpct
    swc2       $20, 0x4($a0)
    swc2       $21, 0x10($a0)
    swc2       $22, 0x1C($a0)
    nop
    nop
    dpcs
    swc2       $22, 0x28($a0)
    addiu      $a0, $a0, -0x34
  .LMeshDrawTextured_15:
    bnez       $s5, .LMeshDrawTextured_12
     addiu     $a3, $a3, 0x28
    addiu      $a0, $a0, 0x34
  .LMeshDrawTextured_6:
    lw         $s0, 0x18($sp)
    lw         $s1, 0x14($sp)
    lw         $s2, 0x10($sp)
    lw         $s3, 0xC($sp)
    lw         $s4, 0x8($sp)
    lw         $s5, 0x4($sp)
    lw         $s6, 0x0($sp)
    addiu      $sp, $sp, 0x1C
    jr         $ra
     addiu     $v0, $a0, 0x0
endlabel MeshDrawTextured
