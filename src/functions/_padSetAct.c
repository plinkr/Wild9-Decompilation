// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"

void _padSetAct(u8* a0, s32 a1, s32 a2) {
    *(s32*)(a0 + 0x28) = a1;
    a0[0x34] = a2;
}
