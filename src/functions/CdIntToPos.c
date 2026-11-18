// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_s_002.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
static inline s32 cd_itob(s32 n) { return ((n / 10) << 4) + (n % 10); }

CdlLOC* CdIntToPos(s32 i, CdlLOC* p) {
    i += 150;
    p->sector = cd_itob(i % 75);
    p->second = cd_itob(i / 75 % 60);
    p->minute = cd_itob(i / 75 / 60);
    return p;
}
