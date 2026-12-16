// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "particle.h"

void func_8003E218(Entity* ent, s32* offset) {
    s32 vel[3];
    s32 pos[3];
    EntityData* data = ent->data;
    Particle* node;

    pos[0] = offset[0];
    pos[1] = offset[1] + (D_80077998 >> 14);
    pos[2] = offset[2];
    VectorRotateZ(pos, -(D_80077870 >> 1));
    VectorRotateY(pos, -D_80077898);
    pos[0] <<= 12;
    pos[1] <<= 12;
    pos[2] <<= 12;
    pos[0] += ent->matrix.t[0];
    pos[1] += ent->matrix.t[1];
    pos[2] += ent->matrix.t[2];
    vel[0] = (data->pathState.x - D_8007D3D0[0]) * 2;
    vel[1] = (data->pathState.y - D_8007D3D0[1]) * 2;
    vel[2] = (data->pathState.z - D_8007D3D0[2]) * 2;
    node = ParticleSpawn(7, pos, vel, 0xE0);
    if (node != NULL) {
        node->sprite->scale = 0x64;
        node->scaleStep = -0x32;
        node->color.c.r = D_80077A44->unk54 << 1;
        node->color.c.g = D_80077A44->unk58 << 1;
        node->color.c.b = D_80077A44->unk5C << 1;
        node->rotY = -D_80077898;
    }
    if (D_80077A44->unk4C == 1) {
        pos[1] = 0x1A8000 - ent->matrix.t[1];
        node = ParticleSpawn(7, pos, vel, 0xE0);
        if (node != NULL) {
            node->sprite->scale = 0x64;
            node->scaleStep = -0x32;
            node->color.c.r = D_80077A44->unk54 >> 1;
            node->color.c.g = D_80077A44->unk58 >> 1;
            node->color.c.b = D_80077A44->unk5C >> 1;
            node->rotY = -D_80077898;
        }
    }
}
