// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_SCRIPT_H
#define WILD9_SCRIPT_H

#include "types.h"
#include "globals.h"

// Reads the next byte of the script stream into `dst`. The byte stays a u8
// until it is used, which leaves the ROM's second `andi 0xFF` at the use.
#define D_8007782C_READ8(dst) ((dst) = *D_8007782C, D_8007782C++)

// The stream readers func_8003BE8C, func_8003BF08, func_8003BEA8,
// func_8003BECC, func_8003BF24 and func_8003BF48, as the opcode handlers have
// them inlined. func_8003BE8C widens the byte on return, so its `andi 0xFF`
// comes right after the read instead of at the use. func_8003BF08 widens a
// signed byte: a u8 that receives it keeps the ROM's `lb` then `andi 0xFF`.
// func_8003BEA8 widens a u16 the same way; the mask folds away, but the copy
// it leaves is the second register func_80036040 holds its offset in.
static inline s32 func_8003BE8C_inline(void) {
    u8 value = *D_8007782C;

    D_8007782C++;
    return value;
}

static inline s32 func_8003BF08_inline(void) {
    s32 value = (s8)*D_8007782C;
    D_8007782C++;
    return value;
}

static inline s32 func_8003BEA8_inline(void) {
    u8* cursor = D_8007782C;
    u16 value = cursor[0] | (cursor[1] << 8);

    D_8007782C = cursor + 2;
    return value;
}

static inline u32 func_8003BECC_inline(void) {
    u8* cursor = D_8007782C;
    u32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    D_8007782C = cursor + 4;
    return value;
}

static inline s32 func_8003BF24_inline(void) {
    s32 lo = D_8007782C[0];
    s32 hi = (s8)D_8007782C[1];

    D_8007782C += 2;
    return lo | (hi << 8);
}

static inline s32 func_8003BF48_inline(void) {
    u8* cursor = D_8007782C;
    s32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    D_8007782C = cursor + 4;
    return value;
}

// The instruction skip func_8003BF84, as the conditional handlers have it
// inlined.
static inline void func_8003BF84_inline(void) {
    if (*D_8007782C >= 0xBC) {
        D_80077558++;
        return;
    }
    D_8007782C += D_8006E8C8[*D_8007782C].size;
}

#endif
