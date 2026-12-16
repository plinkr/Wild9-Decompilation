// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

s32 func_8003AD4C(ScriptCtx* ctx) {
    s32 which = func_8003BE8C_inline();
    s32 index = func_8003BE8C_inline();
    EntityData* data = ctx->unk44->data;
    EntityData* target = (which & 0x80) ? data->contact->data : data;
    CollisionBox* box = target->contactBox;
    s32 value;

    switch (which & 0x7F) {
    case 0:
        value = box->bounds.min[0];
        break;
    case 1:
        value = box->bounds.min[1];
        break;
    case 2:
        value = box->bounds.min[2];
        break;
    case 3:
        value = box->bounds.max[0];
        break;
    case 4:
        value = box->bounds.max[1];
        break;
    case 5:
        value = box->bounds.max[2];
        break;
    case 6:
        value = box->unk5;
        break;
    default:
        value = 0;
        break;
    }
    ctx->unk8[index] = value;
    return 1;
}
