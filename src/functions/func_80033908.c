// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

void func_80033908(func_80033908_Obj* arg0, s32 arg1) {
    s32 value = (arg0->unk8 * arg1) >> 8;

    if ((arg0->unk0 & 0x80) && (arg0->unk45 != 1)) {
        arg0->unk4C[0].unk4 = -value;
    } else {
        arg0->unk4C[0].unk4 = value;
    }
    arg0->unk0 |= 0x08000000;
}
