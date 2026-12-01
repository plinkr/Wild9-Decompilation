// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_3.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 _spu_t(s32 mode, ...) {
    u32 chcr;
    u32 i;
    void* args;
    u32 arg;
    u16 want;
    u16 cnt;

    args = (char*)&mode + sizeof(s32); /* va_start(args, mode) */
    switch (mode) {
    case 2:
        args = (char*)args + sizeof(u32); /* arg = va_arg(args, u32) */
        arg = *(u32*)((char*)args - sizeof(u32));
        D_80075E80 = arg >> D_80075E90;
        D_80075E68->rxx.trans_addr = D_80075E80;
        break;
    case 1:
        D_80075EB8 = 0;
        i = 0;
        while (D_80075E68->rxx.trans_addr != D_80075E80) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = D_80075E68->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x20;
        D_80075E68->rxx.spucnt = cnt;
        break;
    case 0:
        D_80075EB8 = 1;
        i = 0;
        while (D_80075E68->rxx.trans_addr != D_80075E80) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        cnt = D_80075E68->rxx.spucnt;
        cnt &= ~0x30;
        cnt |= 0x30;
        D_80075E68->rxx.spucnt = cnt;
        break;
    case 3:
        if (D_80075EB8 == 1) {
            want = 0x30;
        } else {
            want = 0x20;
        }
        i = 0;
        while ((D_80075E68->rxx.spucnt & 0x30) != want) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (D_80075EB8 == 1) {
            func_8005DEE4();
        } else {
            func_8005DEBC();
        }
        args = (char*)args + sizeof(u32); /* arg = va_arg(args, u32) */
        arg = *(u32*)((char*)args - sizeof(u32));
        D_80075EBC = arg;
        args = (char*)args + sizeof(u32); /* arg = va_arg(args, u32) */
        arg = *(u32*)((char*)args - sizeof(u32));
        D_80075EC0 = arg / 0x40;
        D_80075EC0 += (arg % 0x40) ? 1 : 0;
        *D_80075E6C = D_80075EBC;
        *D_80075E70 = (D_80075EC0 << 0x10) | 0x10;
        if (D_80075EB8 == 1) {
            chcr = 0x01000200;
        } else {
            chcr = 0x01000201;
        }
        *D_80075E74 = chcr;
        break;
    }
    return 0;
}
