// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

void func_8004D44C(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;
    EntityData* other;

    if (D_8007B350.vars.unk4E0 != 0) {
        D_8007B350.vars.unk4E0--;
        if (!(g_LogicFrameCount & 1)) {
            vel[0] = ((func_8001F7B4() & 0xF) - 8) << 12;
            vel[1] = -((func_8001F7B4() & 0xF) + 0x10) << 12;
            vel[2] = ((func_8001F7B4() & 0xF) - 8) << 12;
            node = func_80027B64(7, spot->unk4, vel, 0x24);
            if (node != NULL) {
                node->unkC.c.unk6 = 0x40;
                if (D_80077864 != NULL &&
                    ((other = D_80077864->data)->unk190.unk3A & 0x10)) {
                    node->unkC.c.r = 0x18;
                    node->unkC.c.g = 0x30;
                    node->unkC.c.b = 0x20;
                } else if (D_8007B350.vars.unk2E8 != 0) {
                    node->unkC.c.r = 0x30;
                    node->unkC.c.g = 0x20;
                    node->unkC.c.b = 0x18;
                } else {
                    node->unkC.c.r = 0x18;
                    node->unkC.c.g = 0x20;
                    node->unkC.c.b = 0x30;
                }
                node->unkC.c.step[0] = -1;
                node->unkC.c.step[1] = -1;
                node->unkC.c.step[2] = -1;
            }
        }
    }
}
