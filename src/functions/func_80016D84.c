// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80016D84(func_80016A9C_Rec* rec) {
    u16 flags = rec->unk0;
    s32 target;
    s32 speed;
    s32 value;
    s32 step;
    s32 diff;
    s32 sine;

    if (!(flags & 0x4000)) {
        return;
    }
    target = rec->unk4;
    speed = rec->unk6;
    value = rec->unk2;
    step = rec->unk8;
    if (flags & 1) {
        if (speed < target) {
            speed += step;
            if (target < speed) {
                speed = target;
            }
        } else if (target < speed) {
            speed -= step;
            if (speed < target) {
                speed = target;
            }
        }
        value += speed;
    } else {
        if (flags & 4) {
            target -= D_80077B38->unk8;
        }
        diff = ((target - value + 0x800) & 0xFFF) - 0x800;
        if ((flags & 8) && step != 0) {
            sine = D_8006FE08[diff & 0xFFF] >> 16;
            step = func_80024300(step, sine >= 0 ? sine : -sine, 12);
            if (step <= 0) {
                step = 1;
            }
        }
        if (diff < 0) {
            speed -= step;
            if (speed < -rec->unkA) {
                speed = -rec->unkA;
            }
            value += speed;
            if (rec->unkC != 0) {
                speed = func_80024300(speed, rec->unkC, 12);
            } else if (!(diff < speed) && (flags & 2)) {
                value = target;
                speed = 0;
            }
        } else if (diff > 0) {
            speed += step;
            if (rec->unkA < speed) {
                speed = rec->unkA;
            }
            value += speed;
            if (rec->unkC != 0) {
                speed = func_80024300(speed, rec->unkC, 12);
            } else if (!(speed < diff) && (flags & 2)) {
                value = target;
                speed = 0;
            }
        } else if (!(flags & 2)) {
            value += speed;
        }
    }
    rec->unk6 = speed;
    rec->unk2 = value;
}
