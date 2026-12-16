// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003346C(ScriptCtx* ctx) {
    u8 arg = func_8003BE8C_inline();
    Entity* ent = ctx->unk44;
    EntityData* data;
    Particle* node;

    switch (ent->unkC.half[1]) {
    case 5:
        data = ent->data;
        if (arg & 0x80) {
            ctx->unk8[arg & 0x7F] = data->animTime >> 8;
        } else {
            ctx->unk8[arg & 0x7F] = data->clip->frameCount;
        }
        break;

    case 4:
        node = ent->sprite;
        if (node != NULL) {
            if (arg & 0x80) {
                ctx->unk8[arg & 0x7F] = node->sprite->framePos >> 8;
            } else {
                ctx->unk8[arg & 0x7F] = node->sprite->sheet->frameCount;
            }
        }
        break;
    }
    return 1;
}
