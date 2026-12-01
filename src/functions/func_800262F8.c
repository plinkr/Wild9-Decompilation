// SPDX-License-Identifier: AGPL-3.0-or-later

#include "globals.h"

// Registers `sheet` in the D_8007C8C0 slot given by its first word, and resets
// that slot's counter.
void func_800262F8(func_80026B20_Sheet* sheet) {
    if (sheet->unk0 < 0xA0) {
        D_8007C8C0[sheet->unk0].obj = sheet;
        D_8007C8C0[sheet->unk0].count = 0;
    }
}
