// SPDX-License-Identifier: AGPL-3.0-or-later
// The public types of Sony's PsyQ LIBGTE, written from their known layout.

#ifndef WILD9_PSYQ_LIBGTE_H
#define WILD9_PSYQ_LIBGTE_H

#include "types.h"

typedef struct {
    s16 m[3][3]; /* 0x00 */
    s16 pad;     /* 0x12 */
    s32 t[3];    /* 0x14 */
} MATRIX;

typedef struct {
    s32 vx; /* 0x0 */
    s32 vy; /* 0x4 */
    s32 vz; /* 0x8 */
    s32 pad;
} VECTOR;

typedef struct {
    s16 vx; /* 0x0 */
    s16 vy; /* 0x2 */
    s16 vz; /* 0x4 */
    s16 pad;
} SVECTOR;

#endif
