// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "rng.h"

s32 func_80039944(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data;
    Entity* child;
    s32 a;
    s32 b;
    s32 half;
    s32 nb;

    a = -func_8003BF24_inline();
    b = func_8003BF24_inline();
    data = ent->data;
    data->props.gravityScale = func_8003BF24_inline();
    data->props.unk40 =
        func_80024300(data->props.scale, func_8003BEA8_inline(), 8);
    data->props.unkB0 = data->props.unk46;
    half = a >> 1;
    nb = -b;
    for (child = ent->parts; child != NULL; child = child->next) {
        child->unk38.half[0] = 0x1000;
        child->unk38.half[1] = 0x1000;
        child->unk3C = 0x1000;
        child->unk3E = 0;
        child->unk40 = 0;
        child->unk42 = 0;
        child->unkC.half[0] |= PART_SCATTERED;
        child->unk44 = RngRange(nb, b) << 12;
        child->unk48 = RngRange(half, a) << 12;
        child->unk4C = RngRange(nb, b) << 12;
    }
    func_8004F5F4(0, 0x3FFF, 0x40, 1);
    return 1;
}
