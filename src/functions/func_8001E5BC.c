// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001E5BC(void) {
    D_8007D1B0[0] = D_80075F0C;
    D_80075F0C->next = NULL;
    D_8007D1B0[0]->prev = NULL;
    D_8007D1B0[0]->unk8 = NULL;
    D_8007D1B0[0]->unkC = NULL;
    // A free block's unk10 is minus its usable size; the heap ends at
    // 0x801FF000.
    D_8007D1B0[0]->unk10 =
        -(0x801FF000 - (s32)D_80075F0C - (s32)sizeof(D_80075F0C_Block));
    D_8007D1B0[2] = NULL;
    D_80077550 = 0;
    D_80077554 = 1;
    D_80077950[0] = NULL;
    D_80077950[1] = NULL;
    D_8007D1B0[1] = D_8007D1B0[0];
}
