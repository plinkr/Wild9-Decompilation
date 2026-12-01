// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/xxGXE

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_800100CC(void) {
    s32 count;

    func_8001D5FC();

    if (D_800774C4 != 0) {
        count = D_800774C4 + 1;
        D_800774C4 = count;
        if (count == 0x11) {
            PutDispEnv(&D_8007D2C0[0].disp);
        } else if (count == 0x21) {
            D_800774C4 = 1;
            PutDispEnv(&D_8007D2C0[1].disp);
        }
    } else if (D_80077484 != 0) {
        if (D_80077978 != NULL) {
            PutDrawEnv(&D_80077978->draw);
            PutDispEnv(&D_80077978->disp);
        }
        if (D_800779A8 != NULL) {
            DrawOTag(D_800779A8);
        }
        D_80077488 = func_80055194();
        D_800778FC = 1;
        D_80077484 = 0;
    }
}
