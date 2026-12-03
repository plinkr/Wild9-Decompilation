// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Moves the 8.8 fixed point counter digits[0] toward `target` (0..99) by
// 1 << shift and splits it into decimal digits in digits[1] and digits[2].
void func_800538C8(s32* digits, s32 target, s32 shift) {
    s32 value;
    s32 step;
    s32 frac;
    s32 i;

    if (D_8007B350.vars.unk30 != 0) {
        shift = 16;
    }
    if (shift >= 0) {
        if (target < 0) {
            target = 0;
        }
        if (target >= 100) {
            target = 99;
        }
    } else {
        shift = -shift;
    }
    target <<= 8;
    step = 1 << shift;
    value = digits[0];
    if (target < value) {
        value -= step;
        if (value < target) {
            value = target;
        }
    } else if (value < target) {
        value += step;
        if (target < value) {
            value = target;
        }
    }
    digits[0] = value;
    frac = value & 0xFF;
    value >>= 8;
    for (i = 0; i < 2; i++) {
        digits[i + 1] = ((value % 10) << 8) + frac;
        if (digits[i + 1] <= 0x900) {
            frac = 0;
        }
        value /= 10;
    }
}
