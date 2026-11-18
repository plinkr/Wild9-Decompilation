// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
void func_8005D6B4(u8* addr, u32 size) {
    u16 spustat;
    s32 num_to_trans;
    u16* cur_pos;
    s32 i;
    u32 n;
    u16 cnt;

    cur_pos = (u16*)addr;
    spustat = D_80075E68->rxx.spustat & 0x7FF;
    D_80075E68->rxx.trans_addr = D_80075E80;
    _spu_Fw1ts();
    while (size != 0) {
        num_to_trans = (size > 0x40) ? 0x40 : size;
        for (i = 0; i < num_to_trans; i += 2) {
            D_80075E68->rxx.trans_fifo = *cur_pos++;
        }
        cnt = D_80075E68->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x10;
        D_80075E68->rxx.spucnt = cnt;
        _spu_Fw1ts();
        n = 0;
        while (D_80075E68->rxx.spustat & 0x400) {
            if (++n > 0xF00) {
                printf(D_80069728, D_80069748);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= num_to_trans;
    }
    cnt = D_80075E68->rxx.spucnt;
    cnt &= ~0x30;
    D_80075E68->rxx.spucnt = cnt;
    n = 0;
    while ((D_80075E68->rxx.spustat & 0x7FF) != spustat) {
        if (++n > 0xF00) {
            printf(D_80069728, D_8006975C);
            break;
        }
    }
}
