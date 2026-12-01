// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/VzcuK

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80017F00(func_80019718_State* arg0, s32 arg1, s32 arg2) {
    func_80019718_State copy;
    s32 sp50;

    register s32 var_s3 asm("s3") = arg1;
    register s32 (*var_s2)(
        func_80019718_State*, func_80019718_Anim*, s32, s32*) asm("s2");
    s32 (*temp_s2)(func_80019718_State*, func_80019718_Anim*, s32, s32*);

    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    register s32 temp_v0_3 asm("v0");
    s32 temp_v0_4;
    s32 var_s0;
    s32 var_s0_2;
    s32 temp_v1;

    if (arg0 != NULL) {
        u32 addr = (u32)arg0;

        if ((addr <= 0x1F7FFFFFU) ||
            ((u32)(addr + 0xE07FFC00) <= 0x607FFBFFU) || (addr > 0x80200000U)) {
            D_80077558 += 1;
            return;
        }
        var_s0 = arg1 >> 0xC;
        if (arg0->unk4 != NULL) {
            arg1 = var_s0;
            if (arg0->unk24 == arg0->unk18) {
                temp_s2 = func_80017D50;
            } else {
                temp_s2 = func_80017EE0;
            }
            var_s2 = temp_s2;
        loop_9:
            do {
                temp_v0 = var_s2(arg0, arg0->unk4, var_s0, &sp50);
                var_s0 -= temp_v0;
                if (temp_v0 != 0) {
                    goto loop_9;
                }
            } while (sp50 != 0);
            if (arg2 != 0) {
                copy = *arg0;
                var_s0_2 = arg2 >> 1;
                if ((arg2 << 0xC) >= arg0->unk30) {
                    var_s0_2 = -var_s0_2;
                }
            loop_17:
                do {
                    temp_v0_2 = var_s2(&copy, copy.unk4, var_s0_2, &sp50);
                    var_s0_2 -= temp_v0_2;
                    if (temp_v0_2 != 0) {
                        goto loop_17;
                    }
                } while (sp50 != 0);
                temp_v1 = arg0->unk30;
                temp_v0_3 = (arg2 << 0xC) < temp_v1;
                if (temp_v0_3 == 0) {
                    var_s0_2 = -var_s0_2;
                }
                if (var_s0_2 > 0) {
                    if (arg1 < 0) {
                        arg1 = -arg1;
                    }
                    if (temp_v0_3 == 0) {
                        temp_a1 = arg1 + 0x1E;
                        if (temp_a1 < var_s0_2) {
                            var_s0_2 = temp_a1;
                        }
                    } else if ((arg1 + 0x1E) < var_s0_2) {
                        var_s0_2 = -arg1 - 0x1E;
                    } else {
                        var_s0_2 = -var_s0_2;
                    }
                    arg0->unk8.half[0] |= copy.unk8.half[0];
                loop_32:
                    do {
                        temp_v0_4 = var_s2(arg0, arg0->unk4, var_s0_2, &sp50);
                        var_s0_2 -= temp_v0_4;
                        if (temp_v0_4 != 0) {
                            goto loop_32;
                        }
                    } while (sp50 != 0);
                }
            }
            func_800185C4(arg0);
        }
    }
}
