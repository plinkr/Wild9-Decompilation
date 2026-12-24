// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_c_011_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void StCdInterrupt(void) {
    volatile u16 st[4];
    CdlLOC loc;
    u8 result[8];
    u32 i;
    u32 chcr;
    u32* src;
    u32* dst;

    if (D_8007D3A0 == 1)
        return;
    if (D_8007B2E4 != 0 && (*D_800763F4 & 0x01000000)) {
        StCdIntrFlag = 1;
        if (D_80080F20 != 0)
            D_8007D40C++;
        D_8007641C = 1;
        return;
    }
    if (CdReady(1, result) == 5)
        return;
    st[1] = result[0];
    st[2] = result[1];
    if (st[1] & 4) {
        D_8007641C = 3;
        return;
    }
    // D_8007AAF0 stays Sony's `volatile u16*` view of the sector header,
    // indexed [0] to [4]: through a StHEADER member the `id` loads are
    // scheduled above the stores to scalar globals and the match is lost.
    D_8007AAF0 = (u16*)(D_80080F3C + D_80080F00 * 8);
    if (D_8007AAF0[0] != 0) {
        if (D_80080F20 != 0)
            D_8007D40C++;
        D_8007641C = 4;
        return;
    }
    *D_800763D4 = 0;
    *D_800763E0 = 0;
    *D_800763D4 = 0;
    *D_800763E0 = 0x80;
    *D_800763E4 = 0x20943;
    *D_800763E8 = 0x1323;
    if (D_8007B2E8 == 0) {
        for (i = 0; i < 4; i++)
            ((u8*)&loc)[i] = *D_800763DC;
        for (i = 0; i < 8; i++)
            *D_800763DC;
    }
    chcr = 0x11000000;
    if (D_80080F20 != 0)
        func_80064584((u32*)D_8007AAF0, D_80080F20 + D_8007D40C * 512, 8, 0);
    else
        func_800645B0(3, (u32*)D_8007AAF0, 0, 8, chcr, 0, 0);
    while (*D_80076404 & 0x01000000)
        ;
    ((StHEADER*)D_8007AAF0)->loc = loc;
    *D_800763E4 = 0x20843;
    *D_800763E8 = 0x1325;
    if (D_80080F34 == 1 && D_8007CDC4 != 0) {
        if (D_8007CDC4 != D_8007AAF0[4]) {
            D_8007AAF0[0] = 0;
            if (D_80080F20 != 0)
                D_8007D40C++;
            return;
        }
        D_80080F34 = 0;
    }
    if (D_8007AAF0[0] != 0x160 ||
        ((D_8007AAF0[1] >> 10) & 0x1F) != D_8007D240) {
        if (D_80080F20 != 0)
            D_8007D40C = 0;
        else
            D_8007AAF0[0];
        D_8007641C = 5;
        D_8007AAF0[0] = 0;
        return;
    }
    if (D_8007B2E0 != D_8007AAF0[2] ||
        (D_8007AFA0 != 0 && D_8007AFA0 != D_8007AAF0[4])) {
        D_8007AFA0 = 0;
        D_8007B2E0 = 0;
        init_ring_status(D_80080F04, D_80080F00 - D_80080F04);
        D_80080F00 = D_80080F04;
        D_8007AAF0[0] = 0;
        if (D_80080F20 != 0)
            D_8007D40C++;
        D_8007641C = 6;
        return;
    }
    if (D_8007AAF0[2] == 0) {
        D_8007B2E0 = 0;
        D_8007AFA0 = D_8007AAF0[4];
        if (D_80080F24 != 0 && D_8007AFA0 >= D_80080F24) {
            D_8007AFA0 = 0;
            D_8007B2E0 = 0;
            init_ring_status(D_80080F04, D_80080F00 - D_80080F04);
            D_80080F00 = D_80080F04;
            D_8007AAF0[0] = 0;
            D_80080F34 = 1;
            if (D_8007C214 != 0)
                D_8007C214();
            if (D_80080F20 != 0)
                D_8007D40C++;
            D_8007641C = 7;
            return;
        }
        if ((u32)(D_800812B4 - D_80080F00 - 1) < D_8007AAF0[3]) {
            if (D_80080F24 == 0) {
                D_8007AAF0[0] = 1;
                D_80080F34 = 1;
                if (D_8007C214 != 0)
                    D_8007C214();
                if (D_80080F20 != 0)
                    D_8007D40C++;
                D_8007641C = 8;
                return;
            }
            if ((s16)((StHEADER*)D_80080F3C)->id != 0) {
                D_8007AAF0[0] = 0;
                if (D_80080F20 != 0)
                    D_8007D40C++;
                D_8007641C = 9;
                return;
            }
            D_8007AAF0[0] = 1;
            dst = D_80080F3C;
            src = (u32*)D_8007AAF0;
            D_80080F00 = 0;
            for (i = 0; i < 8; i++)
                *dst++ = *src++;
            D_8007AAF0 = (u16*)D_80080F3C;
        }
        D_80080F04 = D_80080F00;
    }
    D_8007641C = 10;
    D_8007B2E0++;
    D_80080F38 = D_80080F3C + D_800812B4 * 8 + D_80080F00 * 504;
    if (D_8007B2E4 != 0) {
        chcr = 0x11000000;
        *D_800763E4 = 0x20943;
        *D_800763E8 = 0x1323;
    } else {
        *D_800763E4 = 0x21020843;
        chcr = 0x11400100;
    }
    if (D_8007AAF0[3] - 1 == D_8007AAF0[2]) {
        D_8007D3A0 = 1;
        if (D_80080F20 != 0) {
            func_80064584(
                D_80080F38, D_80080F20 + D_8007D40C * 512 + 8, 0x1F8, 1);
            D_8007D40C++;
        } else {
            func_800645B0(3, D_80080F38, 0, 0x1F8, chcr, 1, 0);
        }
        D_8007B2E0 = 0;
        D_8007AFA0 = 0;
        D_8007D240 = D_8007CDC0;
    } else {
        if (D_80080F20 != 0) {
            func_80064584(
                D_80080F38, D_80080F20 + D_8007D40C * 512 + 8, 0x1F8, 0);
            D_8007D40C++;
        } else {
            func_800645B0(3, D_80080F38, 0, 0x1F8, chcr, 0, 0);
        }
    }
    *D_800763E8 = 0x1325;
    D_8007AAF0[0] = 3;
    D_80080F00++;
    if (D_80080F20 != 0 && D_8007D3A0 != 0)
        data_ready_callback();
}
