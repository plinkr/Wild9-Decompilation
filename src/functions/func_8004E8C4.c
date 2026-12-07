// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"

void func_8004E8C4(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    s32 pos[3];
    s32 angle;
    s32 sc;
    D_80077B14_Node* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    // The spot address seeds the phase, so each spot turns differently.
    angle = (((s32)spot << 1) >> 2) + g_LogicFrameCount;
    if ((s32)spot & 0x10) {
        angle = -angle;
    }
    sc = D_8006FE08[(angle << 8) & 0xF00];
    pos[0] = spot->unk4[0] + (sc >> 16) * 45;
    pos[1] = spot->unk4[1] + (s16)sc * 45;
    pos[2] = spot->unk4[2];
    node = func_80027B64(0x38, pos, vel, 4);
    if (node != NULL) {
        node->unkC.c.unk6 = 1;
        node->sprite->unk4 = 0x180;
        node->unk3C = angle << 7;
    }
}
