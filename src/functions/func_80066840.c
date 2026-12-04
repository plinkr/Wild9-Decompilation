// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padif.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Step 4 of a controller transfer: moves the remaining payload bytes,
 * polling for each acknowledge, then appends the last byte received.
 * Returns 0, -3 when an acknowledge times out, or a negative I/O error.
 */
s32 func_80066840(PadInfo* p) {
    s32 i;
    s32 ret;
    s32 mtap;
    s32 chan;
    s32 id;
    PadInfo* q;

    D_80076438(p);
    mtap = 0;
    if (D_80076478 != 0) {
        // The ID byte goes through an int, as in _padSioRW and _padSioRW2:
        // its high nibble is then taken with sra, as in the ROM.
        id = p->recv_buf[0];
        if ((id >> 4) == 8) {
            mtap = p->cmd_queued == 0;
        }
    }
    if (mtap != 0) {
        for (i = -1; i < 4; i++) {
            if (--D_800764A4 <= 0) {
                break;
            }
            if (i >= 0) {
                D_80076438(&p->tap_info[i]);
            }
            ret = _padSioRW2(p, D_80076434(p, 1));
            if (ret < 0) {
                return ret;
            }
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return -3;
            }
        }
    }
    q = 0;
    chan = D_8007646C == 0;
    for (; D_800764A4 > 1; D_800764A4--) {
        if (D_80076484[chan] < 0) {
            break;
        }
        if (D_80076484[chan] > 0) {
            q = D_80076460[chan].tap_info + D_80076484[chan] - 1;
            D_8007644C(q);
        }
        switch (D_80076484[chan]) {
        case 4:
            D_80076484[chan] = 3;
            break;
        case 3:
            D_8007644C(q - 1);
            D_80076484[chan] = 1;
            break;
        case 0:
        case 1:
            q = &D_80076460[chan];
            D_8007644C(q);
            D_80076450(q);
            D_80076484[chan] = -1;
            break;
        }
        ret = _padSioRW(p, D_80076434(p, mtap));
        if (ret < 0) {
            return ret;
        }
        setRC2wait(0x3C);
        if (_padClrIntSio0() == 0) {
            return -3;
        }
    }
    while (--D_800764A4 > 0) {
        ret = _padSioRW(p, D_80076434(p, mtap));
        if (ret < 0) {
            return ret;
        }
        if (D_800764A8->baud != 0x22) {
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                return -3;
            }
        }
    }
    _padWaitRXready();
    p->recv_buf[p->recv_len++] = D_800764A8->data;
    D_8007642C(0);
    return 0;
}
