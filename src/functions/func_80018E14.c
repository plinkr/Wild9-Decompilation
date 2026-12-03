// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80018E14(EntityData* data) {
    EntityData* other;

    if (IS_BAD_PTR((u32)data)) {
        D_80077558 += 1;
        return;
    }
    if (data->unk3B4.unk0 == NULL) {
        return;
    }
    if (data->unk190.unk2A == data->unk190.unk28) {
        return;
    }
    data->unk190.unk2A = data->unk190.unk28;
    other = data->unk3B4.unk0->data;
    if (other == NULL) {
        return;
    }
    if (other->unk0 != data->unk3B4.unk8) {
        data->unk3B4.unk0 = NULL;
        return;
    }
    if (IS_BAD_PTR((u32)other)) {
        D_80077558 += 1;
        return;
    }
    func_80018B7C(&data->unk2CC, &other->unk2CC, &data->unk3B4);
}
