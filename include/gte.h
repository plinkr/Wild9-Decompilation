// SPDX-License-Identifier: AGPL-3.0-or-later

// GTE (COP2) access for game code, written as the instruction sequences the
// game's binary shows: each address goes through $t4..$t6 first, and every
// command is preceded by two nops. The assembler knows no GTE mnemonics, so
// commands are emitted as words (encodings as in gte_macros.inc).

#ifndef WILD9_GTE_H
#define WILD9_GTE_H

#define GTE_MOVE_T4(r0) __asm__ volatile("move $12,%0" : : "r"(r0) : "$12")
#define GTE_MOVE_T5(r0) __asm__ volatile("move $13,%0" : : "r"(r0) : "$13")
#define GTE_MOVE_T6(r0) __asm__ volatile("move $14,%0" : : "r"(r0) : "$14")
#define GTE_MOVE_T7(r0) __asm__ volatile("move $15,%0" : : "r"(r0) : "$15")

// The $12-$15 ($t4-$t7) clobbers keep values that live across a command out
// of those registers, as RideObstaclesUpdate and func_8004C8F0 need.
#define GTE_CMD(word)                                                          \
    __asm__ volatile("nop\n\tnop\n\t.word " #word                              \
                     :                                                         \
                     :                                                         \
                     : "$12", "$13", "$14", "$15")

// Control registers: rotation $0-$4, translation $5-$7, light $8-$12,
// color $16-$20. Matrices use the MATRIX layout (3x3 s16, then 3 s32).

// One statement per instruction: the extra insns lengthen the lives that
// cross it, which global-alloc's order needs (ScriptOpGetPartPosition,
// LightConeBuild).
#define gte_SetRotMatrix(r0)                                                   \
    {                                                                          \
        GTE_MOVE_T4(r0);                                                       \
        __asm__ volatile("lw $13,0($12)" : : : "$13");                         \
        __asm__ volatile("lw $14,4($12)" : : : "$14");                         \
        __asm__ volatile("ctc2 $13,$0");                                       \
        __asm__ volatile("ctc2 $14,$1");                                       \
        __asm__ volatile("lw $13,8($12)" : : : "$13");                         \
        __asm__ volatile("lw $14,12($12)" : : : "$14");                        \
        __asm__ volatile("lw $15,16($12)" : : : "$15");                        \
        __asm__ volatile("ctc2 $13,$2");                                       \
        __asm__ volatile("ctc2 $14,$3");                                       \
        __asm__ volatile("ctc2 $15,$4");                                       \
    }

#define gte_SetLightMatrix(r0)                                                 \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "lw $13,0($12)\n\t"                                                    \
        "lw $14,4($12)\n\t"                                                    \
        "ctc2 $13,$8\n\t"                                                      \
        "ctc2 $14,$9\n\t"                                                      \
        "lw $13,8($12)\n\t"                                                    \
        "lw $14,12($12)\n\t"                                                   \
        "lw $15,16($12)\n\t"                                                   \
        "ctc2 $13,$10\n\t"                                                     \
        "ctc2 $14,$11\n\t"                                                     \
        "ctc2 $15,$12"                                                         \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "$13", "$14", "$15")

#define gte_SetColorMatrix(r0)                                                 \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "lw $13,0($12)\n\t"                                                    \
        "lw $14,4($12)\n\t"                                                    \
        "ctc2 $13,$16\n\t"                                                     \
        "ctc2 $14,$17\n\t"                                                     \
        "lw $13,8($12)\n\t"                                                    \
        "lw $14,12($12)\n\t"                                                   \
        "lw $15,16($12)\n\t"                                                   \
        "ctc2 $13,$18\n\t"                                                     \
        "ctc2 $14,$19\n\t"                                                     \
        "ctc2 $15,$20"                                                         \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "$13", "$14", "$15")

// Translation from a MATRIX (offset 0x14).
#define gte_SetTransMatrix(r0)                                                 \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "lw $13,20($12)\n\t"                                                   \
        "lw $14,24($12)\n\t"                                                   \
        "ctc2 $13,$5\n\t"                                                      \
        "lw $15,28($12)\n\t"                                                   \
        "ctc2 $14,$6\n\t"                                                      \
        "ctc2 $15,$7"                                                          \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "$13", "$14", "$15")

// Translation from a VECTOR (offset 0), one statement per instruction as
// gte_SetRotMatrix (LightConeBuild needs both).
#define gte_SetTransVector(r0)                                                 \
    {                                                                          \
        GTE_MOVE_T4(r0);                                                       \
        __asm__ volatile("lw $13,0($12)" : : : "$13");                         \
        __asm__ volatile("lw $14,4($12)" : : : "$14");                         \
        __asm__ volatile("lw $15,8($12)" : : : "$15");                         \
        __asm__ volatile("ctc2 $13,$5");                                       \
        __asm__ volatile("ctc2 $14,$6");                                       \
        __asm__ volatile("ctc2 $15,$7");                                       \
    }

// Geometry offset ($24, $25, 16.16) and projection distance ($26); each value
// goes through $t4/$t5 first (ScreenInit).
#define gte_SetGeomOffset(r0, r1)                                              \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        __asm__ volatile(                                                      \
            "sll $12,$12,16\n\t"                                               \
            "sll $13,$13,16\n\t"                                               \
            "ctc2 $12,$24\n\t"                                                 \
            "ctc2 $13,$25"                                                     \
            :                                                                  \
            :                                                                  \
            : "$12", "$13");                                                   \
    } while (0)

#define gte_SetGeomScreen(r0)                                                  \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        __asm__ volatile("ctc2 $12,$26" : : : "$12");                          \
    } while (0)

// The memory clobber makes GCC reload locals stored before it, as the ROM does
// in WorldRenderPathModels (its other users match either way).
#define gte_ldv0(r0)                                                           \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "lwc2 $0,0($12)\n\t"                                                   \
        "lwc2 $1,4($12)"                                                       \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "memory")

// The three moves are separate statements: the compiler schedules the
// address computations between them. A brace block, not a do-while: the
// phony loop makes CSE forget the addresses before the next store macro
// (LightConeDraw reuses them for gte_stsxy3).
#define gte_ldv3(r0, r1, r2)                                                   \
    {                                                                          \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        GTE_MOVE_T6(r2);                                                       \
        __asm__ volatile(                                                      \
            "lwc2 $0,0($12)\n\t"                                               \
            "lwc2 $1,4($12)\n\t"                                               \
            "lwc2 $2,0($13)\n\t"                                               \
            "lwc2 $3,4($13)\n\t"                                               \
            "lwc2 $4,0($14)\n\t"                                               \
            "lwc2 $5,4($14)");                                                 \
    }

// SXY0-SXY2 and SZ0-SZ3 from values (screen positions and depths already
// projected), in PsyQ's register order.
#define gte_ldsxy3(r0, r1, r2)                                                 \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        GTE_MOVE_T6(r2);                                                       \
        __asm__ volatile("mtc2 $12,$12\n\t"                                    \
                         "mtc2 $14,$14\n\t"                                    \
                         "mtc2 $13,$13");                                      \
    } while (0)

#define gte_ldsz4(r0, r1, r2, r3)                                              \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        GTE_MOVE_T6(r2);                                                       \
        GTE_MOVE_T7(r3);                                                       \
        __asm__ volatile("mtc2 $12,$16\n\t"                                    \
                         "mtc2 $13,$17\n\t"                                    \
                         "mtc2 $14,$18\n\t"                                    \
                         "mtc2 $15,$19");                                      \
    } while (0)

// IR1-IR3 from a VECTOR.
#define gte_ldlvl(r0)                                                          \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "lwc2 $9,0($12)\n\t"                                                   \
        "lwc2 $10,4($12)\n\t"                                                  \
        "lwc2 $11,8($12)"                                                      \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12")

// IR0, the interpolation factor of gpf/gpl.
#define gte_lddp(r0)                                                           \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "mtc2 $12,$8"                                             \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12")

#define gte_ldrgb(r0)                                                          \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "lwc2 $6,0($12)"                                          \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12")

#define gte_rtps() GTE_CMD(0x4A180001)
#define gte_rtpt() GTE_CMD(0x4A280030)
#define gte_nclip() GTE_CMD(0x4B400006)
#define gte_avsz3() GTE_CMD(0x4B58002D)
#define gte_avsz4() GTE_CMD(0x4B68002E)
#define gte_dpcs() GTE_CMD(0x4A780010)
#define gte_dpct() GTE_CMD(0x4AF8002A)
#define gte_rtv0() GTE_CMD(0x4A486012)
#define gte_rtv0tr() GTE_CMD(0x4A480012)
#define gte_rtir() GTE_CMD(0x4A49E012)
#define gte_rtir_sf0() GTE_CMD(0x4A41E012)
#define gte_llv0() GTE_CMD(0x4A4A6012)
#define gte_llir() GTE_CMD(0x4A4BE012)
#define gte_llir_sf0() GTE_CMD(0x4A43E012)
#define gte_gpf12() GTE_CMD(0x4B98003D)

// MAC1-MAC3 to a VECTOR.
#define gte_stlvnl(r0)                                                         \
    __asm__ volatile(                                                          \
        "move $12,%0\n\t"                                                      \
        "swc2 $25,0($12)\n\t"                                                  \
        "swc2 $26,4($12)\n\t"                                                  \
        "swc2 $27,8($12)"                                                      \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "memory")

// MAC3 to a word; PsyQ's form, without the move to $t4.
#define gte_stlvnl2(r0)                                                        \
    __asm__ volatile("swc2 $27,0(%0)" : : "r"(r0) : "memory")

// IR1-IR3 to a VECTOR. One statement per instruction: the extra insns make
// RideMissileUpdate's last loop too long for GCC to hoist &out out of it.
#define gte_stlvl(r0)                                                          \
    {                                                                          \
        GTE_MOVE_T4(r0);                                                       \
        __asm__ volatile("swc2 $9,0($12)" : : : "memory");                     \
        __asm__ volatile("swc2 $10,4($12)" : : : "memory");                    \
        __asm__ volatile("swc2 $11,8($12)" : : : "memory");                    \
    }

// IR1-IR3 to a matrix column (s16 at 0, 6, 12).
#define gte_stclmv(r0)                                                         \
    __asm__ volatile(                                                          \
        "mfc2 $12,$9\n\t"                                                      \
        "mfc2 $13,$10\n\t"                                                     \
        "mfc2 $14,$11\n\t"                                                     \
        "sh $12,0(%0)\n\t"                                                     \
        "sh $13,6(%0)\n\t"                                                     \
        "sh $14,12(%0)"                                                        \
        :                                                                      \
        : "r"(r0)                                                              \
        : "$12", "$13", "$14", "memory")

#define gte_stsxy(r0)                                                          \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "swc2 $14,0($12)"                                         \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12", "memory")

#define gte_stsxy3(r0, r1, r2)                                                 \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        GTE_MOVE_T6(r2);                                                       \
        __asm__ volatile(                                                      \
            "swc2 $12,0($12)\n\t"                                              \
            "swc2 $13,0($13)\n\t"                                              \
            "swc2 $14,0($14)"                                                  \
            :                                                                  \
            :                                                                  \
            : "memory");                                                       \
    } while (0)

// MAC0, the result of nclip.
#define gte_stopz(r0)                                                          \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "swc2 $24,0($12)"                                         \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12", "memory")

// SZ1-SZ3, the depths of the last rtpt.
#define gte_stsz3(r0, r1, r2)                                                  \
    do {                                                                       \
        GTE_MOVE_T4(r0);                                                       \
        GTE_MOVE_T5(r1);                                                       \
        GTE_MOVE_T6(r2);                                                       \
        __asm__ volatile(                                                      \
            "swc2 $17,0($12)\n\t"                                              \
            "swc2 $18,0($13)\n\t"                                              \
            "swc2 $19,0($14)"                                                  \
            :                                                                  \
            :                                                                  \
            : "memory");                                                       \
    } while (0)

#define gte_stotz(r0)                                                          \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "swc2 $7,0($12)"                                          \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12", "memory")

// RGB2, the colour of the last dpcs, to a primitive's r/g/b and code.
#define gte_strgb(r0)                                                          \
    __asm__ volatile("move $12,%0\n\t"                                         \
                     "swc2 $22,0($12)"                                         \
                     :                                                         \
                     : "r"(r0)                                                 \
                     : "$12", "memory")

// Register reads into a C variable; the nop covers the mfc2 delay.
#define gte_read_otz(r0) __asm__ volatile("mfc2 %0,$7\n\tnop" : "=r"(r0))
#define gte_read_opz(r0) __asm__ volatile("mfc2 %0,$24\n\tnop" : "=r"(r0))
#define gte_read_sxy2(r0) __asm__ volatile("mfc2 %0,$14\n\tnop" : "=r"(r0))

#endif
