// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_8004DD60(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    // Locals: the ROM keeps both constants in saved registers across the loop.
    s32 count = 12;
    s32 type = 1;
    s32 vel[3];
    D_80077B14_Node* node;
    s32 i;

    for (i = 0; i < count; i++) {
        vel[0] = func_8001F820(-0x64, 0x64) << 12;
        vel[1] = (func_8001F7B4() & 0x7F000) - 0x40000;
        vel[2] = func_8001F820(-0x64, 0x64) << 12;
        node = func_80027B64(type, ent->matrix.t, vel, 0);
        if (node != NULL) {
            node->unkC.c.r = func_8001F820(0x40, 0x80);
            node->unkC.c.g = func_8001F820(0x40, 0x80);
            node->unkC.c.b = func_8001F820(0x40, 0x80);
            node->unkC.c.step[0] = 0;
            node->unkC.c.step[1] = 0;
            node->unkC.c.step[2] = 0;
            node->unk30 = 0x4000;
            node->sprite->unk4 = func_8001F820(0x200, 0x280);
        }
    }
}
