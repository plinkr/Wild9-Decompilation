// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80051EC0(void) {
    D_8007D248_Entry* ent;
    s32 i;

    ent = D_8007D248;
    ent->unk0 = (D_80081258.unk0 >> 4) + 2;
    ent->unk2 = 5;
    ent->unk4[0] = 0;
    ent->unk4[1] = 0;
    ent->unkC[0] = -0x20000;
    ent->unkC[1] = 0xBE000;
    ent->unk14[0] = 0;
    ent->unk14[1] = 0;
    ent++;
    for (i = 1; i < 3; i++, ent++) {
        ent->unk0 =
            RngRange(D_8007D248[0].unk0 >> 1,
                     (D_8007D248[0].unk0 >> 1) + (D_8007D248[0].unk0 >> 2));
        ent->unk2 = 5;
        ent->unk4[0] = RngRange(200, 0x800);
        ent->unk4[1] = RngRange(200, 0x800);
        ent->unkC[0] = ((i & 1) * (D_80081258.unk0 - (ent->unk0 << 4) + 32) +
                        ((i - 1) & 1) * -32)
                       << 12;
        ent->unkC[1] = ((RngNext() & 0xF) + 0xBE) << 12;
        ent->unk14[0] = 0;
        ent->unk14[1] = 0;
    }
}
