// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

void func_8001BD14(Entity* src, Entity* dst, s32 flags) {
    EntityData* srcData = src->data;
    EntityData* dstData = dst->data;
    func_80019718_State* srcState = &srcData->unk2CC;
    func_80019718_State* dstState = &dstData->unk2CC;
    s32 saved;

    if ((srcData->unk190.unk0 & 0x80) && (dstData->unk190.unk0 & 0x80)) {
        if (flags & 1) {
            saved = dstState->unk24;
            func_80018A28(srcState, dstState);
            dstState->unk24 = saved;
        } else {
            func_80018A28(srcState, dstState);
            dst->unk18.t[1] = src->unk18.t[1];
        }
        dst->unk18.t[0] = src->unk18.t[0];
        dst->unk18.t[2] = src->unk18.t[2];
        dstData->unk190.unk45 = srcData->unk190.unk45;
        dstData->unk190.unk46 = srcData->unk190.unk46;
        dstData->unk190.unkB0 = srcData->unk190.unkB0;
    }
}
