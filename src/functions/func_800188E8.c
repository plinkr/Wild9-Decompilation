// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

void func_800188E8(func_80019718_State* state, s16 index, s16 start, s16 end) {
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;

    if (state->unk0 != NULL) {
        state->unkC = index;
        anim = &state->unk0[index];
        state->unk4 = anim;
        if (start > anim->unk0 - 1) {
            start = anim->unk0 - 1;
            frame = &anim->unk4[state->unkE];
            end = frame->unk4 - 1;
        }
        state->unkE = start;
        state->unk10 = end;
        func_800185C4(state);
        state->unk24 = state->unk18;
    }
}
