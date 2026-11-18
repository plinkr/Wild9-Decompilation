// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_s_sk.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void SpuSetKey(s32 on_off, u32 voice_bit) {
    u32 lo;
    u32 hi;

    lo = voice_bit & 0xFFFFFF;
    hi = lo >> 16;
    switch (on_off) {
    case 1:
        if (D_80075E54 & 1) {
            D_8007C8A8[0] = lo;
            D_8007C8A8[1] = hi;
            D_80075E20 |= 1;
            D_80075E1C |= lo;
            if (D_8007C8A8[2] & lo) {
                D_8007C8A8[2] &= ~lo;
            }
            if (D_8007C8A8[3] & hi) {
                D_8007C8A8[3] &= ~hi;
            }
        } else {
            D_80075E68->rxx.key_on[0] = lo;
            D_80075E68->rxx.key_on[1] = hi;
            D_80075DF4 |= lo;
        }
        break;
    case 0:
        if (D_80075E54 & 1) {
            D_8007C8A8[2] = lo;
            D_8007C8A8[3] = hi;
            D_80075E20 |= 1;
            D_80075E1C &= ~lo;
            if (D_8007C8A8[0] & lo) {
                D_8007C8A8[0] &= ~lo;
            }
            if (D_8007C8A8[1] & hi) {
                D_8007C8A8[1] &= ~hi;
            }
        } else {
            D_80075E68->rxx.key_off[0] = lo;
            D_80075E68->rxx.key_off[1] = hi;
            D_80075DF4 &= ~lo;
        }
        break;
    }
}
