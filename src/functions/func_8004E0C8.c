// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "path.h"
#include "rng.h"

void func_8004E0C8(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    s32 pos[3];
    PathState state;
    D_80077B14_Node* node;

    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    node = func_80027B64(0x12, spot->unk4, vel, 0x24);
    if (node != NULL) {
        node->unkC.c.unk6 = 4;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x80;
        node->unkC.c.step[0] = -0x20;
        node->unkC.c.step[1] = -0x20;
        node->unkC.c.step[2] = -0x20;
    }
    PathStateCopy(&data->pathState, &state);
    PathMove(&state,
             (s16)D_8006FE08[data->props.unk46 & 0xFFF] * data->unk160[0], 0);
    pos[0] = state.pathX;
    pos[1] = state.groundY;
    pos[2] = state.pathZ;
    func_800510C8(&D_80073E30, spot->unk4, pos);
    func_80051194(&D_80073E30, spot->unk4, pos);
    func_800518B4(&D_80073E30, data);
    if ((RngNext() & 3) == 0) {
        node = func_80027B64(0x13, pos, vel, 0x24);
        if (node != NULL) {
            node->unkC.c.unk6 = 0xF;
            node->unk44 = 0x40;
            node->unkC.c.r = 0x80;
            node->unkC.c.g = 0x80;
            node->unkC.c.b = 0x80;
            node->unkC.c.step[0] = -8;
            node->unkC.c.step[1] = -8;
            node->unkC.c.step[2] = -8;
            node->unk3A = state.angle + 0x400;
            node->sprite->unkC |= 8;
            node->sprite->unk4 = RngRange(0x40, 0x200);
        }
    }
}
