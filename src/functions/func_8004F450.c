// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

func_80050024_Sound* func_8004F450(s32 id) {
    s32 index;
    func_80050024_Sound* snd;

    snd = NULL;
    if (id & 0x8000) {
        index = id & 0xFFF;
        if ((D_800776B0 != NULL) && (index < *D_800776B0)) {
            snd = D_800776B8[index];
        }
    } else if ((D_800776AC == NULL) || (id < *D_800776AC)) {
        snd = D_800776B4[id];
    }
    return snd;
}
