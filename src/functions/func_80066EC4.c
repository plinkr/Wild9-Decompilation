// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

u8 func_80066EC4(PadInfo* p, s32 mtap) {
    s32 n = p->send_len - 3;

    switch (p->cmd_queued) {
    case 0:
        if (n < 6 && p->act_enable[n] == 0) {
            return 0;
        }
        return (n < p->act_len) ? p->act_data[n] : 0;
    case 0x4D:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0xFF;
    default:
        return (n < p->cmd_len) ? p->cmd_data[n] : 0;
    }
}
