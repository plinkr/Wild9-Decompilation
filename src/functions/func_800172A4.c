// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Moves `value` toward `target` by `step` without passing it.
static inline s32 approach(s32 value, s32 target, s32 step) {
    s32 next = value;

    if (value < target) {
        next = value + step;
        if (target < next) {
            next = target;
        }
    } else if (target < value) {
        next = value - step;
        if (next < target) {
            next = target;
        }
    }
    return next;
}

// Clamps `value` to -limit..limit.
static inline s32 clampAbs(s32 value, s32 limit) {
    s32 clamped = value;

    if (limit < value) {
        clamped = limit;
    } else if (value < -limit) {
        clamped = -limit;
    }
    return clamped;
}

void func_800172A4(EntityData* data) {
    s32 step;
    s32 x;
    s32 y;
    s32 z;

    x = data->unk190.unk4C[0].unk0;
    if (data->unk190.unk0 & 0x08000000) {
        // !FAKE: `y` holds the test, which gives the ROM's $s0/$s1 for `y`
        // and `data` (as the y axis temporaries of func_80017580).
        y = data->unk190.unk4C[0].unk4 == 0;
        if (y) {
            step = data->unk190.unk14;
        } else {
            step = data->unk190.unk10;
        }
        x = approach(x, data->unk190.unk4C[0].unk4, step);
    }
    x = clampAbs(x, data->unk190.unk4C[0].unk8);
    y = data->unk190.unk4C[1].unk0;
    if (data->unk190.unk0 & 0x10000000) {
        if (data->unk190.unk4C[1].unk4 == 0) {
            step = data->unk190.unk1C;
        } else {
            step = data->unk190.unk18;
        }
        y = approach(y, data->unk190.unk4C[1].unk4, step);
    }
    if (!(data->unk190.unk0 & 0xC0000)) {
        y += func_80024300(data->unk190.unk2E, D_8007751C, 8);
    }
    y = clampAbs(y, data->unk190.unk4C[1].unk8);
    z = data->unk190.unk4C[2].unk0;
    if (data->unk190.unk0 & 0x20000000) {
        if (data->unk190.unk4C[2].unk4 == 0) {
            step = data->unk190.unk14;
        } else {
            step = data->unk190.unk10;
        }
        z = approach(z, data->unk190.unk4C[2].unk4, step);
    }
    z = clampAbs(z, data->unk190.unk4C[2].unk8);
    if (!(data->unk190.unk0 & 0x1000)) {
        x += data->unk190.unk4C[0].unkC;
        y += data->unk190.unk4C[1].unkC;
        z += data->unk190.unk4C[2].unkC;
    }
    data->unk190.unk4C[0].unk0 = x;
    data->unk190.unk4C[1].unk0 = y;
    data->unk190.unk4C[2].unk0 = z;
    x += data->unk190.unk4C[0].unk10;
    y += data->unk190.unk4C[1].unk10;
    z += data->unk190.unk4C[2].unk10;
    data->unk2CC.unk20 += x;
    data->unk2CC.unk24 += y;
    data->unk2CC.unk28 += z;
    data->unk190.unk4C[0].unk14 = x;
    data->unk190.unk4C[1].unk14 = y;
    data->unk190.unk4C[2].unk14 = z;
    data->unk190.unk4C[0].unk1C = data->unk190.unk4C[0].unk18;
    data->unk190.unk4C[1].unk1C = data->unk190.unk4C[1].unk18;
    data->unk190.unk4C[2].unk1C = data->unk190.unk4C[2].unk18;
}
