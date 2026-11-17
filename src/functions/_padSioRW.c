// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Exchanges one byte with the controller on the port being served.
 */
s32 _padSioRW(PadInfo* p, s32 data) {
    s32 baud;
    s32 ret;
    s32 id;

    if (data < 0) {
        ret = D_80076490->data;
        p->recv_len = 0xFF;
        p->send_len = 1;
        *p->send_buf = ~data;
        while (!(D_80076490->stat & 1)) {
        }
        while (!chkRC2wait()) {
        }
        D_80076490->data = ~data;
    } else {
        id = *p->recv_buf;
        baud = 0x88;
        if ((id >> 4) == 8 && p->recv_len >= 9) {
            baud = 0x22;
        }
        D_8007F6FC = 0x1AE;
        D_8007B198 = RCNT2_COUNT;
        while (!(D_80076490->stat & 2)) {
        }
        ret = D_80076490->data;
        D_80076490->baud = baud;
        while (!(D_8007648C->stat & 0x80)) {
            if (chkRC2wait()) {
                return -0x14;
            }
        }
        D_80076490->data = data;
        if (baud == 0x22) {
            D_8007648C->stat = ~0x80;
            D_80076490->ctrl |= 0x10;
        }
        p->send_len++;
        p->recv_buf[p->recv_len] = ret;
        p->recv_len++;
    }
    return ret;
}
