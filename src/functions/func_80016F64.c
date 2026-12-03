// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80016F64(Entity* ent) {
    EntityData* data = ent->data;
    s32 i;

    data->unk2CC.unk8.half[1] = data->unk2CC.unk8.half[0];
    data->unk2CC.unk8.half[0] &= ~3;
    data->unk190.unk4 = data->unk190.unk0;
    data->unk190.unk11C &= ~0xF2;
    for (i = 0; i < 3; i++) {
        if (data->unk190.unkFC[i] != 0) {
            data->unk190.unk4C[i].unk18 =
                (s16)(D_8006FE08[data->unk190.unk108[i] & 0xFFF] >> 16) *
                data->unk190.unkFC[i];
            data->unk190.unk108[i] =
                (data->unk190.unk108[i] + data->unk190.unk102[i]) & 0xFFF;
        }
    }
    if (data->unk190.unk42 > 0) {
        data->unk190.unk42--;
    }
    func_80016D84(&data->unk190.unkBE[0]);
    func_80016D84(&data->unk190.unkBE[1]);
    func_80016D84(&data->unk190.unkBE[2]);
    for (i = 0; i < 3; i++) {
        if (data->unk190.unkEA[i] < data->unk190.unkF0[i]) {
            data->unk190.unkEA[i] += data->unk190.unkF6[i];
            if (data->unk190.unkF0[i] < data->unk190.unkEA[i]) {
                data->unk190.unkEA[i] = data->unk190.unkF0[i];
            }
        } else if (data->unk190.unkF0[i] < data->unk190.unkEA[i]) {
            data->unk190.unkEA[i] -= data->unk190.unkF6[i];
            if (data->unk190.unkEA[i] < data->unk190.unkF0[i]) {
                data->unk190.unkEA[i] = data->unk190.unkF0[i];
            }
        }
    }
    data->unk190.unk12C = ent->unk18.t[0];
    data->unk190.unk130 = ent->unk18.t[1] - (data->unk190.unk36 << 10) -
                          (data->unk190.unk36 << 11);
    data->unk190.unk134 = ent->unk18.t[2];
}
