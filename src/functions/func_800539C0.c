// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Moves the gauge toward `target` (0..999).
void func_800539C0(func_800539C0_Gauge* gauge, s32 target) {
    s32 goal;
    s32 cur;
    s32 diff;
    s32 step;
    s32 phase;

    if (target < 0) {
        target = 0;
    }
    if (target >= 1000) {
        target = 999;
    }
    step = 0x200;
    goal = target << 8;
    cur = gauge->unk4;
    diff = __builtin_abs(goal - cur) >> 8;
    gauge->unk8 = goal;
    if (diff < step) {
        step = diff;
    }
    if (cur < goal) {
        if (goal == 0) {
            gauge->unkC = 0;
            gauge->unk4 = gauge->unk8;
        } else {
            gauge->unkC += step;
            if (gauge->unkC > 0x1E00) {
                gauge->unkC = 0x1E00;
            }
        }
    } else if (goal < cur) {
        gauge->unkC -= step;
        if (gauge->unkC < -0x1E00) {
            gauge->unkC = -0x1E00;
        }
    }
    gauge->unk4 += gauge->unkC;
    gauge->unkC = gauge->unkC * 4000 >> 12;
    gauge->unk0 = gauge->unk4 >> 8;
    if (target != 0) {
        phase = (D_8007755C + gauge->unk10) & 0x1F;
        if (phase >= 16) {
            phase = 32 - phase;
        }
        phase = (phase - 15) * 4;
        gauge->unk0 += phase;
    }
    if (gauge->unk0 < 0) {
        gauge->unk0 = 0;
    }
    if (gauge->unk0 >= 1000) {
        gauge->unk0 = 999;
    }
}
