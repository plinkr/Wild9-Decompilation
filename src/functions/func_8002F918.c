// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002F918(ScriptCtx* ctx) {
    func_80019718_State state;
    EntityData* data = ctx->unk44->data;
    s32 value = ctx->unk8[4];

    if (data->unk190.unk45 == -1) {
        value = -value;
    }
    func_80018A28(&data->unk2CC, &state);
    func_80017F00(&state, value << 12, 0);
    data->unk2CC.unk36 =
        func_800228AC((data->unk2CC.unk18 - state.unk18) >> 12, -value);
}
