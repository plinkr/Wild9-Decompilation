// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80028754(Entity* arg0, Entity* arg1) {
    EntityData* data0 = arg0->data;
    EntityData* data1 = arg1->data;
    s32 value = func_80018B7C(&data0->unk2CC, &data1->unk2CC, &data0->unk3B4);
    func_80027E24_Box* box = data0->unk3DC;
    s32 width = (box->unk8.max[0] - box->unk8.min[0]) >> 13;
    s32 angle = (((value >> 12) << 10) / width) & 0xFFF;

    if (func_80027E24(
            arg0, arg1,
            box->unk8.min[1] + (width << 12) - (s16)D_8006FE08[angle] * width,
            box->unk8.max[1])) {
        data1->unk190.unk10E = angle;
    }
}
