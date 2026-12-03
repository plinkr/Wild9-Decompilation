// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Copies the three parameter words into +0x2BC..+0x2C4 of `data`.
void func_8004E0A4(s32 arg0, EntityData* data, s32* arg2) {
    data->unk190.unk12C = arg2[1];
    data->unk190.unk130 = arg2[2];
    data->unk190.unk134 = arg2[3];
}
