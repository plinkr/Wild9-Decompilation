// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_sys_6.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libcd_sys.h"

s32 CdControlF(u8 com, u8* param) { return cd_cw(com, param, 0, 1) == 0; }
