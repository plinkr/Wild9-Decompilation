// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8002CB14(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;

    func_800286C4(data->contact, ent);
}
