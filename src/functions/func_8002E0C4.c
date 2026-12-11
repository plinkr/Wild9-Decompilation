// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "camera.h"

// Command handler (table D_8006E7EC).
void func_8002E0C4(ScriptCtx* ctx) {
    Entity* target = ctx->unk44;

    CameraShakeRequest(&target->matrix.t[0], ctx->unk8[4], 1);
}
