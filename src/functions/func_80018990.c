// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80018990(func_80019718_State* state, func_80019718_Anim* anim) {
    func_80019718_Frame* frame;

    if (anim != NULL) {
        state->unkC = 0;
        state->unk8.half[0] = 0;
        state->unk0 = anim;
        state->unk4 = &anim[state->unkC];
        state->unkE = 0;
        state->unk10 = 0;
        state->unk3E = 500;
        state->unk3C = 500;
        state->unk34 = 0;
        frame = &state->unk4->unk4[state->unkE];
        state->unk14 = state->unk20 = frame->unk10 << 12;
        state->unk18 = state->unk24 = frame->unk14 << 12;
        state->unk1C = state->unk28 = frame->unk18 << 12;
    } else {
        state->unk0 = NULL;
        state->unk4 = NULL;
    }
}
