// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004D810(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];

    if ((func_8001F7B4() & 0xFF) < 0x20) {
        vel[2] = 0;
        vel[1] = 0;
        vel[0] = 0;
        func_80027B64(4, spot->unk4, vel, 0);
    }
}
