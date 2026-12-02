// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Returns the id of the first loaded sound of a bank, or -1.
s32 func_8004F4C8(s32 id) {
    u32 i;

    if (id & 0x8000) {
        if (D_800776B0 != NULL) {
            for (i = 0; D_800776B8[i] == NULL && i < D_800776B0->unk0; i++) {
            }
            if (i < D_800776B0->unk0) {
                return i | 0x8000;
            }
        }
    } else {
        if (D_800776AC != NULL) {
            for (i = 0; D_800776B4[i] == NULL && i < D_800776AC->unk0; i++) {
            }
            if (i < D_800776AC->unk0) {
                return i;
            }
        }
    }
    return -1;
}
