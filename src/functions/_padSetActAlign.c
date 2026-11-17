// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Starts the sequence that sends the six actuator alignment bytes.
 */
s32 _padSetActAlign(PadInfo* p, u8* data) {
    if (D_80076448(p) != 0) {
        return 0;
    }
    p->seq = 1;
    p->send_func = func_8006630C;
    p->align_data = data;
    p->recv_func = func_80066328;
    return 1;
}
