// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"

void func_80052000(void) {
    s32 pos[2];
    s32 size[2];
    D_8007D248_Entry* ent;
    s32 i;

    for (i = 0, ent = D_8007D248; i < 3; i++, ent++) {
        pos[0] = ent->unkC[0] >> 12;
        pos[1] = ent->unkC[1] >> 12;
        size[0] = ent->unk0;
        size[1] = ent->unk2;
        func_80051A28(ent->unk4, pos, size);
        ent->unkC[0] += ent->unk14[0];
        ent->unkC[1] += ent->unk14[1];
        ent->unk4[0] += 0x20;
        ent->unk4[1] += 8;
        if (ent->unkC[0] < -0xC8000) {
            ent->unkC[0] = 0x140000;
            ent->unkC[1] = ((RngNext() & 0x1F) + 0xAA) << 12;
            ent->unk14[0] = -0x400 - (RngNext() & 0x1FFF);
        }
    }
}
