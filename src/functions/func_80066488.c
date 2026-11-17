// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "functions.h"

void func_80066488(PadInfo* p) {
    switch (p->seq) {
    case 2:
        p->cmd_queued = 0x44;
        p->cmd_data = &p->mode_offs;
        p->cmd_len = 2;
        break;
    case 3:
        p->cmd_queued = 0x4D;
        p->cmd_data = p->act_align;
        p->cmd_len = 6;
        break;
    }
}
