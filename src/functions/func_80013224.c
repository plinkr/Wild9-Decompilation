// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80013224(s32 index, D_8007B350_Slot* slot) {
    D_80069DEC_Entry* entry = &D_80069DEC[index];

    if (entry->unk0 <= 0) {
        entry->unk2 = (entry->unk2 + 1) & 1;
        if (entry->unk2) {
            entry->unk0 =
                (0x1000 - (s16)D_8006FE08[func_8001F7B4() & 0x3FF]) >> 8;
        } else {
            entry->unk0 = (D_8006FE08[func_8001F7B4() & 0x3FF] << 16) >> 21;
        }
    } else {
        entry->unk0--;
    }
    if (entry->unk2 != 0) {
        slot->unk24 = 0x80;
    } else if (slot->unk24 > 0) {
        slot->unk24 -= entry->unk3;
        if (slot->unk24 < -0x80) {
            slot->unk24 = -0x80;
        }
    }
}
