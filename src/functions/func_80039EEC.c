// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"
#include "particle.h"

s32 func_80039EEC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 off[3];
    s32 range[3];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 type;
    s32 i;
    Particle* node;

    off[0] = func_8003BF24_inline() << 12;
    off[1] = func_8003BF24_inline() << 12;
    off[2] = func_8003BF24_inline() << 12;
    range[0] = func_8003BF24_inline();
    range[1] = func_8003BF24_inline();
    range[2] = func_8003BF24_inline();
    // The seventh 16 bit operand is unused.
    g_ScriptPc += 2;
    count = func_8003BE8C_inline();
    type = func_8003BE8C_inline();
    pos[0] = ent->matrix.t[0] + off[0] + (RngBelow(range[0]) << 12);
    pos[1] = ent->matrix.t[1] + off[1] + (RngBelow(range[1]) << 12);
    pos[2] = ent->matrix.t[2] + off[2] + (RngBelow(range[2]) << 12);
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < count; i++) {
        node = ParticleSpawn(type, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
        }
    }
    return 1;
}
