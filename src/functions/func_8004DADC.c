// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "rng.h"
#include "particle.h"

void func_8004DADC(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;

    vel[0] = RngRange(-500, 500);
    vel[1] = RngRange(-500, 500);
    vel[2] = 700;
    VectorRotateX(vel, data->props.rot[0].angle);
    VectorRotateY(vel, data->props.facingAngle + data->pathState.angle);
    vel[0] <<= 9;
    vel[1] <<= 9;
    vel[2] <<= 9;
    node = ParticleSpawn(7, spot->pos, vel, 0x20);
    if (node != NULL) {
        node->x += RngRange(-100, 100) << 12;
        node->y += RngRange(-100, 100) << 12;
        node->z += RngRange(-100, 100) << 12;
        node->color.c.r = 0x80;
        node->color.c.g = 0x80;
        node->color.c.b = 0x60;
        node->color.c.step[0] = RngRange(-0x18, -0x10);
        node->color.c.step[1] = RngRange(-0x20, -0x18);
        node->color.c.step[2] = RngRange(-4, -2);
        node->sprite->scale = RngRange(0x1C0, 0x280);
    }
}
