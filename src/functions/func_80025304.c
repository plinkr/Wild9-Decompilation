// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Takes a box from the pool D_8007D818 (0xF0 of them, D_80077A1C in use) and
// links it into `data`'s list `arg->unk0`, spanning `pos` plus the offset
// `arg->unk4.half..unk8` minus and plus the half size `arg->unkA..unkE` (in
// units of 0x1000). Returns NULL when `data` is NULL or the pool is empty.
func_80027E24_Box* func_80025304(
    EntityData* data, s32* pos, func_80025304_Arg* arg) {
    func_80027E24_Box* box;

    if (data == NULL) {
        D_80077558++;
        return NULL;
    }
    if (D_80077A1C >= 0xF0) {
        func_80025F44(D_800689CC, 0x14, 0x14, 0);
        return NULL;
    }
    D_80077A1C++;
    data->unk30C[arg->unk0]++;
    box = D_80077934;
    D_80077934 = box + 1;
    box->next = data->unk314[arg->unk0];
    data->unk314[arg->unk0] = box;
    box->unk4 = arg->unk0;
    box->unk5 = arg->unk1;
    box->unk6 = 0;
    box->unk7 = 0;
    box->unk8.min[0] = pos[0] + ((arg->unk4.half - arg->unkA) << 12);
    box->unk8.min[1] = pos[1] + ((arg->unk6.half - arg->unkC) << 12);
    box->unk8.min[2] = pos[2] + ((arg->unk8.half - arg->unkE) << 12);
    box->unk8.max[0] = pos[0] + ((arg->unk4.half + arg->unkA) << 12);
    box->unk8.max[1] = pos[1] + ((arg->unk6.half + arg->unkC) << 12);
    box->unk8.max[2] = pos[2] + ((arg->unk8.half + arg->unkE) << 12);
    return box;
}
