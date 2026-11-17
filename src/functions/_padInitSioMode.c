// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padmain.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Prepares SIO0 for a transfer with the port being served.
 */
s32 _padInitSioMode(PadInfo* p) {
    D_80076490->ctrl = 0x40;
    D_80076490->ctrl = 0;
    D_80076490->mode = 0xD;
    D_80076490->baud = 0x88;
    setRC2wait(p->cur_id == 8 ? 80 : 145);
    D_80076490->ctrl = D_8007646C != 0 ? 0x3003 : 0x1003;
    if (D_80076484[D_8007646C] >= 0) {
        while (D_80076484[D_8007646C] > 0) {
            D_80076484[D_8007646C]--;
            D_8007644C(&p->tap_info[D_80076484[D_8007646C]]);
        }
        if (D_80076484[D_8007646C] == 0) {
            D_80076484[D_8007646C] = -1;
            D_8007644C(p);
            D_80076450(p);
        }
    }
    if (D_80076490->stat & 0x200) {
        D_80076490->ctrl |= 0x10;
        if (D_80076490->stat & 0x200) {
            while (chkRC2wait() == 0) {
            }
            D_80076490->data = 1;
            // PsyQ 4.4 waits 2000 here; this libpad release waits 100.
            setRC2wait(100);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80076490->data;
            setRC2wait(430);
            while (!(D_8007648C->stat & 0x80)) {
                if (chkRC2wait() != 0) {
                    return 0;
                }
            }
            D_80076490->data = 0x42;
            setRC2wait(60);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80076490->data;
            setRC2wait(430);
            while (!(D_8007648C->stat & 0x80)) {
                if (chkRC2wait() != 0) {
                    return 0;
                }
            }
            D_80076490->data = 1;
            setRC2wait(60);
            if (_padClrIntSio0() == 0) {
                return 0;
            }
            _padWaitRXready();
            D_80076490->data;
            return 0;
        }
        D_8007648C->stat = ~0x80;
    }
    if (p->unk_50 != 0 && p->cmd_queued != 0) {
        return 0;
    }
    return 1;
}
