// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "particle.h"

void func_80045B94(Particle* node) {
    if (node->z < -0x1900000) {
        ParticleFree(node);
    } else {
        node->x -= D_8007D2A0[0] >> 1;
        node->y -= D_8007D2A0[1] >> 1;
    }
}
