// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/hvLh1

#include "types.h"
#include "globals.h"

void func_80011A50(void) {
    EntityData* data;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    func_80019718_Key* key;
    s32 i;

    if (D_80077938 != NULL) {
        data = D_80077938->data;
        anim = data->unk2CC.unk4;
        if (anim != NULL) {
            frame = anim->unk4;
            key = anim->unkC;
            for (i = 0; i < data->unk2CC.unk4->unk0; i++, frame++, key++) {
                key->unk0 = 0;
                key->unk2 = 0;
                key->unk4 = -0x1900;
                key->unk6 = 0;
                key->unk8 = -0x640;
                key->unkA = 0;
                key->unkE = -0xE9;
                key->unk10 = (frame->unk8 + 0x400) & 0xFFF;
                key->unk12 = 0;
            }

            D_8006C394[0] = 0;
            D_8006C394[1] = 0;
            D_8006C394[2] = 0;
            D_8006C3A0[0] = 0;
            D_8006C3A0[1] = 0;
            D_8006C3A0[2] = 0;
        }
    }
}
