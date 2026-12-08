// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003A998(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 flags;
    s32 value;
    s32 dist;
    VECTOR d;

    flags = func_8003BE8C_inline();
    value = 0;
    if (D_80077588 == 1 || ((flags & 0x80) && D_80077588 == -1)) {
        d.vx = (ent->matrix.t[0] - D_8007CDC8[0]) >> 12;
        d.vy = (ent->matrix.t[1] - D_8007CDC8[1]) >> 12;
        d.vz = (ent->matrix.t[2] - D_8007CDC8[2]) >> 12;
        dist = func_80027CA8(&d);
        if (dist < 10000) {
            value = 10000 - dist;
        }
    }
    ctx->unk8[flags & 0x7F] = value;
    return 1;
}
