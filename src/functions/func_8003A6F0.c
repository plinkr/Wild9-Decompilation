// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8003A6F0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Entity* other = data->unk3D8;
    EntityData* otherData;
    VECTOR v;
    s32 n;

    if (other == NULL) {
        return 1;
    }
    otherData = other->data;
    if (otherData->unk2CC.unk8.half[0] & 0x200) {
        return 1;
    }
    if (ent != D_80077864) {
        return 1;
    }
    if (other == D_80077938) {
        return 1;
    }
    if (!(otherData->unk190.unk0 & 0x40000000) &&
        !(otherData->unk190.unk4 & 0x40000000)) {
        if (!(otherData->unk190.unk0 & 0x1000)) {
            otherData->unk190.unk4C[0].unk10 +=
                data->unk190.unk4C[0].unk14 >> 1;
            otherData->unk190.unk4C[1].unk10 +=
                data->unk190.unk4C[1].unk14 >> 1;
            otherData->unk190.unk4C[2].unk10 +=
                data->unk190.unk4C[2].unk14 >> 1;
            otherData->unk190.unk4C[0].unkC += data->unk190.unk4C[0].unk14 >> 2;
            otherData->unk190.unk4C[1].unkC += data->unk190.unk4C[1].unk14 >> 2;
            otherData->unk190.unk4C[2].unkC += data->unk190.unk4C[2].unk14 >> 2;
            otherData->unk190.unk0 &= ~0x1C0000;
            otherData->unk190.unk4 &= ~0x1C0000;
        }
        v.vx = data->unk190.unk4C[0].unk14;
        v.vy = data->unk190.unk4C[1].unk14;
        v.vz = data->unk190.unk4C[2].unk14;
        if (func_80027CA8(&v) > 0x190000) {
            otherData->unk190.unk0 |= 0x10;
            if (func_8002A0A8(otherData, -0x14D - data->unk190.unk3C) == 0) {
                for (n = otherData->unkC; n != 0; n--) {
                    func_80028F50(other, 0x25, 7);
                }
            }
        }
    }
    data->unk190.unk0 |= 0x40000000;
    otherData->unk190.unk0 |= 0x40000000;
    return 1;
}
