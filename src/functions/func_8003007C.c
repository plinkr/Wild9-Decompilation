// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "rng.h"

void func_8003007C(Particle* node) {
    node->color.c.r = RngNext() & 0x7F;
    node->color.c.g = RngNext() & 0x7F;
    node->color.c.b = RngNext() & 0x7F;
    node->x += D_8006E554[(((s32)node >> 4) + g_LogicFrameCount) & 0xF];
    node->y += D_8006E554[(((s32)node >> 4) + g_LogicFrameCount + 8) & 0xF];
}
