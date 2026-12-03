// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "gte.h"

// Interpolates the pose between the current frame and the next one at
// position `unk10` (out of the frame's `unk4`).
void func_800185C4(func_80019718_State* state) {
    func_80019718_Frame* frame = &state->unk4->unk4[state->unkE];
    func_80019718_Frame* next;
    VECTOR v;
    s32 i;

    if (frame->unk4 == 0) {
        state->unk30 = frame->unk1C << 12;
        state->unk14 = frame->unk10;
        state->unk18 = frame->unk14;
        state->unk1C = frame->unk18;
        state->unk34 = frame->unk8;
        if (!(state->unk8.half[0] & 0x10)) {
            state->unk36 = frame->unkA;
        }
        state->unk2C = (state->unk18 - frame->unkC) << 12;
    } else {
        next = frame + 1;
        state->unk30 =
            ((next->unk1C - frame->unk1C) * state->unk10 / frame->unk4 +
             frame->unk1C)
            << 12;
        gte_lddp((state->unk10 << 12) / frame->unk4);
        v.vx = next->unk10 - frame->unk10;
        v.vy = next->unk14 - frame->unk14;
        v.vz = next->unk18 - frame->unk18;
        gte_ldlvl(&v);
        gte_gpf12();
        gte_stlvnl(&v);
        state->unk14 = frame->unk10 + v.vx;
        state->unk18 = frame->unk14 + v.vy;
        state->unk1C = frame->unk18 + v.vz;
        v.vx = (next->unk8 - frame->unk8) & 0xFFF;
        if (v.vx > 0x800) {
            v.vx -= 0x1000;
        }
        v.vy = (next->unkA - frame->unkA) & 0xFFF;
        if (v.vy > 0x800) {
            v.vy -= 0x1000;
        }
        v.vz = next->unkC - frame->unkC;
        gte_ldlvl(&v);
        gte_gpf12();
        gte_stlvnl(&v);
        state->unk34 = frame->unk8 + v.vx;
        if (!(state->unk8.half[0] & 0x10)) {
            state->unk36 = frame->unkA + v.vy;
        }
        state->unk2C = (state->unk18 - (frame->unkC + v.vz)) << 12;
    }
    state->unk39 = frame->unk1;
    for (i = 0; i < 2; i++) {
        state->unk3A[i] = frame->unk2[i];
    }
    state->unk14 <<= 12;
    state->unk18 <<= 12;
    state->unk1C <<= 12;
    state->unk20 = state->unk14;
    state->unk28 = state->unk1C;
}
