// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

s32 func_80018B7C(func_80019718_State* from, func_80019718_State* to,
                  func_80018B7C_Out* out) {
    func_80019718_Frame* frame;
    s32 dx;
    s32 dz;
    s32 entry;

    if (from->unkC == to->unkC) {
        dx = to->unk30 - from->unk30;
        if (dx < 0) {
            out->unk10 = -dx;
            out->unk18 = -1;
        } else {
            out->unk10 = dx;
            out->unk18 = 1;
        }
        out->unk14 = to->unk24 - from->unk24;
    } else {
        dx = to->unk20 - from->unk20;
        dz = to->unk28 - from->unk28;
        out->unk10 = func_80022870(dx, dz);
        frame = &from->unk4->unk4[from->unkE];
        entry = D_8006FE08[frame->unk8 & 0xFFF];
        if (-(entry >> 16) * (dx >> 12) + -(s16)entry * (dz >> 12) < 0) {
            out->unk18 = -1;
        } else {
            out->unk18 = 1;
        }
        out->unk14 = to->unk24 - from->unk24;
    }
    return out->unk10;
}
