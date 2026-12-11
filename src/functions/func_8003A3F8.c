// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "script.h"
#include "rng.h"

s32 func_8003A3F8(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 type;
    s32 i;
    D_80077B14_Node* node;

    base[0] = (func_8003BF24_inline() << 12) + ent->matrix.t[0];
    base[1] = (func_8003BF24_inline() << 12) + ent->matrix.t[1];
    base[2] = (func_8003BF24_inline() << 12) + ent->matrix.t[2];
    range[0] = func_8003BF24_inline();
    range[1] = func_8003BF24_inline();
    // The sixth 16 bit operand is unused.
    g_ScriptPc += 2;
    count = func_8003BE8C_inline();
    type = func_8003BE8C_inline();
    for (i = 0; i < count; i++) {
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = RngRange(range[0], range[1]);
        VectorRotateX(pos, RngNext() & 0xFFF);
        VectorRotateY(pos, RngNext() & 0xFFF);
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        pos[0] += base[0];
        pos[1] += base[1];
        pos[2] += base[2];
        node = func_80027B64(type, pos, vel, 0x24);
        if (node != NULL) {
            node->unkC.c.unk6 = 30;
            node->unkC.c.r = 0x80;
            node->unkC.c.g = 0x80;
            node->unkC.c.b = 0x80;
            node->unkC.c.step[0] = -8;
            node->unkC.c.step[1] = -8;
            node->unkC.c.step[2] = -8;
        }
    }
    return 1;
}
