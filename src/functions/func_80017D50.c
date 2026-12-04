// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

s32 func_80017D50(func_80019718_State* state, func_80019718_Anim* anim,
                  s32 delta, s32* moved) {
    func_80019718_Frame* frame;
    s32 pos;
    s32 rest;

    frame = &anim->unk4[state->unkE];
    pos = state->unk10 + delta;

    if (pos < 0) {
        rest = -state->unk10;
        if (func_80017C84(state, anim, frame, delta)) {
            *moved = 1;
        } else if (state->unkE == 0) {
            state->unk10 = 0;
            state->unk8.half[0] |= 2;
            *moved = 0;
        } else {
            state->unkE--;
            if (frame[-1].unk4 != 0) {
                rest--;
                state->unk10 = frame[-1].unk4 - 1;
            } else {
                state->unk10 = 0;
            }
            *moved = 1;
        }
    } else if (pos >= frame->unk4) {
        rest = frame->unk4 - state->unk10;
        frame = &anim->unk4[++state->unkE];
        state->unk10 = 0;
        *moved = 1;
        if (!func_80017C84(state, anim, frame, delta) &&
            state->unkE >= anim->unk0 - 1) {
            state->unk8.half[0] |= 1;
            state->unkE = anim->unk0 - 2;
            frame = &anim->unk4[state->unkE];
            state->unk10 = frame->unk4;
            *moved = 0;
        }
    } else {
        rest = delta;
        state->unk10 = pos;
        *moved = 0;
    }
    return rest;
}
