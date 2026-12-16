// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "solid.h"

s32 func_80034860(ScriptCtx* ctx) {
    VECTOR delta;
    EntityData* data = ctx->unk44->data;
    s32 value;

    delta.vx = (data->pathState.x - g_CameraPosition[0]) >> 12;
    delta.vy = (data->pathState.y - g_CameraPosition[1]) >> 12;
    delta.vz = (data->pathState.z - g_CameraPosition[2]) >> 12;
    value = ApproxDist3d(&delta) - 4000;
    if (value < 0) {
        value = 0;
    }
    if (value > 0x4000) {
        value = 0x4000;
    }
    value = 0x3FFF - (value * 0x3FFF >> 14);
    if (value > 0x3FFF) {
        value = 0x3FFF;
    }
    if (value < 0) {
        value = 0;
    }
    return value;
}
