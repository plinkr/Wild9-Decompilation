// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "types.h"
#include "frame.h"
#include "rng.h"

void func_8004E5D0(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    SVECTOR dir;
    s32 angle;
    D_80077B14_Node* node;

    if (!(g_LogicFrameCount & 1)) {
        angle = RngRange(-0xC0, 0xC0) + 0x100;
        dir.vx = 0;
        dir.vy = (D_8006FE08_HI(angle & 0xFFF) * 75) >> 11;
        dir.vz = (-((s16)D_8006FE08[angle & 0xFFF] * 150) >> 12) +
                 (RngNext() & 0x1F);
        gte_SetRotMatrix(&ent->matrix);
        gte_ldv0(&dir);
        gte_rtv0();
        gte_stlvnl(vel);
        vel[0] <<= 11;
        vel[1] <<= 11;
        vel[2] <<= 11;
        node = func_80027B64(0x35, spot->unk4, vel, 0);
        if (node != NULL) {
            node->unkC.c.unk6 = 0x1E;
            node->unkC.c.b = 0;
            node->sprite->unk4 = RngRange(0x166, 0x200);
        }
    }
}
