// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

s32 func_800192A0(func_80019718_State* state, s8 mode) {
    func_80019718_Anim* anim = state->unk4;
    s32 result;
    s32 last;

    if (anim == NULL) {
        return 0x7FFFFFFF;
    }
    result = 0x7FFFFFF;
    switch (mode) {
    case 0:
        result = func_80019228(state, 0);
        break;
    case 1:
        result = func_80019228(state, anim->unk0 - 1);
        break;
    case 2:
        result = func_80019228(state, 0);
        last = func_80019228(state, anim->unk0 - 1);
        if (last < result) {
            result = last;
        }
        break;
    }
    return result;
}
