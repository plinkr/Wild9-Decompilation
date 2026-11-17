// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Sets libpad up for controllers on the two direct ports.
 */
void PadInitDirect(u8* pad1, u8* pad2) {
    PadInfo* p;
    u8* align;
    s32 i;
    s32 j;

    D_80076464 = 0;
    D_80076478 = 0;
    _padInitDirSeq();
    D_80076460 = D_8007ABC0;
    D_8007642C = func_80066DC0;
    D_80076430 = func_80066D58;
    D_80076434 = func_80066EC4;
    D_80076438 = func_80066F80;
    D_8007643C = func_800671FC;
    D_80076440 = func_80067234;
    D_80076450 = func_80066EB4;
    bzero(D_8007ABC0, sizeof(D_8007ABC0));
    D_8007ABC0[0].rx_buf = pad1;
    D_8007ABC0[1].rx_buf = pad2;
    for (i = 0, p = D_8007ABC0; i < 2; i++, p++) {
        p->tap_info = 0;
        p->head = p;
        p->rx_buf[0] = 0xFF;
        p->rx_buf[1] = 0;
        p->recv_buf = D_8007AB30[i];
        p->send_buf = D_8007AB78[i];
        align = p->act_align;
        for (j = 0; j < 6; j++) {
            *align++ = 0xFF;
        }
    }
    _padSetVsyncParam();
    D_80076464 = 1;
}
