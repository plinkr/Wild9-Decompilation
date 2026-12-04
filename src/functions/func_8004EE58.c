// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004EE58(void) {
    func_80050024_Voice* voice;
    s32 i = 24;

    do {
        i--;
        voice = &D_80078090[i];
        switch (voice->unk4) {
        case 3:
        case 2:
            voice->unk4 = 7;
            break;
        case 5:
            voice->unk4 = 9;
            break;
        case 1:
            voice->unk4 = 6;
            break;
        case 4:
            voice->unk4 = 8;
            break;
        }
        SpuSetVoiceVolume(i, 0, 0);
    } while (i != 0);
}
