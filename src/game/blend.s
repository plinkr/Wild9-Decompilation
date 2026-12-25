/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * Handwritten. Two more mesh builders with the arguments and the result of
 * MeshDrawTextured: MeshDrawWireframe draws the edges (polylines ended by 0x55555555),
 * MeshDrawGouraud untextured gouraud polygons. GTE and fixed point helpers. The key
 * functions of EntityAnimTick: ExpandKeyRot (rotations) and ExpandKeyTrans
 * (translation) expand one key, those after each blend two.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel MeshDrawWireframe
    addiu      $sp, $sp, -0x1C
    sw         $s0, 0x18($sp)
    sw         $s1, 0x14($sp)
    sw         $s2, 0x10($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x8($sp)
    sw         $s5, 0x4($sp)
    sw         $s6, 0x0($sp)
    lui        $s6, %hi(g_CurOt)
    ori        $s6, $s6, %lo(g_CurOt)
    lw         $s6, 0x0($s6)
    lui        $t9, (0xFFFFFF >> 16)
    ori        $t9, $t9, (0xFFFFFF & 0xFFFF)
    lui        $s0, (0xF00140 >> 16)
    ori        $s0, $s0, (0xF00140 & 0xFFFF)
    lui        $s1, (0x80008000 >> 16)
    ori        $s1, $s1, (0x80008000 & 0xFFFF)
    lui        $s2, (0x40004000 >> 16)
    ori        $s2, $s2, (0x40004000 & 0xFFFF)
    lh         $s5, 0xE($a1)
    lw         $a3, 0x10($a1)
    beqz       $s5, .LMeshDrawWireframe_1
     lui       $t8, (0x6000000 >> 16)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawWireframe_2:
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
    sll        $at, $t7, 2
    sll        $t0, $t7, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    nclip
    lbu        $at, 0x6($a3)
    nop
    andi       $at, $at, 0x2
    bnez       $at, .LMeshDrawWireframe_3
     nop
    mfc2       $at, $24
    nop
    blez       $at, .LMeshDrawWireframe_4
  .LMeshDrawWireframe_3:
     addiu     $a2, $a2, 0x6
    mfc2       $t0, $12
    mfc2       $s4, $13
    and        $at, $t0, $s1
    mfc2       $t3, $14
    and        $at, $s4, $at
    sw         $t0, 0x8($a0)
    sw         $t0, 0x14($a0)
    and        $at, $t3, $at
    sub        $t0, $s0, $t0
    bnez       $at, .LMeshDrawWireframe_4
     and       $t0, $t0, $s2
    sw         $s4, 0xC($a0)
    sub        $s4, $s0, $s4
    sub        $at, $s0, $t3
    and        $t0, $s4, $t0
    and        $t0, $at, $t0
    sw         $t3, 0x10($a0)
    bnez       $t0, .LMeshDrawWireframe_4
     sll       $at, $t6, 2
    sll        $t0, $t6, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    avsz3
    sll        $at, $t5, 2
    sll        $t0, $t5, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    lbu        $t2, 0x6($a3)
    mfc2       $s4, $7
    andi       $t2, $t2, 0x4
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawWireframe_4
     sll       $s4, $s4, 2
    beqz       $t2, .LMeshDrawWireframe_5
     lui       $t2, (0x4C000000 >> 16)
  .LMeshDrawWireframe_5:
    mtc2       $t2, $6
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    add        $s4, $s4, $s6
    and        $at, $a0, $t9
    dpct
    lw         $t0, 0x0($s4)
    lw         $t3, 0x8($a3)
    sw         $at, 0x0($s4)
    or         $t0, $t0, $t8
    sw         $t0, 0x0($a0)
    swc2       $20, 0x4($a0)
    lui        $at, (0x55555555 >> 16)
    ori        $at, $at, (0x55555555 & 0xFFFF)
    sw         $at, 0x18($a0)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawWireframe_4:
    bnez       $s5, .LMeshDrawWireframe_2
     addiu     $a3, $a3, 0x20
    addiu      $a0, $a0, 0x1C
  .LMeshDrawWireframe_1:
    lh         $s5, 0xA($a1)
    lh         $at, 0xE($a1)
    nop
    sub        $s5, $s5, $at
    beqz       $s5, .LMeshDrawWireframe_6
     lui       $t8, (0x6000000 >> 16)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawWireframe_7:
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
    sll        $at, $t7, 2
    sll        $t0, $t7, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    nclip
    lbu        $at, 0x6($a3)
    nop
    andi       $at, $at, 0x2
    bnez       $at, .LMeshDrawWireframe_8
     nop
    mfc2       $at, $24
    nop
    blez       $at, .LMeshDrawWireframe_9
  .LMeshDrawWireframe_8:
     addiu     $a2, $a2, 0x8
    sll        $at, $t6, 2
    sll        $t0, $t6, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    mfc2       $t0, $12
    mfc2       $s4, $13
    mfc2       $t3, $14
    sw         $t0, 0x8($a0)
    sw         $s4, 0xC($a0)
    sw         $t3, 0x14($a0)
    and        $at, $t0, $s1
    and        $at, $t3, $at
    and        $at, $s4, $at
    sub        $t0, $s0, $t0
    sub        $s4, $s0, $s4
    sub        $t3, $s0, $t3
    and        $t0, $t0, $s2
    and        $t0, $s4, $t0
    and        $t3, $t3, $t0
    addu       $s4, $at, $zero
    lwc2       $0, 0x20($a3)
    lwc2       $1, 0x24($a3)
    nop
    nop
    rtps
    sll        $at, $t5, 2
    sll        $t0, $t5, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    lhu        $t4, 0x6($a2)
    lhu        $t1, 0x26($a3)
    lbu        $t2, 0x6($a3)
    mfc2       $at, $14
    nop
    sw         $at, 0x10($a0)
    and        $s4, $at, $s4
    sub        $at, $s0, $at
    bnez       $s4, .LMeshDrawWireframe_9
     and       $t3, $at, $t3
    bnez       $t3, .LMeshDrawWireframe_9
     andi      $t2, $t2, 0x4
    beqz       $t2, .LMeshDrawWireframe_10
     lui       $t2, (0x4C000000 >> 16)
  .LMeshDrawWireframe_10:
    avsz4
    sll        $at, $t4, 2
    sll        $t0, $t4, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t4, $t4, 0x7C00
    or         $at, $at, $t0
    sll        $t4, $t4, 8
    or         $t4, $t4, $at
    mfc2       $s4, $7
    nop
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawWireframe_9
     sll       $s4, $s4, 2
    or         $t2, $t2, $t4
    addu       $t4, $s4, $zero
    mtc2       $t2, $6
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    add        $s4, $s4, $s6
    and        $at, $a0, $t9
    dpct
    lw         $t0, 0x0($s4)
    sw         $at, 0x0($s4)
    or         $t0, $t0, $t8
    sw         $t0, 0x0($a0)
    swc2       $20, 0x4($a0)
    lui        $at, (0x55555555 >> 16)
    ori        $at, $at, (0x55555555 & 0xFFFF)
    sw         $at, 0x18($a0)
    nop
    nop
    dpcs
    lw         $t3, 0x8($a3)
    nop
    addiu      $a0, $a0, -0x10
    lw         $at, 0x14($a0)
    lui        $t0, (0x4C000000 >> 16)
    xor        $at, $at, $t0
    lui        $t0, (0x40000000 >> 16)
    or         $t0, $t0, $at
    sw         $t0, 0x4($a0)
    lw         $at, 0x18($a0)
    nop
    sw         $at, 0x8($a0)
    lw         $at, 0x24($a0)
    nop
    sw         $at, 0xC($a0)
    add        $s4, $t4, $s6
    and        $at, $a0, $t9
    lw         $t0, 0x0($s4)
    sw         $at, 0x0($s4)
    lui        $at, (0x3000000 >> 16)
    or         $t0, $t0, $at
    sw         $t0, 0x0($a0)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawWireframe_9:
    bnez       $s5, .LMeshDrawWireframe_7
     addiu     $a3, $a3, 0x28
    addiu      $a0, $a0, 0x1C
  .LMeshDrawWireframe_6:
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
endlabel MeshDrawWireframe

glabel MeshDrawGouraud
    addiu      $sp, $sp, -0x1C
    sw         $s0, 0x18($sp)
    sw         $s1, 0x14($sp)
    sw         $s2, 0x10($sp)
    sw         $s3, 0xC($sp)
    sw         $s4, 0x8($sp)
    sw         $s5, 0x4($sp)
    sw         $s6, 0x0($sp)
    lui        $s6, %hi(g_CurOt)
    ori        $s6, $s6, %lo(g_CurOt)
    lw         $s6, 0x0($s6)
    lui        $t9, (0xFFFFFF >> 16)
    ori        $t9, $t9, (0xFFFFFF & 0xFFFF)
    lui        $s0, (0xF00140 >> 16)
    ori        $s0, $s0, (0xF00140 & 0xFFFF)
    lui        $s1, (0x80008000 >> 16)
    ori        $s1, $s1, (0x80008000 & 0xFFFF)
    lui        $s2, (0x40004000 >> 16)
    ori        $s2, $s2, (0x40004000 & 0xFFFF)
    lh         $s5, 0xE($a1)
    lw         $a3, 0x10($a1)
    beqz       $s5, .LMeshDrawGouraud_1
     lui       $t8, (0x6000000 >> 16)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawGouraud_2:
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
    sll        $at, $t7, 2
    sll        $t0, $t7, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    nclip
    lbu        $at, 0x6($a3)
    nop
    andi       $at, $at, 0x2
    bnez       $at, .LMeshDrawGouraud_3
     nop
    mfc2       $at, $24
    nop
    blez       $at, .LMeshDrawGouraud_4
  .LMeshDrawGouraud_3:
     addiu     $a2, $a2, 0x6
    mfc2       $t0, $12
    mfc2       $s4, $13
    and        $at, $t0, $s1
    mfc2       $t3, $14
    and        $at, $s4, $at
    sw         $t0, 0x8($a0)
    and        $at, $t3, $at
    sub        $t0, $s0, $t0
    bnez       $at, .LMeshDrawGouraud_4
     and       $t0, $t0, $s2
    sw         $s4, 0x10($a0)
    sub        $s4, $s0, $s4
    sub        $at, $s0, $t3
    and        $t0, $s4, $t0
    and        $t0, $at, $t0
    sw         $t3, 0x18($a0)
    bnez       $t0, .LMeshDrawGouraud_4
     sll       $at, $t6, 2
    sll        $t0, $t6, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    srl        $t2, $t5, 15
    avsz3
    sll        $at, $t5, 2
    sll        $t0, $t5, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    lbu        $t2, 0x6($a3)
    mfc2       $s4, $7
    andi       $t2, $t2, 0x4
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawGouraud_4
     sll       $s4, $s4, 2
    beqz       $t2, .LMeshDrawGouraud_5
     lui       $t2, (0x30000000 >> 16)
  .LMeshDrawGouraud_5:
    mtc2       $t2, $6
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    add        $s4, $s4, $s6
    and        $at, $a0, $t9
    dpct
    lw         $t0, 0x0($s4)
    lw         $t3, 0x8($a3)
    sw         $at, 0x0($s4)
    or         $t0, $t0, $t8
    sw         $t0, 0x0($a0)
    swc2       $20, 0x4($a0)
    swc2       $21, 0xC($a0)
    swc2       $22, 0x14($a0)
    addiu      $a0, $a0, -0x1C
  .LMeshDrawGouraud_4:
    bnez       $s5, .LMeshDrawGouraud_2
     addiu     $a3, $a3, 0x20
    addiu      $a0, $a0, 0x1C
  .LMeshDrawGouraud_1:
    lh         $s5, 0xA($a1)
    lh         $at, 0xE($a1)
    nop
    sub        $s5, $s5, $at
    beqz       $s5, .LMeshDrawGouraud_6
     lui       $t8, (0x8000000 >> 16)
    addiu      $a0, $a0, -0x24
  .LMeshDrawGouraud_7:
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
    sll        $at, $t7, 2
    sll        $t0, $t7, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t7, $t7, 0x7C00
    or         $at, $at, $t0
    sll        $t7, $t7, 8
    or         $t7, $t7, $at
    nclip
    lbu        $at, 0x6($a3)
    nop
    andi       $at, $at, 0x2
    bnez       $at, .LMeshDrawGouraud_8
     nop
    mfc2       $at, $24
    nop
    blez       $at, .LMeshDrawGouraud_9
  .LMeshDrawGouraud_8:
     addiu     $a2, $a2, 0x8
    sll        $at, $t6, 2
    sll        $t0, $t6, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t6, $t6, 0x7C00
    or         $at, $at, $t0
    sll        $t6, $t6, 8
    or         $t6, $t6, $at
    mfc2       $t0, $12
    mfc2       $s4, $13
    mfc2       $t3, $14
    sw         $t0, 0x8($a0)
    sw         $s4, 0x10($a0)
    sw         $t3, 0x18($a0)
    and        $at, $t0, $s1
    and        $at, $t3, $at
    and        $at, $s4, $at
    sub        $t0, $s0, $t0
    sub        $s4, $s0, $s4
    sub        $t3, $s0, $t3
    and        $t0, $t0, $s2
    and        $t0, $s4, $t0
    and        $t3, $t3, $t0
    addu       $s4, $at, $zero
    lwc2       $0, 0x20($a3)
    lwc2       $1, 0x24($a3)
    nop
    nop
    rtps
    sll        $at, $t5, 2
    sll        $t0, $t5, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t5, $t5, 0x7C00
    or         $at, $at, $t0
    sll        $t5, $t5, 8
    or         $t5, $t5, $at
    lhu        $t4, 0x6($a2)
    lhu        $t1, 0x26($a3)
    lbu        $t2, 0x6($a3)
    mfc2       $at, $14
    nop
    sw         $at, 0x20($a0)
    and        $s4, $at, $s4
    sub        $at, $s0, $at
    bnez       $s4, .LMeshDrawGouraud_9
     and       $t3, $at, $t3
    bnez       $t3, .LMeshDrawGouraud_9
     andi      $t2, $t2, 0x4
    beqz       $t2, .LMeshDrawGouraud_10
     lui       $t2, (0x38000000 >> 16)
  .LMeshDrawGouraud_10:
    avsz4
    sll        $at, $t4, 2
    sll        $t0, $t4, 5
    andi       $at, $at, 0x7C
    andi       $t0, $t0, 0x7C00
    andi       $t4, $t4, 0x7C00
    or         $at, $at, $t0
    sll        $t4, $t4, 8
    or         $t4, $t4, $at
    mfc2       $s4, $7
    nop
    slti       $at, $s4, 0x3E0
    beqz       $at, .LMeshDrawGouraud_9
     sll       $s4, $s4, 2
    or         $t2, $t2, $t4
    mtc2       $t2, $6
    mtc2       $t7, $20
    mtc2       $t6, $21
    mtc2       $t5, $22
    add        $s4, $s4, $s6
    and        $at, $a0, $t9
    dpct
    lw         $t0, 0x0($s4)
    sw         $at, 0x0($s4)
    or         $t0, $t0, $t8
    sw         $t0, 0x0($a0)
    swc2       $20, 0x4($a0)
    swc2       $21, 0xC($a0)
    swc2       $22, 0x14($a0)
    nop
    nop
    dpcs
    lw         $t3, 0x8($a3)
    nop
    swc2       $20, 0x1C($a0)
    addiu      $a0, $a0, -0x24
  .LMeshDrawGouraud_9:
    bnez       $s5, .LMeshDrawGouraud_7
     addiu     $a3, $a3, 0x28
    addiu      $a0, $a0, 0x24
  .LMeshDrawGouraud_6:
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
endlabel MeshDrawGouraud

glabel RotateVectorLarge
    lw         $t0, 0x0($a0)
    lw         $t1, 0x4($a0)
    lw         $t2, 0x8($a0)
    sra        $t3, $t0, 15
    sra        $t4, $t1, 15
    sra        $t5, $t2, 15
    mtc2       $t3, $9
    mtc2       $t4, $10
    mtc2       $t5, $11
    nop
    nop
    mvmva      0, 0, 3, 3, 0
    andi       $t0, $t0, 0x7FFF
    andi       $t1, $t1, 0x7FFF
    andi       $t2, $t2, 0x7FFF
    mfc2       $t3, $25
    mfc2       $t4, $26
    mfc2       $t5, $27
    mtc2       $t0, $9
    mtc2       $t1, $10
    mtc2       $t2, $11
    nop
    nop
    mvmva      1, 0, 3, 3, 0
    sll        $t3, $t3, 3
    sll        $t4, $t4, 3
    sll        $t5, $t5, 3
    mfc2       $t0, $25
    mfc2       $t1, $26
    mfc2       $t2, $27
    addu       $t0, $t0, $t3
    addu       $t1, $t1, $t4
    addu       $t2, $t2, $t5
    sw         $t0, 0x0($a1)
    sw         $t1, 0x4($a1)
    sw         $t2, 0x8($a1)
    jr         $ra
     addu      $v0, $a1, $zero
endlabel RotateVectorLarge

glabel GteSetDepthScales
    ctc2       $a0, $29
    ctc2       $a1, $30
    lui        $a1, %hi(g_DepthCueCoeffs)
    ori        $a1, $a1, %lo(g_DepthCueCoeffs)
    lw         $t0, 0x0($a1)
    lw         $t1, 0x4($a1)
    ctc2       $t0, $27
    ctc2       $t1, $28
    jr         $ra
     nop
endlabel GteSetDepthScales

glabel FixedMulShift
    mult       $a0, $a1
    addiu      $at, $zero, 0x20
    nop
    sub        $at, $at, $a2
    mflo       $v0
    mfhi       $v1
    srlv       $v0, $v0, $a2
    sllv       $v1, $v1, $at
    jr         $ra
     or        $v0, $v0, $v1
endlabel FixedMulShift

glabel ExpandKeyRot
    lb         $t0, 0x1($a0)
    lb         $t1, 0x2($a0)
    lb         $t2, 0x3($a0)
    lb         $t3, 0x4($a0)
    lb         $t4, 0x5($a0)
    lb         $t5, 0x6($a0)
    lb         $t6, 0x7($a0)
    lb         $t7, 0x8($a0)
    lb         $t8, 0x9($a0)
    sll        $t0, $t0, 5
    sll        $t1, $t1, 5
    sll        $t2, $t2, 5
    sh         $t0, 0x0($a2)
    sh         $t1, 0x2($a2)
    sh         $t2, 0x4($a2)
    sll        $t3, $t3, 5
    sll        $t4, $t4, 5
    sll        $t5, $t5, 5
    sh         $t4, 0x8($a2)
    sh         $t5, 0xA($a2)
    sh         $t3, 0x6($a2)
    sll        $t6, $t6, 5
    sll        $t7, $t7, 5
    sll        $t8, $t8, 5
    sh         $t6, 0xC($a2)
    sh         $t7, 0xE($a2)
    jr         $ra
     sh        $t8, 0x10($a2)
endlabel ExpandKeyRot

glabel BlendKeyRotHalf
    lb         $t0, 0x1($a0)
    lb         $t1, 0x2($a0)
    lb         $t2, 0x3($a0)
    lb         $t3, 0x1($a1)
    lb         $t4, 0x2($a1)
    lb         $t5, 0x3($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 4
    sll        $t1, $t1, 4
    sll        $t2, $t2, 4
    sh         $t0, 0x0($a2)
    sh         $t1, 0x2($a2)
    sh         $t2, 0x4($a2)
    lb         $t0, 0x4($a0)
    lb         $t1, 0x5($a0)
    lb         $t2, 0x6($a0)
    lb         $t3, 0x4($a1)
    lb         $t4, 0x5($a1)
    lb         $t5, 0x6($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 4
    sll        $t1, $t1, 4
    sll        $t2, $t2, 4
    sh         $t0, 0x6($a2)
    sh         $t1, 0x8($a2)
    sh         $t2, 0xA($a2)
    lb         $t0, 0x7($a0)
    lb         $t1, 0x8($a0)
    lb         $t2, 0x9($a0)
    lb         $t3, 0x7($a1)
    lb         $t4, 0x8($a1)
    lb         $t5, 0x9($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 4
    sll        $t1, $t1, 4
    sll        $t2, $t2, 4
    sh         $t0, 0xC($a2)
    sh         $t1, 0xE($a2)
    jr         $ra
     sh        $t2, 0x10($a2)
endlabel BlendKeyRotHalf

glabel BlendKeyRotThreeQuarters
    add        $at, $a0, $zero
    add        $a0, $a1, $zero
    add        $a1, $at, $zero
alabel BlendKeyRotQuarter
    lb         $t3, 0x1($a0)
    lb         $t4, 0x2($a0)
    lb         $t5, 0x3($a0)
    lb         $t0, 0x1($a1)
    lb         $t1, 0x2($a1)
    lb         $t2, 0x3($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 3
    sll        $t1, $t1, 3
    sll        $t2, $t2, 3
    sh         $t0, 0x0($a2)
    sh         $t1, 0x2($a2)
    sh         $t2, 0x4($a2)
    lb         $t3, 0x4($a0)
    lb         $t4, 0x5($a0)
    lb         $t5, 0x6($a0)
    lb         $t0, 0x4($a1)
    lb         $t1, 0x5($a1)
    lb         $t2, 0x6($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 3
    sll        $t1, $t1, 3
    sll        $t2, $t2, 3
    sh         $t0, 0x6($a2)
    sh         $t1, 0x8($a2)
    sh         $t2, 0xA($a2)
    lb         $t3, 0x7($a0)
    lb         $t4, 0x8($a0)
    lb         $t5, 0x9($a0)
    lb         $t0, 0x7($a1)
    lb         $t1, 0x8($a1)
    lb         $t2, 0x9($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sll        $t0, $t0, 3
    sll        $t1, $t1, 3
    sll        $t2, $t2, 3
    sh         $t0, 0xC($a2)
    sh         $t1, 0xE($a2)
    jr         $ra
     sh        $t2, 0x10($a2)
endlabel BlendKeyRotThreeQuarters

glabel ExpandKeyTrans
    lh         $t0, 0xA($a0)
    lh         $t1, 0xC($a0)
    lh         $t2, 0xE($a0)
    sw         $t0, 0x14($a2)
    sw         $t1, 0x18($a2)
    jr         $ra
     sw        $t2, 0x1C($a2)
endlabel ExpandKeyTrans

glabel BlendKeyTransHalf
    lh         $t0, 0xA($a0)
    lh         $t1, 0xC($a0)
    lh         $t2, 0xE($a0)
    lh         $t3, 0xA($a1)
    lh         $t4, 0xC($a1)
    lh         $t5, 0xE($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sra        $t0, $t0, 1
    sra        $t1, $t1, 1
    sra        $t2, $t2, 1
    sw         $t0, 0x14($a2)
    sw         $t1, 0x18($a2)
    jr         $ra
     sw        $t2, 0x1C($a2)
endlabel BlendKeyTransHalf

glabel BlendKeyTransThreeQuarters
    add        $at, $a0, $zero
    add        $a0, $a1, $zero
    add        $a1, $at, $zero
alabel BlendKeyTransQuarter
    lh         $t3, 0xA($a0)
    lh         $t4, 0xC($a0)
    lh         $t5, 0xE($a0)
    lh         $t0, 0xA($a1)
    lh         $t1, 0xC($a1)
    lh         $t2, 0xE($a1)
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    add        $t0, $t0, $t3
    add        $t1, $t1, $t4
    add        $t2, $t2, $t5
    sra        $t0, $t0, 2
    sra        $t1, $t1, 2
    sra        $t2, $t2, 2
    sw         $t0, 0x14($a2)
    sw         $t1, 0x18($a2)
    jr         $ra
     sw        $t2, 0x1C($a2)
endlabel BlendKeyTransThreeQuarters
