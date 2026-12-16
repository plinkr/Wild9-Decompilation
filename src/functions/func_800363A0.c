// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"
#include "path.h"
#include "world.h"

s32 func_800363A0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    EntityData* other;
    Entity* target;
    u8 mode;
    u8 index;

    ent = ctx->unk44;
    if (IS_BAD_PTR(ent) || IS_BAD_PTR(data = ent->data)) {
        g_ErrorCount += 1;
        return 1;
    }
    mode = func_8003BF08_inline();
    index = func_8003BF08_inline();
    switch (mode) {
    case 0:
        data->target.unk4 = data->target.entity;
        data->target.unkC = data->target.generation;
        break;
    case 1:
        data->target.generation = data->target.unkC;
        data->target.entity = target = data->target.unk4;
        if (target == NULL) {
            break;
        }
        other = target->data;
        if (other->generation != data->target.generation) {
            data->target.entity = NULL;
            break;
        }
        if (IS_BAD_PTR(target)) {
            data->target.entity = NULL;
            data->target.generation = 0;
            g_ErrorCount += 1;
            break;
        }
        EntityTargetUpdateNow(data);
        return 1;
    case 2:
        target = data->contact;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 3:
        target = D_80077760;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 4:
        target = data->parent;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 5:
        target = data->held;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 6:
        target = g_PlayerEntity;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 7:
        target = (Entity*)ctx->unk8[index];
        if (target != NULL) {
            other = target->data;
            if (other->generation == 0 || (other->unk4.half[0] & 0x11)) {
                data->target.entity = NULL;
                break;
            }
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            break;
        }
        data->target.entity = NULL;
        break;
    default:
        g_ErrorCount += 1;
        break;
    }
    return 1;
}
