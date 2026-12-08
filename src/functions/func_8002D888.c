// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "world.h"

void func_8002D888(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Entity* first = ScriptSelectEntity(ent, ctx->unk8[4]);
    Entity* second = ScriptSelectEntity(ent, ctx->unk8[5]);

    if (first != NULL && second != NULL) {
        EntityCopyTransform(first, second, 0);
    }
}
