// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

// Advances the sprite's frame position `unk0` (frame in the high byte) by
// the signed step `unk2`. Returns 1 when it wraps around the sheet's `unk4`
// frames.
s32 func_80027810(D_800278E0_Sprite* sprite) {
    func_80026B20_Sheet* sheet = sprite->unk18;

    if (sheet == NULL) {
        return 0;
    }
    sprite->unkD = (u16)sprite->unk0 >> 8;
    sprite->unk0 += sprite->unk2;
    if (sprite->unk2 >= 0) {
        if (sprite->unk0 < 0) {
            sprite->unk0 = 0;
        }
        if (sprite->unk0 >> 8 >= sheet->unk4) {
            sprite->unk0 = 0;
            return 1;
        }
    } else {
        if (sprite->unk0 >> 8 > sheet->unk4) {
            sprite->unk0 = (sheet->unk4 << 8) - 1;
        }
        if (sprite->unk0 <= 0) {
            sprite->unk0 = (sheet->unk4 << 8) - 1;
            return 1;
        }
    }
    return 0;
}
