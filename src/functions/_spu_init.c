// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libspu_spu_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 _spu_init(s32 bHot) {
    s32 i;
    u32 n;

    *D_80075E78 |= 0xB0000;
    D_80075E68->rxx.main_vol.left = 0;
    D_80075E68->rxx.main_vol.right = 0;
    D_80075E68->rxx.spucnt = 0;
    D_80075E84 = 0;
    D_80075E88 = 0;
    D_80075E80 = 0;
    _spu_Fw1ts();
    D_80075E68->rxx.main_vol.left = 0;
    D_80075E68->rxx.main_vol.right = 0;
    n = 0;
    while (D_80075E68->rxx.spustat & 0x7FF) {
        if (++n > 0xF00) {
            printf(D_80069728, D_80069738);
            break;
        }
    }
    D_80075E8C = 2;
    D_80075E90 = 3;
    D_80075E94 = 8;
    D_80075E98 = 7;
    D_80075E68->rxx.data_trans = 4;
    D_80075E68->rxx.rev_vol.left = 0;
    D_80075E68->rxx.rev_vol.right = 0;
    D_80075E68->rxx.key_off[0] = 0xFFFF;
    D_80075E68->rxx.key_off[1] = 0xFFFF;
    D_80075E68->rxx.rev_mode[0] = 0;
    D_80075E68->rxx.rev_mode[1] = 0;
    for (i = 0; i < 10; i++) {
        D_8007C8A8[i] = 0;
    }
    if (bHot == 0) {
        D_80075E68->rxx.chan_fm[0] = 0;
        D_80075E68->rxx.chan_fm[1] = 0;
        D_80075E68->rxx.noise_mode[0] = 0;
        D_80075E68->rxx.noise_mode[1] = 0;
        D_80075E68->rxx.cd_vol.left = 0;
        D_80075E68->rxx.cd_vol.right = 0;
        D_80075E68->rxx.ex_vol.left = 0;
        D_80075E68->rxx.ex_vol.right = 0;
        D_80075E80 = 0x200;
        func_8005D6B4(D_80075EA8, 0x10);
        for (i = 0; i < 24; i++) {
            D_80075E68->rxx.voice[i].volL = 0;
            D_80075E68->rxx.voice[i].volR = 0;
            D_80075E68->rxx.voice[i].pitch = 0x3FFF;
            D_80075E68->rxx.voice[i].addr = 0x200;
            D_80075E68->rxx.voice[i].adsr1 = 0;
            D_80075E68->rxx.voice[i].adsr2 = 0;
        }
        D_80075E68->rxx.key_on[0] = 0xFFFF;
        D_80075E68->rxx.key_on[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        D_80075E68->rxx.key_off[0] = 0xFFFF;
        D_80075E68->rxx.key_off[1] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    D_80075E9C = 1;
    D_80075E68->rxx.spucnt = 0xC000;
    D_80075EA0 = 0;
    D_80075EA4 = 0;
    return 0;
}
