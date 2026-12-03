// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80018138(Entity* ent, EntityData* data) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sc;
    s32 sine;
    s32 cosine;
    s32 flags;
    s32 scaled;
    s32 diff;
    s32 value;

    dx = data->unk190.unk4C[0].unk14;
    dy = data->unk190.unk4C[1].unk14;
    dz = data->unk190.unk4C[2].unk14;
    data->unk2CC.unk24 += dy;
    func_80017F00(&data->unk2CC, dx, data->unk190.unk48);
    data->unk190.unk4C[2].unk18 += dz;
    sc = D_8006FE08[(data->unk2CC.unk34 + 0x400) & 0xFFF];
    data->unk190.unk4C[1].unk1C = data->unk190.unk4C[1].unk18;
    sine = sc >> 16;
    cosine = (s16)sc;
    if (data->unk190.unk4C[0].unk18 != 0 || data->unk190.unk4C[2].unk18 != 0) {
        data->unk190.unk4C[0].unk1C =
            cosine * (data->unk190.unk4C[0].unk18 >> 12) +
            sine * (data->unk190.unk4C[2].unk18 >> 12);
        data->unk190.unk4C[2].unk1C =
            -sine * (data->unk190.unk4C[0].unk18 >> 12) +
            cosine * (data->unk190.unk4C[2].unk18 >> 12);
    } else {
        data->unk190.unk4C[0].unk1C = data->unk190.unk4C[0].unk18;
        data->unk190.unk4C[2].unk1C = data->unk190.unk4C[2].unk18;
    }
    if (dy > 0) {
        data->unk190.unkAC += dy;
    } else {
        data->unk190.unkAC = 0;
    }
    if (data->unk190.unk0 & 0x80000) {
        data->unk190.unkAC = 0;
    }
    flags = data->unk190.unk0;
    data->unk190.unk0 = flags & ~0x280000;
    diff = data->unk2CC.unk18 - data->unk2CC.unk24;
    scaled = (data->unk190.unk2E * D_8007751C) >> 8;
    if (data->unk2CC.unk39 == 9) {
        if (diff > 0x100000) {
            data->unk190.unk0 &= ~0x140000;
        } else if (!(data->unk190.unk0 & 0x40000)) {
            data->unk190.unk0 |= 0x140000;
        } else {
            data->unk190.unk0 = (data->unk190.unk0 | 0x40000) & ~0x100000;
        }
    } else if (!(flags & 0x100) || diff > 0x100000) {
        data->unk190.unk0 &= ~0x140000;
    } else if (diff > 0) {
        if (data->unk190.unk0 & 0x40000) {
            data->unk190.unk0 &= ~0x100000;
            data->unk190.unkAC = 0;
        }
    } else {
        if (!(data->unk190.unk0 & 0x40000)) {
            data->unk190.unk0 |= 0x140000;
        } else {
            data->unk190.unk0 &= ~0x100000;
            data->unk190.unkAC = 0;
        }
        data->unk2CC.unk24 = data->unk2CC.unk18;
        if (dy > 0 && ent != D_80077864) {
            if ((data->unk190.unk0 & 0x100000) && data->unk190.unk30 != 0) {
                dy = func_80024300(dy, data->unk190.unk30, 8);
                if (-scaled * 2 < dy) {
                    dy = 0;
                }
                data->unk190.unk4C[1].unk0 = dy;
            } else {
                data->unk190.unk4C[1].unk0 = scaled;
            }
        }
    }
    if (data->unk2CC.unk8.half[0] & 3) {
        data->unk190.unk4C[0].unk0 = 0;
    }
    value = data->unk2CC.unk2C + (data->unk190.unk36 << 12) -
            data->unk190.unk4C[1].unk1C;
    if (data->unk2CC.unk24 < value && !(data->unk2CC.unk8.half[0] & 0x20)) {
        data->unk2CC.unk24 = value;
        data->unk190.unk0 |= 0x200000;
        if (data->unk190.unk4C[1].unk0 < 0) {
            data->unk190.unk4C[1].unk0 = 0;
        }
    }
}
