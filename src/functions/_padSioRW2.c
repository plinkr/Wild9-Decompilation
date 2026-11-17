// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Exchanges one byte with the controller; -2 when the interrupt is late.
 */
s32 _padSioRW2(PadInfo* p, s32 data) {
    s32 baud;
    s32 ret;
    s32 id;
    u32 now;

    id = *p->recv_buf;
    baud = 0x88;
    if ((id >> 4) == 8 && p->recv_len >= 9) {
        baud = 0x22;
    }
    // A `while` loop here does not match.
    do {
    } while (!(D_80076490->stat & 2));
    setRC2wait(0x190);
    ret = D_80076490->data;
    if (p->recv_len != 0 || (ret >> 4) != 8) {
        D_80076490->baud = baud;
    } else {
        D_80076490->baud = 0x22;
    }
    while (!(D_8007648C->stat & 0x80)) {
        now = RCNT2_COUNT;
        if (now < D_8007B198) {
            if (RCNT2_TARGET != 0) {
                now += RCNT2_TARGET;
            } else {
                now += 0x10000;
            }
        }
        if (RCNT2_MODE & RCNT2_MODE_CLOCK_DIV8) {
            if (now - D_8007B198 >= D_8007F6FC) {
                return -2;
            }
        } else {
            if ((now - D_8007B198) / 8 >= D_8007F6FC) {
                return -2;
            }
        }
    }
    if (p->cur_id != 8 && D_80076470 == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    D_80076490->data = data;
    if (D_80076470 == 3 && ret == 0x80) {
        D_8007648C->stat = ~0x80;
        D_80076490->ctrl |= 0x10;
    }
    p->send_len++;
    if (p->recv_len != 0xFF) {
        p->recv_buf[p->recv_len] = ret;
    }
    p->recv_len++;
    return ret;
}
