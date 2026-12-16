// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "script.h"
#include "rng.h"
#include "particle.h"

s32 func_8003A0DC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 length;
    s32 count;
    s32 type;
    s32 lo;
    s32 hi;
    s32 i;
    s32 angle0;
    s16 angle1;
    s32* sc;
    Particle* node;

    base[0] = (func_8003BF24_inline() << 12) + ent->matrix.t[0];
    base[1] = (func_8003BF24_inline() << 12) + ent->matrix.t[1];
    base[2] = (func_8003BF24_inline() << 12) + ent->matrix.t[2];
    range[0] = func_8003BF24_inline();
    range[1] = func_8003BF24_inline();
    length = func_8003BF24_inline();
    count = func_8003BE8C_inline();
    type = func_8003BE8C_inline();
    lo = func_8003BE8C_inline() << 3;
    hi = func_8003BE8C_inline() << 3;
    for (i = 0; i < count; i++) {
        angle0 = RngNext();
        angle1 = (angle0 >> 12) & 0xFFF;
        angle0 &= 0xFFF;
        pos[0] = 0;
        pos[2] = RngRange(range[0], range[1]);
        sc = &D_8006FE08[angle0];
        pos[1] = ((*sc >> 16) * pos[2]) >> 12;
        pos[2] = ((s16)*sc * pos[2]) >> 12;
        VectorRotateY(pos, angle1);
        if (length != 0) {
            vel[0] = 0;
            vel[2] = length;
            vel[1] = ((*sc >> 16) * vel[2]) >> 12;
            vel[2] = ((s16)*sc * vel[2]) >> 12;
            VectorRotateY(vel, angle1);
            vel[0] <<= 12;
            vel[1] <<= 12;
            vel[2] <<= 12;
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        pos[0] = base[0] + (pos[0] << 12);
        pos[1] = base[1] + (pos[1] << 12);
        pos[2] = base[2] + (pos[2] << 12);
        node = ParticleSpawn(type, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->sprite->scale = RngRange(lo, hi);
        }
    }
    return 1;
}
