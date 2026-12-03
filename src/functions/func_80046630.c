// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_80046630(D_8007C828_Type* data, s32* a, s32* b) {
    s32 clamped;
    s32 lo;
    s32 hi;
    s32 swapped;
    s32 mag;
    s32 limit;

    clamped = 0;
    if (*a > *b) {
        lo = *b;
        hi = *a;
        swapped = 0;
    } else {
        hi = *b;
        lo = *a;
        swapped = 1;
    }
    if (lo > data->unk24) {
        lo = data->unk24;
        clamped = 1;
    } else if (lo < -data->unk24) {
        lo = -data->unk24;
        clamped = 1;
    }
    mag = lo >= 0 ? lo : -lo;
    if (mag < data->unk28) {
        limit = data->unk24 - ((mag * data->unk2C) >> 12);
    } else {
        limit = data->unk28 - (((mag - data->unk28) * data->unk30) >> 12);
    }
    if (hi >= limit) {
        hi = limit;
        clamped = 1;
    } else if (hi <= -limit) {
        hi = -limit;
        clamped = 1;
    }
    if (!swapped) {
        *b = lo;
        *a = hi;
    } else {
        *b = hi;
        *a = lo;
    }
    return clamped;
}
