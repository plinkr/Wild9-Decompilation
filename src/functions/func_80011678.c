// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/xH8Mh

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80011678(void) {
    EntityData* data;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    func_80019718_Key* key;
    s32 index;
    s32 i;
    s32 ok;

    if (D_80077938 != NULL) {
        data = D_80077938->data;
        anim = data->unk2CC.unk4;
        if (anim != NULL) {
            index = data->unk2CC.unkE;
            frame = &anim->unk4[index];
            key = &anim->unkC[index];
            while ((frame->unkF & 1) && index != 0) {
                index--;
                frame--;
                key--;
            }

            func_80011170(key, frame);

            ok = 1;
            for (i = index; i < data->unk2CC.unk4->unk0; i++, frame++, key++) {
                if (func_80010B00(key, frame) == 0) {
                    ok = 0;
                }
                key->unk2 += D_8006C394[1];
                key->unk4 += D_8006C394[2];
                key->unkE += D_8006C3A0[0];
                key->unk10 += D_8006C3A0[1];
                if (ok == 0) {
                    break;
                }
            }

            if (frame->unk4 != 0) {
                func_800111FC(key + 1, frame + 1);
            }

            func_800111FC(&data->unk2CC.unk4->unkC[index],
                          &data->unk2CC.unk4->unk4[index]);

            D_8006C394[0] = 0;
            D_8006C394[1] = 0;
            D_8006C394[2] = 0;
            D_8006C3A0[0] = 0;
            D_8006C3A0[1] = 0;
            D_8006C3A0[2] = 0;
        }
    }
}
