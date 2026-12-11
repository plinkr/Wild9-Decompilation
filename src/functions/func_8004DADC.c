// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "rng.h"

void func_8004DADC(Entity* ent, EntityData* data, func_80043764_Spot* spot) {
    s32 vel[3];
    D_80077B14_Node* node;

    vel[0] = RngRange(-500, 500);
    vel[1] = RngRange(-500, 500);
    vel[2] = 700;
    VectorRotateX(vel, data->props.rot[0].angle);
    VectorRotateY(vel, data->props.unk46 + data->pathState.angle);
    vel[0] <<= 9;
    vel[1] <<= 9;
    vel[2] <<= 9;
    node = func_80027B64(7, spot->unk4, vel, 0x20);
    if (node != NULL) {
        node->unk14 += RngRange(-100, 100) << 12;
        node->unk18 += RngRange(-100, 100) << 12;
        node->unk1C += RngRange(-100, 100) << 12;
        node->unkC.c.r = 0x80;
        node->unkC.c.g = 0x80;
        node->unkC.c.b = 0x60;
        node->unkC.c.step[0] = RngRange(-0x18, -0x10);
        node->unkC.c.step[1] = RngRange(-0x20, -0x18);
        node->unkC.c.step[2] = RngRange(-4, -2);
        node->sprite->unk4 = RngRange(0x1C0, 0x280);
    }
}
