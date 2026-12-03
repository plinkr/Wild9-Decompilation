// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "decomp.h"

void func_800286C4(Entity* arg0, Entity* arg1) {
    EntityData* data0 = arg0->data;
    func_80027E24_Box* box = data0->unk3DC;
    EntityData* data1 = arg1->data;

    if (func_80027E24(arg0, arg1, box->unk8.min[1], box->unk8.max[1])) {
        data1->unk190.unk10E = 0;
        if ((data1->unk190.unk0 & 0x81000) == 0x80000) {
            data1->unk190.unk4C[0].unk10 += data0->unk190.unk4C[0].unk0;
            data1->unk190.unk4C[1].unk10 += data0->unk190.unk4C[1].unk0;
        }
    }
}
