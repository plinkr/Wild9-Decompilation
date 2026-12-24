// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBPRESS BUILD.OBJ. Its compressed table, D_80076654, is not in C: it is
// binary data of the game, which this repository does not hold
// (docs/REPOSITORY.md), so the link takes it from the disassembly.
// Ported from dcb_decomp src/main/psyq/libgpu_sys_3.c
// (MIT, (c) 2026 ReGame Labs), derived from Sony's PsyQ libraries.

#include "types.h"
#include "globals.h"

/**
 * Expands the compressed stream at D_80076654 into `table`, then decodes the
 * result in place with a xor chain: from the fifth halfword on, each one is
 * xored with the halfword four places before it.
 *
 * Tokens below 0xF0 are runs of `token + 1` bytes: literals when the current
 * offset is 0, copies from `offset` bytes back otherwise. 0xF0 clears the
 * offset and 0xF1..0xFF set it to ((token << 8) | next byte) - 0xF0FF; an
 * offset of 0xF00 ends the stream.
 */
void DecDCTvlcBuild(u16* table) {
    s32 offset = 0;
    u8* src = D_80076654;
    u8* out = (u8*)table;
    u8 token;
    s32 len;
    s32 i;

    do {
        token = *src++;
        len = token;
        if (token < 0xF0) {
            if (offset != 0) {
                for (; len >= 0; len--) {
                    *out = *(out - offset);
                    out++;
                }
            } else {
                for (; len >= 0; len--) {
                    *out++ = *src++;
                }
            }
        } else {
            offset = 0;
            if (token != 0xF0) {
                offset = ((token << 8) | *src++) - 0xF0FF;
            }
        }
    } while (offset != 0xF00);
    for (i = 4; i < 0x8800; i++) {
        table[i] ^= table[i - 4];
    }
}
