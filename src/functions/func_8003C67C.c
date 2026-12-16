// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "particle.h"

void func_8003C67C(void) {
    s32 vel[3];
    s32 pos[3];
    s32 i;

    pos[0] = 0x4000;
    pos[1] = 0;
    pos[2] = 0;
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < 6; i++) {
        if (D_80077A44 == &D_8006FA94) {
            D_8007D3A8[i] = ParticleSpawn(i < 2 ? 0x4D : 0x4E, pos, vel, 1);
        } else {
            D_8007D3A8[i] = ParticleSpawn(i == 1 ? 0x4D : 0x4E, pos, vel, 1);
        }
        D_8007D3A8[i]->sprite->frameStep = 0;
        if (D_80077A44 == &D_8006FA94 && i == 0) {
            D_8007D3A8[0]->sprite->framePos = 0x100;
        } else {
            D_8007D3A8[i]->sprite->framePos = 0;
        }
    }
    func_8003C460();
}
