// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp decomp/SLUS_006.28/src/libpad_padcmd.c
// (MIT, (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "functions.h"

void func_8006655C(PadInfo* p) {
    p->cmd_queued = 0x45;
    p->cmd_data = 0;
    p->cmd_len = 0;
}
