// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "functions.h"

/**
 * Send step of the sequence that reads a new controller's counts.
 */
void _padSendAtLoadInfo(PadInfo* p) {
    switch (p->seq) {
    case 2:
        func_8006655C(p);
        break;
    case 3:
        func_80066570(p, p->cur_ex_offs);
        break;
    case 4:
        func_800665B0(p, p->index);
        break;
    }
}
