// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Adds a box (func_80025304) around every other point of the object's trail
// (EntityData.unk3E4), at most the last 0x12, skipping points flagged 1, and
// tags each box with its point's slot.
void func_8002B76C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    func_8004C8F0_Obj* trail = data->unk3E4;
    func_80025304_Arg arg;
    s32 pos[3];
    s32 count;
    s32 index;
    s32 slot;
    s32 n;

    pos[0] = trail->unk4[0];
    pos[1] = trail->unk4[1];
    pos[2] = trail->unk4[2];
    arg.unk0 = 1;
    arg.unk1 = 100;
    arg.unkA = 300;
    arg.unkC = 300;
    arg.unkE = 300;
    count = trail->unk1;
    if (count < 2) {
        return;
    }
    index = trail->unk0;
    if (count >= 0x13) {
        index += count - 0x12;
        count = 0x12;
    }
    index += count & 1;
    for (n = count & ~1; n > 0; n -= 2, index += 2) {
        func_8004C8F0_Point* point;
        func_80027E24_Box* box;

        slot = index & 0x1F;
        point = &trail->unk1C[slot];
        if (point->unk0 & 1) {
            continue;
        }
        arg.unk4.half = (point->unk4[0] - pos[0]) >> 12;
        arg.unk6.half = (point->unk4[1] - pos[1]) >> 12;
        arg.unk8.half = (point->unk4[2] - pos[2]) >> 12;
        box = func_80025304(data, pos, &arg);
        if (box != NULL) {
            box->unk5 = slot;
        }
    }
}
