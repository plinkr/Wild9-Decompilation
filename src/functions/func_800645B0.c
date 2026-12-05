// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_011_2.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_800645B0(
    s32 ch, u32* madr, s32 blocks, s32 size, u32 chcr, u8 mode, s32 unused) {
    volatile u32 dummy;
    s32 i;
    volatile u32* p;
    u8 b;
    u32 n;
    u32 m;

    i = 0;
    while (DMA_CHCR(ch) & 0x01000000) {
        if (i == 0x10000) {
            printf(D_80069CF8, DMA_CHCR(ch));
            break;
        }
        i++;
    }
    if (mode == 1) {
        b = D_800763F0->bytes.irqEnable;
        b |= 1 << ch;
        D_800763F0->bytes.irqEnable = b;
        dummy = D_800763F0->word;
    } else {
        b = D_800763F0->bytes.irqEnable;
        b &= ~(1 << ch);
        D_800763F0->bytes.irqEnable = b;
        dummy = D_800763F0->word;
    }
    n = ch << 2;
    n += 3;
    m = 1;
    m <<= n;
    n = *D_800763EC;
    n |= m;
    *D_800763EC = n;
    p = &DMA_CHANNELS[ch].madr;
    *p++ = (u32)madr;
    *p++ = (blocks << 16) | size;
    while (!(*D_800763D4 & 0x40)) {
    }
    *p = chcr;
    dummy = *p;
}
