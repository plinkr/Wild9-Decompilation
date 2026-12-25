/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * LIBGTE REG03.OBJ.
 */

.include "macro.inc"

.set noat
.set noreorder

.section .text, "ax"

glabel SetVertex0
    lwc2       $0, 0x0($a0)
    lwc2       $1, 0x4($a0)
    jr         $ra
     nop
endlabel SetVertex0

glabel SetVertex1
    lwc2       $2, 0x0($a0)
    lwc2       $3, 0x4($a0)
    jr         $ra
     nop
endlabel SetVertex1

glabel SetVertex2
    lwc2       $4, 0x0($a0)
    lwc2       $5, 0x4($a0)
    jr         $ra
     nop
endlabel SetVertex2

glabel SetVertexTri
    lwc2       $0, 0x0($a0)
    lwc2       $1, 0x4($a0)
    lwc2       $2, 0x0($a1)
    lwc2       $3, 0x4($a1)
    lwc2       $4, 0x0($a2)
    lwc2       $5, 0x4($a2)
    jr         $ra
     nop
endlabel SetVertexTri

glabel SetRGBfifo
    lwc2       $20, 0x0($a0)
    lwc2       $21, 0x0($a1)
    lwc2       $22, 0x0($a2)
    jr         $ra
     nop
endlabel SetRGBfifo

glabel SetIR123
    mtc2       $a0, $9
    mtc2       $a1, $10
    mtc2       $a2, $11
    jr         $ra
     nop
endlabel SetIR123

glabel SetIR0
    mtc2       $a0, $8
    jr         $ra
     nop
endlabel SetIR0

glabel SetSZfifo3
    mtc2       $a0, $17
    mtc2       $a1, $18
    mtc2       $a2, $19
    jr         $ra
     nop
endlabel SetSZfifo3

glabel SetSZfifo4
    mtc2       $a0, $16
    mtc2       $a1, $17
    mtc2       $a2, $18
    mtc2       $a3, $19
    jr         $ra
     nop
endlabel SetSZfifo4

glabel SetSXSYfifo
    mtc2       $a0, $12
    mtc2       $a1, $13
    mtc2       $a2, $14
    jr         $ra
     nop
endlabel SetSXSYfifo

glabel SetRii
    ctc2       $a0, $0
    ctc2       $a1, $2
    ctc2       $a2, $4
    jr         $ra
     nop
endlabel SetRii

glabel SetMAC123
    mtc2       $a0, $25
    mtc2       $a1, $26
    mtc2       $a2, $27
    jr         $ra
     nop
endlabel SetMAC123

glabel SetData32
    mtc2       $a0, $30
    jr         $ra
     nop
endlabel SetData32

glabel SetDQA
    ctc2       $a0, $27
    jr         $ra
     nop
endlabel SetDQA

glabel SetDQB
    ctc2       $a0, $28
    jr         $ra
     nop
endlabel SetDQB
