// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "decomp.h"

s32 func_80019228(func_80019718_State* state, s32 index) {
    func_80019718_Anim* anim = state->unk4;
    func_80019718_Frame* frame = &anim->unk4[index];
    s32 diff;

    if (frame->unkE < 0xFF && (anim->unk8[frame->unkE].unk0 & 2)) {
        return 0x7FFFFFFF;
    }
    diff = state->unk30 - (frame->unk1C << 12);
    if (diff < 0) {
        diff = -diff;
    }
    return diff;
}
