// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_80033908(EntityProps* arg0, s32 arg1) {
    s32 value = (arg0->unk8 * arg1) >> 8;

    if ((arg0->flags & 0x80) && (arg0->unk45 != 1)) {
        arg0->velocity[0].targetSpeed = -value;
    } else {
        arg0->velocity[0].targetSpeed = value;
    }
    arg0->flags |= 0x08000000;
}
