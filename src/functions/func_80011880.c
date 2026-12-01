// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/DdsH8

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80011880(void) {
    EntityData* data;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    func_80019718_Key* key;
    s32 x0;
    s32 x2;
    s32 x4;
    s32 x6;
    s32 x8;
    s32 xA;
    s32 xE;
    s32 x10;
    s32 x12;
    s32 i;
    s32 ok;

    if (D_80077938 != NULL) {
        data = D_80077938->data;
        anim = data->unk2CC.unk4;
        if (anim != NULL) {
            frame = &anim->unk4[data->unk2CC.unkE];
            key = &anim->unkC[data->unk2CC.unkE];
            if (func_80010B00(key, frame) == 0) {
                ok = 1;
                x0 = key->unk0;
                x2 = key->unk2;
                x4 = key->unk4;
                x6 = key->unk6;
                x8 = key->unk8;
                xA = key->unkA;
                xE = key->unkE;
                x10 = key->unk10 - frame->unk8;
                x12 = key->unk12;
                frame++;
                key++;
                for (i = data->unk2CC.unkE + 1; i < data->unk2CC.unk4->unk0;
                     i++, frame++, key++) {
                    if (func_80010B00(key, frame) == 0) {
                        ok = 0;
                    }
                    key->unk0 = x0;
                    key->unk2 = x2;
                    key->unk4 = x4;
                    key->unk6 = x6;
                    key->unk8 = x8;
                    key->unkA = xA;
                    key->unkE = xE;
                    key->unk10 = (frame->unk8 + x10) & 0xFFF;
                    key->unk12 = x12;
                    if (ok == 0) {
                        break;
                    }
                }
            }
        }
    }
}
