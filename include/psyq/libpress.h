// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBPRESS_H
#define WILD9_PSYQ_LIBPRESS_H

#include "types.h"

// The tables the MDEC decodes with.
typedef struct {
    u8 iq_y[64]; /* 0x00 quantization, luminance */
    u8 iq_c[64]; /* 0x40 quantization, chrominance */
    s16 dct[64]; /* 0x80 */
} DECDCTENV;

#endif
