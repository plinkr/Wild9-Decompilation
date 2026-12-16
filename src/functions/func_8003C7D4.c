// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "particle.h"

void func_8003C7D4(void) {
    s32 vel[3];
    s32 pos[3];
    s32 i;

    pos[0] = 0;
    pos[1] = 0;
    pos[2] = 0x4000;
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < 5; i++) {
        D_8007C2C0[i] = ParticleSpawn(0x4F, pos, vel, 1);
        D_8007C2C0[i]->color.c.r = 0;
        D_8007C2C0[i]->color.c.g = 0;
        D_8007C2C0[i]->color.c.b = 0;
    }
}
