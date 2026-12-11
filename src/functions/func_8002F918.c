// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"
#include "path.h"

void func_8002F918(ScriptCtx* ctx) {
    PathState state;
    EntityData* data = ctx->unk44->data;
    s32 value = ctx->unk8[4];

    if (data->props.unk45 == -1) {
        value = -value;
    }
    PathStateCopy(&data->pathState, &state);
    PathMove(&state, value << 12, 0);
    data->pathState.slope =
        Atan2((data->pathState.groundY - state.groundY) >> 12, -value);
}
