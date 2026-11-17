// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "functions.h"

void func_80065E04(PadInfo* p) {
    switch (p->seq) {
    case 2:
        func_80066570(p, p->index);
        break;
    case 3:
        func_80066590(p, p->index);
        break;
    case 4:
        if (p->count == 0) {
            func_800665B0(p, p->index);
        } else {
            func_800665D0(p);
        }
        break;
    }
}
