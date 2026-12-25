// SPDX-License-Identifier: AGPL-3.0-or-later

// Rotations of a MATRIX's 3x3 part by an angle in 4096ths of a turn, through
// the sine/cosine table g_SinCosTable (sine high, cosine low). They are brace
// blocks, not do-while(0): the loop notes of a do-while change flow's use
// counts and with them the registers EntityShadowsDraw gets.

#ifndef WILD9_ROTATE_H
#define WILD9_ROTATE_H

// g_SinCosTable, used only inside the macro bodies.
#include "globals.h" // IWYU pragma: keep

// Rotates rows 1 and 2 of mat about the x axis.
#define ROT_X(mat, angle)                                                      \
    {                                                                          \
        s32 sc;                                                                \
        s32 a;                                                                 \
        s16 b;                                                                 \
        s32 s;                                                                 \
        s32 c;                                                                 \
        s32 m10c, m20s, m10s, m20c;                                            \
        s32 m11c, m21s, m11s, m21c;                                            \
        s32 m12c, m22s, m12s, m22c;                                            \
        s32 ang = (angle) & 0xFFF;                                             \
        if (ang != 0) {                                                        \
            sc = g_SinCosTable[ang];                                           \
            s = sc >> 16;                                                      \
            c = (s16)sc;                                                       \
            a = (mat).m[1][0];                                                 \
            b = (mat).m[2][0];                                                 \
            m10c = a * c;                                                      \
            m20s = b * s;                                                      \
            m10s = a * s;                                                      \
            m20c = b * c;                                                      \
            a = (mat).m[1][1];                                                 \
            b = (mat).m[2][1];                                                 \
            m11c = a * c;                                                      \
            m21s = b * s;                                                      \
            m11s = a * s;                                                      \
            m21c = b * c;                                                      \
            a = (mat).m[1][2];                                                 \
            b = (mat).m[2][2];                                                 \
            m12c = a * c;                                                      \
            m22s = b * s;                                                      \
            m12s = a * s;                                                      \
            m22c = b * c;                                                      \
            (mat).m[1][0] = (m10c - m20s) >> 12;                               \
            (mat).m[2][0] = (m10s + m20c) >> 12;                               \
            (mat).m[1][1] = (m11c - m21s) >> 12;                               \
            (mat).m[2][1] = (m11s + m21c) >> 12;                               \
            (mat).m[1][2] = (m12c - m22s) >> 12;                               \
            (mat).m[2][2] = (m12s + m22c) >> 12;                               \
        }                                                                      \
    }

// Rotates rows 0 and 2 of mat about the y axis.
#define ROT_Y(mat, angle)                                                      \
    {                                                                          \
        s32 sc;                                                                \
        s32 a;                                                                 \
        s16 b;                                                                 \
        s32 s;                                                                 \
        s32 c;                                                                 \
        s32 m00c, m20s, m20c, m00s;                                            \
        s32 m01c, m21s, m21c, m01s;                                            \
        s32 m02c, m22s, m22c, m02s;                                            \
        s32 ang = (angle) & 0xFFF;                                             \
        if (ang != 0) {                                                        \
            sc = g_SinCosTable[ang];                                           \
            s = sc >> 16;                                                      \
            c = (s16)sc;                                                       \
            a = (mat).m[0][0];                                                 \
            b = (mat).m[2][0];                                                 \
            m00c = a * c;                                                      \
            m20s = b * s;                                                      \
            m20c = b * c;                                                      \
            m00s = a * s;                                                      \
            a = (mat).m[0][1];                                                 \
            b = (mat).m[2][1];                                                 \
            m01c = a * c;                                                      \
            m21s = b * s;                                                      \
            m21c = b * c;                                                      \
            m01s = a * s;                                                      \
            a = (mat).m[0][2];                                                 \
            b = (mat).m[2][2];                                                 \
            m02c = a * c;                                                      \
            m22s = b * s;                                                      \
            m22c = b * c;                                                      \
            m02s = a * s;                                                      \
            (mat).m[0][0] = (m00c + m20s) >> 12;                               \
            (mat).m[2][0] = (m20c - m00s) >> 12;                               \
            (mat).m[0][1] = (m01c + m21s) >> 12;                               \
            (mat).m[2][1] = (m21c - m01s) >> 12;                               \
            (mat).m[0][2] = (m02c + m22s) >> 12;                               \
            (mat).m[2][2] = (m22c - m02s) >> 12;                               \
        }                                                                      \
    }

// Rotates rows 0 and 1 of mat about the z axis.
#define ROT_Z(mat, angle)                                                      \
    {                                                                          \
        s32 sc;                                                                \
        s32 a;                                                                 \
        s16 b;                                                                 \
        s32 s;                                                                 \
        s32 c;                                                                 \
        s32 m00c, m10s, m00s, m10c;                                            \
        s32 m01c, m11s, m01s, m11c;                                            \
        s32 m02c, m12s, m02s, m12c;                                            \
                                                                               \
        s32 ang = (angle) & 0xFFF;                                             \
        if (ang != 0) {                                                        \
            sc = g_SinCosTable[ang];                                           \
            s = sc >> 16;                                                      \
            c = (s16)sc;                                                       \
            a = (mat).m[0][0];                                                 \
            b = (mat).m[1][0];                                                 \
            m00c = a * c;                                                      \
            m10s = b * s;                                                      \
            m00s = a * s;                                                      \
            m10c = b * c;                                                      \
            a = (mat).m[0][1];                                                 \
            b = (mat).m[1][1];                                                 \
            m01c = a * c;                                                      \
            m11s = b * s;                                                      \
            m01s = a * s;                                                      \
            m11c = b * c;                                                      \
            a = (mat).m[0][2];                                                 \
            b = (mat).m[1][2];                                                 \
            m02c = a * c;                                                      \
            m12s = b * s;                                                      \
            m02s = a * s;                                                      \
            m12c = b * c;                                                      \
            (mat).m[0][0] = (m00c - m10s) >> 12;                               \
            (mat).m[1][0] = (m00s + m10c) >> 12;                               \
            (mat).m[0][1] = (m01c - m11s) >> 12;                               \
            (mat).m[1][1] = (m01s + m11c) >> 12;                               \
            (mat).m[0][2] = (m02c - m12s) >> 12;                               \
            (mat).m[1][2] = (m02s + m12c) >> 12;                               \
        }                                                                      \
    }

#endif
