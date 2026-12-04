// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Decrements the play count of the sound the voice was playing.
#define DEC_VOICE_COUNT(voice)                                                 \
    {                                                                          \
        s32 old = D_80078090[voice].unk0;                                      \
        if (old & 0x8000) {                                                    \
            D_800776C0[old & 0xFFF]--;                                         \
        } else {                                                               \
            D_800776BC[old]--;                                                 \
        }                                                                      \
    }

s32 func_8004F5F4(s32 id, s32 volume, s32 pan, s32 flags) {
    func_80050024_Sound* snd;
    s16* counts;
    s32 idx;
    s32 voice;
    s32 free;
    s32 full;
    s32 i;
    s16 volL;
    s16 volR;
    s32 pitch;
    s32 scale;
    s32 dist0;
    s32 dist1;
    s32 dist2;
    s32 arMode;
    s32 srMode;
    s32 rrMode;

    idx = id;
    if (id & 0x8000) {
        idx = id & 0xFFF;
        if (D_800776B0 == NULL || idx >= D_800776B0->unk0) {
        fail:
            return -1;
        } else {
            snd = D_800776B8[idx];
            counts = D_800776C0;
        }
    } else {
        if (D_800776AC == NULL || id >= D_800776AC->unk0) {
            goto fail;
        }
        snd = D_800776B4[id];
        counts = D_800776BC;
    }
    if (snd == NULL) {
        goto fail;
    }
    voice = 0x63;
    free = 0x63;
    full = 0;
    if (counts[idx] >= snd->unk8) {
        full = 1;
    }
    if (snd->unk1A != 0) {
        i = 24;
        while (i != 0) {
            i--;
            if (D_80078090[i].unk4 != 0 && D_80078090[i].unkC == snd->unk1A) {
                goto fail;
            }
        }
    }
    if (snd->unk18 != 0) {
        i = 24;
        do {
            i--;
            if (D_80078090[i].unk4 != 0 && D_80078090[i].unk8 == snd->unk18) {
                voice = i;
            }
        } while (i != 0 && voice == 0x63);
    }
    if (voice == 0x63) {
        i = 24;
        do {
            i--;
            if (D_80078090[i].unk4 == 0) {
                voice = i;
            } else if (D_80078090[i].unk10 <= volume &&
                       (!full || D_80078090[i].unk0 == id)) {
                free = i;
            }
        } while (i != 0 && voice == 0x63);
    }
    if (counts[idx] >= snd->unk8) {
        if (free == 0x63) {
            goto fail;
        }
        voice = free;
        DEC_VOICE_COUNT(voice);
        // One increment per arm: jump2 merges them, but local-alloc saw the
        // store below in its own block.
        counts[idx]++;
    } else {
        if (voice == 0x63) {
            voice = free;
            DEC_VOICE_COUNT(voice);
        }
        counts[idx]++;
    }
    D_80078090[voice].unk0 = id;
    if (snd->unk2 != 0) {
        D_80078090[voice].unk4 = 5;
    } else {
        D_80078090[voice].unk4 = 4;
    }
    D_80078090[voice].unk28 = 0;
    if (flags & 4) {
        D_80078090[voice].unk1C = 0;
    } else {
        D_80078090[voice].unk1C =
            ((((func_8001F7B4() & 0x7FFF) * (volume >> 1)) >> 16) *
             snd->unk17) >>
            7;
    }
    volL = ((snd->unkE * volume) >> 14) - D_80078090[voice].unk1C;
    if (volL < 0) {
        volL = 0;
    }
    volR = ((snd->unk10 * volume) >> 14) - D_80078090[voice].unk1C;
    if (volR < 0) {
        volR = 0;
    }
    if (pan < 0x40) {
        volR = (volR * pan) >> 6;
    } else if (pan > 0x40) {
        volL = (volL * (0x7F - pan)) >> 6;
    }
    if (D_8007B350.vars.unk10 != 0x100) {
        volL = (volL * D_8007B350.vars.unk10) >> 8;
        volR = (volR * D_8007B350.vars.unk10) >> 8;
    }
    if (flags & 2) {
        D_80078090[voice].unk20 = 0;
    } else {
        D_80078090[voice].unk20 =
            ((((func_8001F7B4() & 0x7FFF) - 0x4000) * (snd->unkC >> 1)) >> 16) *
                snd->unk16 >>
            7;
    }
    pitch = 0;
    if (!(D_80078090[voice].unk24 & 1)) {
        if (D_80077730[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077730[0] < D_800776A0) {
                scale = (scale * D_80077730[0]) / D_800776A0;
            }
            if (D_80077F10[voice][0] < D_80077730[0]) {
                scale = -scale;
            }
            dist0 = D_80077738[0] - D_80077FD0[voice][0];
            dist0 = dist0 >= 0 ? dist0 : -dist0;
            pitch = (scale * dist0) / D_800776A8;
        }
        if (D_80077732[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077732[0] < D_800776A0) {
                scale = (scale * D_80077732[0]) / D_800776A0;
            }
            if (D_80077F10[voice][1] < D_80077732[0]) {
                scale = -scale;
            }
            dist1 = D_8007773A[0] - D_80077FD0[voice][1];
            dist1 = dist1 >= 0 ? dist1 : -dist1;
            pitch += (scale * dist1) / D_800776A8;
        }
        if (D_80077734[0] != 0) {
            scale = snd->unkC >> 4;
            if (D_80077734[0] < D_800776A0) {
                scale = (scale * D_80077734[0]) / D_800776A0;
            }
            if (D_80077F10[voice][2] < D_80077734[0]) {
                scale = -scale;
            }
            dist2 = D_8007773C[0] - D_80077FD0[voice][2];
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
    D_80078090[voice].volL = volL;
    D_80078090[voice].volR = volR;
    D_80078090[voice].unk24 = flags;
    D_80078090[voice].unk8 = snd->unk18;
    D_80078090[voice].unkC = snd->unk1A;
    SpuSetVoiceVolume(voice, volL, volR);
    SpuSetVoicePitch(voice, snd->unkC + D_80078090[voice].unk20 + pitch);
    SpuSetVoiceStartAddr(voice, snd->unk4);
    arMode = (snd->unk12 >> 15) == 0 ? 1 : 5;
    rrMode = ((snd->unk14 >> 5) & 1) == 0 ? 3 : 7;
    srMode =
        (snd->unk14 >> 15) == 0 ? (((snd->unk12 >> 14) & 1) == 0 ? 5 : 7) : 1;
    SpuSetVoiceADSRAttr(
        voice, (snd->unk12 >> 8) & 0x7F, (snd->unk12 >> 4) & 0xF,
        (snd->unk14 >> 6) & 0x7F, snd->unk14 & 0x1F, snd->unk12 & 0xF, arMode,
        srMode, rrMode);
    SpuSetKey(1, 1 << voice);
    return voice | (id << 16);
}
