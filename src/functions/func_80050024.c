// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 unk16;
    u8 unk17;
    u16 unk18;
    u16 unk1A;
} func_80050024_Sound;

typedef struct {
    s32 id;
    s32 state;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 volL;
    s32 volR;
    s32 unk1C;
    s32 unk20;
    s32 flags;
    s32 unk28;
} func_80050024_Voice;

#define VOICES ((func_80050024_Voice*)D_80078090)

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
    id = VOICES[arg0].id;
    if (id == -1 || id != key) {
        return;
    }
    if (hi & 0x8000) {
        snd = ((func_80050024_Sound**)D_800776B8)[hi & 0xFFF];
    } else {
        snd = ((func_80050024_Sound**)D_800776B4)[id];
    }
    volL = ((snd->unkE * arg2) >> 14) - (u16)VOICES[arg0].unk1C;
    if (volL < 0) {
        volL = 0;
    }
    volR = ((snd->unk10 * arg2) >> 14) - (u16)VOICES[arg0].unk1C;
    if (volR < 0) {
        volR = 0;
    }
    if (arg3 < 0x40) {
        volR = (volR * arg3) / 64;
    } else if (arg3 > 0x40) {
        volL = (volL * (0x7F - arg3)) / 64;
    }
    if (D_8007B360[0] != 0x100) {
        volL = (volL * D_8007B360[0]) >> 8;
        volR = (volR * D_8007B360[0]) >> 8;
    }
    pitch = 0;
    if (!(VOICES[arg0].flags & 1)) {
        if (D_80077730 != 0) {
            scale = snd->unkC >> 4;
            if (D_80077730 < D_800776A0) {
                scale = (scale * D_80077730) / D_800776A0;
            }
            if (D_80077F10[arg0][0] < D_80077730) {
                scale = -scale;
            }
            dist0 = D_80077738 - D_80077FD0[arg0][0];
            dist0 = dist0 >= 0 ? dist0 : -dist0;
            pitch = (scale * dist0) / D_800776A8;
        }
        if (D_80077732 != 0) {
            scale = snd->unkC >> 4;
            if (D_80077732 < D_800776A0) {
                scale = (scale * D_80077732) / D_800776A0;
            }
            if (D_80077F10[arg0][1] < D_80077732) {
                scale = -scale;
            }
            dist1 = D_8007773A - D_80077FD0[arg0][1];
            dist1 = dist1 >= 0 ? dist1 : -dist1;
            pitch += (scale * dist1) / D_800776A8;
        }
        if (D_80077734 != 0) {
            scale = snd->unkC >> 4;
            if (D_80077734 < D_800776A0) {
                scale = (scale * D_80077734) / D_800776A0;
            }
            if (D_80077F10[arg0][2] < D_80077734) {
                scale = -scale;
            }
            dist2 = D_8007773C - D_80077FD0[arg0][2];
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
    freq = snd->unkC + VOICES[arg0].unk20 + pitch;
    if (arg4 != 0x7F) {
        freq = (freq * arg4) >> 7;
    }
    VOICES[arg0].volL = volL;
    VOICES[arg0].volR = volR;
    SpuSetVoicePitch(arg0, freq);
    SpuSetVoiceVolume(arg0, volL, volR);
    if (VOICES[arg0].state == 2) {
        VOICES[arg0].state = 3;
    }
}
