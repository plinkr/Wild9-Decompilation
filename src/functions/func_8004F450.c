// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

func_80050024_Sound* func_8004F450(s32 id) {
    func_80050024_Sound* snd = NULL;

    if (id & 0x8000) {
        id &= 0xFFF;
        if (D_800776B0 != NULL && id < D_800776B0->unk0) {
            snd = D_800776B8[id];
        }
    } else {
        if (D_800776AC == NULL || id < D_800776AC->unk0) {
            snd = D_800776B4[id];
        }
    }
    return snd;
}
