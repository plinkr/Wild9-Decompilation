// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "music.h"
#include "heap.h"
#include "sound.h"

// Plays movie `index` of D_80074078 until it ends or is skipped.
void func_8005706C(s32 index) {
    CdlATV vol;
    DISPENV* disp;
    s32 frame;

    CdControl(0xB, 0, 0);
    vol.val0 = 0xFF;
    vol.val1 = 0;
    vol.val2 = 0xFF;
    vol.val3 = 0;
    CdMix(&vol);
    SpuSetCommonCDMix(1);
    SpuSetCommonCDVolume(0x1AE1, 0x1AE1);
    SetDispMask(0);
    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    CdMusicStop();
    SoundUnload();
    HeapReset();
    VSync(0);
    func_8001DF7C(0);
    func_8001DF7C(1);
    VSync(0);
    func_8001DF7C(0);
    func_8001DF7C(1);
    VSync(0);
    frame = 0;
    if (func_80056C38(index)) {
        while ((disp = func_80056E80()) != NULL) {
            VSync(0);
            PutDispEnv(disp);
            SetDispMask(1);
            if (frame == 0) {
                CdControl(0xC, 0, 0);
            }
            func_8001DF7C(0);
            func_8001DF7C(1);
            frame++;
        }
        func_80057024();
    }
    SetDispMask(0);
}
