// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "decomp.h"

s32 func_80017C84(func_80019718_State* state, func_80019718_Anim* anim,
                  func_80019718_Frame* frame, s32 dir) {
    func_8001FD54_Clnk* link;
    func_80019718_Anim* next;
    func_80019718_Frame* dest;

    if (frame->unkE < 0xFF) {
        link = &anim->unk8[frame->unkE];
        if (!(link->unk0 & 0x80) && ((link->unk0 & 1) ? dir > 0 : dir < 0)) {
            next = &state->unk0[link->unk2];
            dest = &next->unk4[link->unk4];
            if ((dest->unk14 + (state->unk3C >> 2)) << 12 >= state->unk24) {
                state->unkC = link->unk2;
                state->unk4 = next;
                state->unkE = link->unk4;
                state->unk10 = 0;
                return 1;
            }
        }
    }
    return 0;
}
