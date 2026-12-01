// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/e3tzl

#include "functions.h"
#include "decomp.h"

void func_80011170(func_80019718_Key* key, func_80019718_Frame* frame) {
    if (frame->unk4 != 0) {
        do {
            if (frame[1].unkF & 1) {
                func_800110F8(key, frame);
            } else if (func_80010B00(key, frame) == 0) {
                return;
            }
            key++;
            frame++;
        } while (frame->unk4 != 0);
    }
}
