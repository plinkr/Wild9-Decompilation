// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

// Keys off every voice and waits up to 30 frames for the SPU to release them.
void func_8004EC68(void) {
    func_80050024_Voice* voice;
    char status[24];
    s32 i;
    s32 tries;
    s32 off;
    s32 state;

    i = 24;
    do {
        i--;
        voice = &D_80078090[i];
        state = voice->unk4;
        if (state == 2 || state == 3 || state == 5 || state == 7 ||
            state == 9) {
            tries = 0;
            while ((SpuGetKeyStatus(1 << i) != 0 ||
                    SpuGetKeyStatus(1 << i) != 2) &&
                   tries < 20) {
                SpuSetKey(0, 1 << i);
                tries++;
            }
        }
        voice->unk4 = 0;
        voice->unk0 = -1;
    } while (i != 0);
    SpuFlush(1);
    tries = 0;
    do {
        VSync(0);
        SpuGetAllKeysStatus(status);
        i = 24;
        off = 1;
        do {
            i--;
            if (status[i] == 1) {
                off = 0;
            }
        } while (i != 0);
        tries++;
    } while (!off && tries < 30);
    i = 24;
    do {
        i--;
        voice = &D_80078090[i];
        tries = 0;
        while ((SpuGetKeyStatus(1 << i) != 0 || SpuGetKeyStatus(1 << i) != 2) &&
               tries < 4) {
            SpuSetKey(0, 1 << i);
            tries++;
        }
        voice->unk4 = 0;
        voice->unk0 = -1;
    } while (i != 0);
}
