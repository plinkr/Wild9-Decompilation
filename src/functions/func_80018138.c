// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "physics.h"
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

    dx = data->props.velocity[0].unk14;
    dy = data->props.velocity[1].unk14;
    dz = data->props.velocity[2].unk14;
    data->unk2CC.unk24 += dy;
    func_80017F00(&data->unk2CC, dx, data->props.unk48);
    data->props.velocity[2].oscOffset += dz;
    sc = D_8006FE08[(data->unk2CC.unk34 + 0x400) & 0xFFF];
    data->props.velocity[1].unk1C = data->props.velocity[1].oscOffset;
    sine = sc >> 16;
    cosine = (s16)sc;
    if (data->props.velocity[0].oscOffset != 0 ||
        data->props.velocity[2].oscOffset != 0) {
        data->props.velocity[0].unk1C =
            cosine * (data->props.velocity[0].oscOffset >> 12) +
            sine * (data->props.velocity[2].oscOffset >> 12);
        data->props.velocity[2].unk1C =
            -sine * (data->props.velocity[0].oscOffset >> 12) +
            cosine * (data->props.velocity[2].oscOffset >> 12);
    } else {
        data->props.velocity[0].unk1C = data->props.velocity[0].oscOffset;
        data->props.velocity[2].unk1C = data->props.velocity[2].oscOffset;
    }
    if (dy > 0) {
        data->props.unkAC += dy;
    } else {
        data->props.unkAC = 0;
    }
    if (data->props.flags & 0x80000) {
        data->props.unkAC = 0;
    }
    flags = data->props.flags;
    data->props.flags = flags & ~0x280000;
    diff = data->unk2CC.unk18 - data->unk2CC.unk24;
    scaled = (data->props.gravityScale * g_Gravity) >> 8;
    if (data->unk2CC.unk39 == 9) {
        if (diff > 0x100000) {
            data->props.flags &= ~0x140000;
        } else if (!(data->props.flags & 0x40000)) {
            data->props.flags |= 0x140000;
        } else {
            data->props.flags = (data->props.flags | 0x40000) & ~0x100000;
        }
    } else if (!(flags & 0x100) || diff > 0x100000) {
        data->props.flags &= ~0x140000;
    } else if (diff > 0) {
        if (data->props.flags & 0x40000) {
            data->props.flags &= ~0x100000;
            data->props.unkAC = 0;
        }
    } else {
        if (!(data->props.flags & 0x40000)) {
            data->props.flags |= 0x140000;
        } else {
            data->props.flags &= ~0x100000;
            data->props.unkAC = 0;
        }
        data->unk2CC.unk24 = data->unk2CC.unk18;
        if (dy > 0 && ent != D_80077864) {
            if ((data->props.flags & 0x100000) && data->props.unk30 != 0) {
                dy = func_80024300(dy, data->props.unk30, 8);
                if (-scaled * 2 < dy) {
                    dy = 0;
                }
                data->props.velocity[1].speed = dy;
            } else {
                data->props.velocity[1].speed = scaled;
            }
        }
    }
    if (data->unk2CC.unk8.half[0] & 3) {
        data->props.velocity[0].speed = 0;
    }
    value = data->unk2CC.unk2C + (data->props.height << 12) -
            data->props.velocity[1].unk1C;
    if (data->unk2CC.unk24 < value && !(data->unk2CC.unk8.half[0] & 0x20)) {
        data->unk2CC.unk24 = value;
        data->props.flags |= 0x200000;
        if (data->props.velocity[1].speed < 0) {
            data->props.velocity[1].speed = 0;
        }
    }
}
