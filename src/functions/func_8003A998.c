// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"
#include "script.h"
#include "solid.h"

s32 func_8003A998(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 flags;
    s32 value;
    s32 dist;
    VECTOR d;

    flags = func_8003BE8C_inline();
    value = 0;
    if (g_CameraShakeTimer == 1 ||
        ((flags & 0x80) && g_CameraShakeTimer == -1)) {
        d.vx = (ent->matrix.t[0] - g_ShakeSource[0]) >> 12;
        d.vy = (ent->matrix.t[1] - g_ShakeSource[1]) >> 12;
        d.vz = (ent->matrix.t[2] - g_ShakeSource[2]) >> 12;
        dist = ApproxDist3d(&d);
        if (dist < 10000) {
            value = 10000 - dist;
        }
    }
    ctx->unk8[flags & 0x7F] = value;
    return 1;
}
