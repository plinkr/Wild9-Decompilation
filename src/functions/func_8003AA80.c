// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"

s32 func_8003AA80(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Particle* node;

    if (ent->unkC.half[1] != 4) {
        return 1;
    }
    node = ent->sprite;
    if (node == NULL) {
        return 1;
    }
    node->sprite->flags |= SPRITE_SCREEN;
    return 1;
}
