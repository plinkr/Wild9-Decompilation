// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "sprite.h"

s32 func_80033270(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    s32 x;
    s32 y;
    s32 z;
    u16 index;
    u16 indirect;
    u16 slot;
    Particle* node;

    if (ent->unkC.half[1] != 4) {
        x = func_8003BEA8_inline();
        y = func_8003BEA8_inline();
        z = func_8003BEA8_inline();
        if (x & 0x4000) {
            x = ctx->unk8[x & 0x3FFF];
        }
        if (y & 0x4000) {
            y = ctx->unk8[y & 0x3FFF];
        }
        if (z & 0x4000) {
            z = ctx->unk8[z & 0x3FFF];
        }
        if (data->props.unkB8 == data->props.unkB6) {
            if (data->props.unkB6 != x) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (data->props.unkBA == data->props.unkB6) {
            if (data->props.unkB6 != y) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (
            data->props.unkBC == data->props.unkB6 && data->props.unkBC != z) {
            data->animTime = 0;
            data->animCurTime = 0;
        }
        data->props.unkB8 = x;
        data->props.unkBA = y;
        data->props.unkBC = z;
        data->animSpeed = 0x100;
        data->animFlags &= 0x7F;
    } else {
        index = func_8003BEA8_inline();
        indirect = func_8003BEA8_inline();
        slot = func_8003BEA8_inline();
        if (indirect != 0) {
            index = ctx->unk8[slot];
        }
        node = ent->sprite;
        if (node != NULL) {
            SpriteInit(node->sprite, index);
            node->flags |= PARTICLE_LOOP;
            node->sprite->scale = data->props.scale;
        }
    }
    return 1;
}
