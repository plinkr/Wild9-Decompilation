// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padportd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void func_80066EB4(PadInfo* p) {
    u8 cmd = p->cmd_queued;

    p->cmd_queued = 0;
    p->cmd_taken = cmd;
}
