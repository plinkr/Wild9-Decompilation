// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "rng.h"
#include "particle.h"
#include "script_native.h"

void func_8004D44C(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 vel[3];
    Particle* node;
    EntityData* other;

    if (D_8007B350.vars.rigSparkTimer != 0) {
        D_8007B350.vars.rigSparkTimer--;
        if (!(g_LogicFrameCount & 1)) {
            vel[0] = ((RngNext() & 0xF) - 8) << 12;
            vel[1] = -((RngNext() & 0xF) + 0x10) << 12;
            vel[2] = ((RngNext() & 0xF) - 8) << 12;
            node = ParticleSpawn(7, spot->pos, vel, 0x24);
            if (node != NULL) {
                node->color.c.life = 0x40;
                if (g_RigHeldActor != NULL &&
                    ((other = g_RigHeldActor->data)->props.grabFlags &
                     GRAB_SWING)) {
                    node->color.c.r = 0x18;
                    node->color.c.g = 0x30;
                    node->color.c.b = 0x20;
                } else if (D_8007B350.vars.rigRedBeam != 0) {
                    node->color.c.r = 0x30;
                    node->color.c.g = 0x20;
                    node->color.c.b = 0x18;
                } else {
                    node->color.c.r = 0x18;
                    node->color.c.g = 0x20;
                    node->color.c.b = 0x30;
                }
                node->color.c.step[0] = -1;
                node->color.c.step[1] = -1;
                node->color.c.step[2] = -1;
            }
        }
    }
}
