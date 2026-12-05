// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"

s32 func_800363A0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    EntityData* other;
    Entity* target;
    u8 mode;
    u8 index;

    ent = ctx->unk44;
    if (IS_BAD_PTR(ent) || IS_BAD_PTR(data = ent->data)) {
        D_80077558 += 1;
        return 1;
    }
    mode = func_8003BF08_inline();
    index = func_8003BF08_inline();
    switch (mode) {
    case 0:
        data->unk3B4.unk4 = data->unk3B4.unk0;
        data->unk3B4.unkC = data->unk3B4.unk8;
        break;
    case 1:
        data->unk3B4.unk8 = data->unk3B4.unkC;
        data->unk3B4.unk0 = target = data->unk3B4.unk4;
        if (target == NULL) {
            break;
        }
        other = target->data;
        if (other->unk0 != data->unk3B4.unk8) {
            data->unk3B4.unk0 = NULL;
            break;
        }
        if (IS_BAD_PTR(target)) {
            data->unk3B4.unk0 = NULL;
            data->unk3B4.unk8 = 0;
            D_80077558 += 1;
            break;
        }
        func_80018D98(data);
        return 1;
    case 2:
        target = data->unk3D8;
        if (target != NULL) {
            other = target->data;
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            return 1;
        }
        data->unk3B4.unk0 = NULL;
        break;
    case 3:
        target = D_80077760;
        if (target != NULL) {
            other = target->data;
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            return 1;
        }
        data->unk3B4.unk0 = NULL;
        break;
    case 4:
        target = data->unk3D0;
        if (target != NULL) {
            other = target->data;
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            return 1;
        }
        data->unk3B4.unk0 = NULL;
        break;
    case 5:
        target = data->unk3D4;
        if (target != NULL) {
            other = target->data;
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            return 1;
        }
        data->unk3B4.unk0 = NULL;
        break;
    case 6:
        target = D_80077938;
        if (target != NULL) {
            other = target->data;
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            return 1;
        }
        data->unk3B4.unk0 = NULL;
        break;
    case 7:
        target = (Entity*)ctx->unk8[index];
        if (target != NULL) {
            other = target->data;
            if (other->unk0 == 0 || (other->unk4.half[0] & 0x11)) {
                data->unk3B4.unk0 = NULL;
                break;
            }
            data->unk3B4.unk0 = target;
            data->unk3B4.unk8 = other->unk0;
            func_80018D98(data);
            break;
        }
        data->unk3B4.unk0 = NULL;
        break;
    default:
        D_80077558 += 1;
        break;
    }
    return 1;
}
