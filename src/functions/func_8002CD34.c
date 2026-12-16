// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "particle.h"
#include "solid.h"

void func_8002CD34(ScriptCtx* ctx) {
    s32 offset[3];
    VECTOR delta;
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Particle* node;
    s32 value;
    s32 count;
    s32 type;
    s32 i;

    if (D_800777E0 == NULL) {
        value = 0x100;
    } else {
        delta.vx = (D_800777E0->pathState.x - data->pathState.x) >> 12;
        delta.vy = (D_800777E0->pathState.y - data->pathState.y) >> 12;
        delta.vz = (D_800777E0->pathState.z - data->pathState.z) >> 12;
        value = ApproxDist3d(&delta);
        if (value < 1000) {
            value = 0x100;
        }
        if (value > 9000) {
            value = 0;
        } else {
            value = ((10000 - value) << 8) / 8000;
        }
    }
    value = value * data->props.unk34 / 333;
    if (value > 10) {
        if (value > 255) {
            value = 255;
        }
        func_8001DA34(0, 12, value);
        if (value > 200) {
            value = 200;
        }
        func_8001DA70(0, 20, value);
    }
    count = ctx->unk8[4];
    type = ctx->unk8[5];
    for (i = 0; i < count; i++) {
        offset[0] = RngRange(-100, 100) << 12;
        offset[1] = (RngNext() & 0x7F000) - 0x40000;
        offset[2] = RngRange(-100, 100) << 12;
        node = ParticleSpawn(type, ent->matrix.t, offset, 0);
        if (node != NULL) {
            node->delay = RngNext() & 3;
            node->color.c.r = RngRange(0x40, 0x80);
            node->color.c.g = RngRange(0x40, 0x80);
            node->color.c.b = RngRange(0x40, 0x80);
            if (type == 0x11) {
                node->color.c.b = node->color.c.r = node->color.c.g >> 2;
            }
            node->color.c.step[0] = 0;
            node->color.c.step[1] = 0;
            node->color.c.step[2] = 0;
            node->accelY = 0x4000;
            node->rotZ = RngNext();
            node->sprite->scale = RngRange(0x200, 0x280);
        }
    }
}
