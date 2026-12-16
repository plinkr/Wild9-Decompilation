// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "particle.h"

void func_8004DAA4(s32 arg0, void* arg1, s32* arg2) {
    s32 zero[3];

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;
    ParticleSpawn(2, &arg2[1], zero, 0);
}
