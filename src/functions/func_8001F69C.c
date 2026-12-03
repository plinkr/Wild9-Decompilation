// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Advances each button sequence of D_8006A564 (index in word 0, a zero
// terminated list of pad words after it) on pad 0's input.
void func_8001F69C(void) {
    u32** p;
    u32* seq;
    u32 want;

    if (D_8007B350.vars.unkC8 & 0x80) {
        return;
    }
    for (p = D_8006A564; *p != NULL; p++) {
        seq = *p;
        if (seq[0] != 0) {
            want = seq[seq[0]];
            want |= want >> 16;
            if (D_8007C788[0].unk4 == want) {
                seq[0]++;
                if (seq[seq[0]] == 0) {
                    func_8004F5F4(0x2C, 0x3FFF, 0x40, 1);
                    seq[0] = 0;
                }
            } else if (D_8007C788[0].unk0 & 0xFFFF0000) {
                seq[0] = 1;
            }
        }
    }
}
