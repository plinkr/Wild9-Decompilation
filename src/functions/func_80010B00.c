// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/ySqXz

#include "types.h"
#include "functions.h"
#include "decomp.h"

s32 func_80010B00(func_80019718_Key* key, func_80019718_Frame* frame) {
    if (frame->unk4 != 0) {
        if (ABS(key[0].unk0 - key[1].unk0) >= 2) {
            goto fail;
        }
        if (ABS(key[0].unk2 - key[1].unk2) >= 2) {
            goto fail;
        }
        if (ABS(key[0].unk4 - key[1].unk4) >= 2) {
            goto fail;
        }
        if (ABS(key[0].unk6 - key[1].unk6) >= 2) {
            goto fail;
        }
        if (ABS(key[0].unk8 - key[1].unk8) >= 2) {
            goto fail;
        }
        if (ABS(key[0].unkA - key[1].unkA) >= 2) {
            goto fail;
        }
        if (((key[0].unkE - key[1].unkE) & 0xFFF) >= 2) {
            goto fail;
        }
        if (ABS(((key[0].unk10 - frame[0].unk8) & 0xFFF) -
                ((key[1].unk10 - frame[1].unk8) & 0xFFF)) >= 2) {
            goto fail;
        }
        if (((key[0].unk12 - key[1].unk12) & 0xFFF) >= 2) {
            goto fail;
        }
    }
    return 1;

fail:
    return 0;
}
