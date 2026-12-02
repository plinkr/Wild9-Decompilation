// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8004EF08(void) {
    func_80050024_Voice* voice;
    s32 i = 24;

    do {
        i--;
        voice = &D_80078090[i];
        switch (voice->unk4) {
        case 7:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->unk4 = 3;
            break;
        case 9:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->unk4 = 5;
            break;
        case 6:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->unk4 = 1;
            break;
        case 8:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->unk4 = 4;
            break;
        }
    } while (i != 0);
}
