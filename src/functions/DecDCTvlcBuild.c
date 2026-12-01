// SPDX-License-Identifier: AGPL-3.0-or-later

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
    s32 len;
    s32 count;
    // !FAKE: the limit lives in a variable so that its `ori` lands in the
    // preheader of the second loop.
    s32 limit;
    u8 token;

    for (;;) {
        token = *src;
        src++;
        len = token;
        if ((u32)len < 0xF0) {
            if (offset != 0) {
                while (len >= 0) {
                    *out = *(out - offset);
                    out++;
                    len--;
                }
            } else {
                while (len >= 0) {
                    *out = *src;
                    src++;
                    out++;
                    len--;
                }
            }
        } else {
            // An else-if chain lays out the branches differently.
            offset = 0;
            if (len != 0xF0) {
                offset = ((len << 8) | *src) - 0xF0FF;
                src++;
            }
        }
        if (offset == 0xF00) {
            break;
        }
    }

    count = 4;
    limit = 0x87FF;
    table += 4;
    do {
        *table ^= table[-4];
        table++;
        count++;
    } while (count <= limit);
}
