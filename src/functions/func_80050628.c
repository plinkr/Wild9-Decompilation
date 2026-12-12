// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "main.h"
#include "text.h"

void func_80050628(void) {
    char status[24];
    func_80050024_Voice* voice;
    func_80050024_Sound* sound;
    s16* counts;
    s32 i;
    s32 y;

    SpuFlush(1);
    SpuGetAllKeysStatus(status);
    voice = D_80078090;
    for (i = 0, y = 0x23; i != 24; voice++, i++) {
        if (voice->unk0 == -1) {
            continue;
        }
        if (voice->unk0 & 0x8000) {
            sound = D_800776B8[voice->unk0 & 0xFFF];
            counts = D_800776C0;
        } else {
            sound = D_800776B4[voice->unk0];
            counts = D_800776BC;
        }
        if (D_80077474[0] == 3) {
            sprintf(
                D_8007C7A8, D_80069028, i, voice->unk4, status[i], sound->name);
            TextPrint(D_8007C7A8, 10, y, 2);
            y += 10;
        }
        switch (voice->unk4) {
        case 1:
        case 6:
            if (status[i] == 3) {
                counts[voice->unk0 & 0xFFF]--;
                SpuSetKey(0, 1 << i);
                voice->unk4 = 0;
                voice->unk0 = -1;
            } else if (status[i] == 0) {
                voice->unk4 = 0;
                voice->unk0 = -1;
            } else if (status[i] == 2) {
                SpuSetKey(0, 1 << i);
            }
            break;
        case 2:
            counts[voice->unk0 & 0xFFF]--;
            SpuSetKey(0, 1 << i);
            voice->unk4 = 1;
            break;
        case 3:
            voice->unk4 = 2;
            break;
        case 4:
        case 8:
            if (status[i] == 1) {
                if (voice->unk4 == 4) {
                    voice->unk4 = 1;
                } else {
                    voice->unk4 = 6;
                }
            } else {
                voice->unk28++;
                if (voice->unk28 >= 11) {
                    SpuSetKey(1, 1 << i);
                    voice->unk28 = 0;
                }
            }
            break;
        case 5:
        case 9:
            if (status[i] == 1) {
                if (voice->unk4 == 5) {
                    voice->unk4 = 3;
                } else {
                    voice->unk4 = 7;
                }
            } else {
                voice->unk28++;
                if (voice->unk28 >= 11) {
                    SpuSetKey(1, 1 << i);
                    voice->unk28 = 0;
                }
            }
            break;
        }
    }
}
