// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Uploads the samples of a sound bank to SPU RAM: bank 0 at 0x1010, bank
// 0x8000 right after bank 0's samples.
void func_8004F260(s32 bank, u8* data) {
    D_800776AC_Bank* bk;
    func_80050024_Sound* snd;
    u32 base;
    s32 i;

    if (bank == 0) {
        if (D_800776AC == NULL) {
            exit(0);
        }
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(0x1010);
        base = 0x1010;
        SpuRead(data, D_800776AC->unk8);
        SpuIsTransferCompleted(1);
        bk = D_800776AC;
        snd = bk->unkC;
        i = 0;
        do {
            snd->unk4 += base;
            i++;
            snd++;
        } while (i != bk->unk4);
    } else {
        if (D_800776AC == NULL) {
            exit(0);
        }
        if (D_800776B0 == NULL) {
            exit(0);
        }
        base = D_800776AC->unk8 + 0x1010;
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(base);
        SpuRead(data, D_800776B0->unk8);
        SpuIsTransferCompleted(1);
        bk = D_800776B0;
        snd = bk->unkC;
        i = 0;
        do {
            snd->unk4 += base;
            i++;
            snd++;
        } while (i != bk->unk4);
    }
}
