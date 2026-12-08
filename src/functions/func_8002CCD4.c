// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002CCD4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    func_80028754(ent, data->contact);
}
