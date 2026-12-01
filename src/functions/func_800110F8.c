// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/uuwzM

#include "functions.h"
#include "decomp.h"

void func_800110F8(func_80019718_Key* key, func_80019718_Frame* frame) {
    if (frame->unk4 != 0) {
        key[1].unk0 = key[0].unk0;
        key[1].unk2 = key[0].unk2;
        key[1].unk4 = key[0].unk4;
        key[1].unk6 = key[0].unk6;
        key[1].unk8 = key[0].unk8;
        key[1].unkA = key[0].unkA;
        key[1].unkE = key[0].unkE;
        key[1].unk10 = (frame[1].unk8 + key[0].unk10 - frame[0].unk8) & 0xFFF;
        key[1].unk12 = key[0].unk12;
    }
}
