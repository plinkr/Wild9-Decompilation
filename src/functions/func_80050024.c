// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80050024(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80050024_Sound* snd;
    s32 hi;
    s32 key;
    s32 id;
    s16 volL;
    s16 volR;
    s32 pitch;
    s32 freq;
    s32 scale;
    s32 dist0;
    s32 dist1;
    s32 dist2;

    if (arg0 == -1) {
        return;
    }
    hi = arg0 >> 16;
    key = hi & 0xFFFF;
    arg0 &= 0xFFFF;
    if (key != arg1) {
        return;
    }
    id = D_80078090[arg0].unk0;
    if (id == -1 || id != key) {
        return;
    }
    if (hi & 0x8000) {
        snd = D_800776B8[hi & 0xFFF];
    } else {
        snd = D_800776B4[id];
    }
    volL = ((snd->unkE * arg2) >> 14) - D_80078090[arg0].unk1C;
    if (volL < 0) {
        volL = 0;
    }
    volR = ((snd->unk10 * arg2) >> 14) - D_80078090[arg0].unk1C;
    if (volR < 0) {
        volR = 0;
    }
    if (arg3 < 0x40) {
        volR = (volR * arg3) / 64;
    } else if (arg3 > 0x40) {
        volL = (volL * (0x7F - arg3)) / 64;
    }
    if (D_8007B350.vars.unk10 != 0x100) {
        volL = (volL * D_8007B350.vars.unk10) >> 8;
        volR = (volR * D_8007B350.vars.unk10) >> 8;
    }
    pitch = 0;
    if (!(D_80078090[arg0].unk24 & 1)) {
        if (D_80077730[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077730[0] < D_800776A0) {
                scale = (scale * D_80077730[0]) / D_800776A0;
            }
            if (D_80077F10[arg0][0] < D_80077730[0]) {
                scale = -scale;
            }
            dist0 = D_80077738[0] - D_80077FD0[arg0][0];
            dist0 = dist0 >= 0 ? dist0 : -dist0;
            pitch = (scale * dist0) / D_800776A8;
        }
        if (D_80077732[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077732[0] < D_800776A0) {
                scale = (scale * D_80077732[0]) / D_800776A0;
            }
            if (D_80077F10[arg0][1] < D_80077732[0]) {
                scale = -scale;
            }
            dist1 = D_8007773A[0] - D_80077FD0[arg0][1];
            dist1 = dist1 >= 0 ? dist1 : -dist1;
            pitch += (scale * dist1) / D_800776A8;
        }
        if (D_80077734[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077734[0] < D_800776A0) {
                scale = (scale * D_80077734[0]) / D_800776A0;
            }
            if (D_80077F10[arg0][2] < D_80077734[0]) {
                scale = -scale;
            }
            dist2 = D_8007773C[0] - D_80077FD0[arg0][2];
            dist2 = dist2 >= 0 ? dist2 : -dist2;
            pitch += (scale * dist2) / D_800776A8;
        }
        if (D_80077740 < D_800776A4) {
            volL = (volL * (D_800776A4 - D_80077740)) / D_800776A4;
            volR = (volR * (D_800776A4 - D_80077740)) / D_800776A4;
        } else {
            volL = 0;
            volR = 0;
        }
    }
    freq = snd->unkC + D_80078090[arg0].unk20 + pitch;
    if (arg4 != 0x7F) {
        freq = (freq * arg4) >> 7;
    }
    D_80078090[arg0].volL = volL;
    D_80078090[arg0].volR = volR;
    SpuSetVoicePitch(arg0, freq);
    SpuSetVoiceVolume(arg0, volL, volR);
    if (D_80078090[arg0].unk4 == 2) {
        D_80078090[arg0].unk4 = 3;
    }
}
