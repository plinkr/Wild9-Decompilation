// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCARD CARD.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcard_card.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

s32 _card_clear(s32 chan) {
    _new_card();
    return _card_write(chan, 0x3F, 0);
}
