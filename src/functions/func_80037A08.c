// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_80037A08(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    func_80025304_Arg box;
    VECTOR offset;
    EntityData* data;

    SCRIPT_READ8(box.unk0);
    SCRIPT_READ8(box.unk1);
    offset.vx = func_8003BF24_inline();
    offset.vy = func_8003BF24_inline();
    offset.vz = func_8003BF24_inline();
    box.unkE = box.unkA = func_8003BF24_inline();
    box.unkC = func_8003BF24_inline();
    data = ent->data;
    if (data->unk4.half[0] & 0x200) {
        return 1;
    }
    box.unk4.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    box.unk6.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    box.unk8.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    func_80025304(ent->data, ent->matrix.t, &box);
    return 1;
}
