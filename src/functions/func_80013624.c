// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80013624(D_8007B350_Slot* slot) {
    func_80026B20_Frame* frame = D_8007C8C0[slot->unk0].obj->frames;
    D_8007BCC0_Entry* entry = D_8007BCC0;
    s32 i;

    if (slot->unkC == 0) {
        slot->unkC = D_80081258.unk0;
    }
    if (slot->unk10 == 0) {
        slot->unk10 = D_80081258.unk2;
    }
    for (i = 0; i < 6; i++) {
        entry->unk4 = D_80069DF8[i];
        entry->unk6 = D_80069E04[i];
        entry->unk0 = D_800774E0[i] * (frame->x1 - frame->x0 + 1);
        entry->unk2 = D_800774E8[i] * (frame->y1 - frame->y0 + 1);
        entry->unk8 = D_800774F0[i];
        entry->unkA = 0;
        entry->unkC = D_800774F8[i];
        entry++;
    }
    slot->unk4 = 6;
    func_80013328(slot);
}
