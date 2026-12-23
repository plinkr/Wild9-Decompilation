// SPDX-License-Identifier: AGPL-3.0-or-later
// The sound module (SoundSetCdVolume to SfxGetFalloffDistance): see sound.h.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "heap.h"
#include "main.h"
#include "rng.h"
#include "text.h"
#include "sound.h"

// Where bank 0 goes in SPU RAM, right after the block _spu_init writes at
// 0x1000.
#define SPU_SAMPLES_START 0x1010

// An array and not a literal: the ROM has it before the jump table of
// SfxVoicesPause.
static const char s_VoiceMonitorFormat[] = "V %d S %d K %d Name %s";

static s32 s_DopplerRange = 512;
static s32 s_FalloffDistance = 512;
static s32 s_DopplerDivisor = 16;
static SoundBank* s_SoundBank0Header = NULL;
static SoundBank* s_SoundBank1Header = NULL;
static Sound** s_SoundBank0ById = NULL;
static Sound** s_SoundBank1ById = NULL;
static s16* s_SoundBank0Active = NULL;
static s16* s_SoundBank1Active = NULL;

static s32 s_ListenerX;
static s32 s_ListenerY;
static s32 s_ListenerZ;
static SVECTOR s_SourceDistance;
static SVECTOR s_SourcePos;
static s32 s_SourceCoordSum;
static s32 D_80077744;

static SpuCommonAttr s_SpuCommonAttr;
static SpuVoiceAttr s_SpuVoiceAttr;
static SVECTOR s_VoicePrevDistance[SFX_VOICE_COUNT];
static SVECTOR s_VoicePrevSourcePos[SFX_VOICE_COUNT];
static SfxVoice s_SfxVoices[SFX_VOICE_COUNT];

void SoundSetCdVolume(s16 left, s16 right) {
    SpuSetCommonCDVolume(left, right);
}

void SoundGetCdVolume(s16* left, s16* right) {
    SpuGetCommonCDVolume(left, right);
}

void func_8004EB10(void) { D_80077744 = 1; }

s32 func_8004EB20(void) { return D_80077744; }

void func_8004EB2C(void) { D_80077744 = 0; }

void SoundInit(void) {
    s32 i;

    SpuInit();
    s_SpuCommonAttr.mask =
        SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_CDVOLL |
        SPU_COMMON_CDVOLR | SPU_COMMON_CDMIX;
    s_SpuCommonAttr.mvol.left = 0x3FFF;
    s_SpuCommonAttr.mvol.right = 0x3FFF;
    s_SpuCommonAttr.cd.volume.left = 0x5FFF;
    s_SpuCommonAttr.cd.volume.right = 0x5FFF;
    s_SpuCommonAttr.cd.mix = SPU_ON;
    SpuSetCommonAttr(&s_SpuCommonAttr);
    s_SpuVoiceAttr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH;
    s_SpuVoiceAttr.voice = 0xFFFFFF;
    s_SpuVoiceAttr.volume.left = 0;
    s_SpuVoiceAttr.volume.right = 0;
    s_SpuVoiceAttr.pitch = 0;
    SpuSetVoiceAttr(&s_SpuVoiceAttr);
    s_ListenerX = 0;
    s_ListenerY = 0;
    s_ListenerZ = 0;
    s_SourcePos.vx = 0;
    s_SourcePos.vy = 0;
    s_SourcePos.vz = 0;
    s_SoundBank0Header = NULL;
    s_SoundBank1Header = NULL;
    s_SoundBank0ById = NULL;
    s_SoundBank1ById = NULL;
    s_SoundBank0Active = NULL;
    s_SoundBank1Active = NULL;
    i = SFX_VOICE_COUNT;
    do {
        i--;
        s_SfxVoices[i].state = SFX_VOICE_FREE;
        s_SfxVoices[i].soundId = -1;
        s_SfxVoices[i].unk10 = 0;
        s_SfxVoices[i].volL = 0;
        s_SfxVoices[i].volR = 0;
        s_SfxVoices[i].volumeCut = 0;
        s_SfxVoices[i].pitchOffset = 0;
        s_VoicePrevDistance[i].vx = 0;
        s_VoicePrevDistance[i].vy = 0;
        s_VoicePrevDistance[i].vz = 0;
        s_VoicePrevSourcePos[i].vx = 0;
        s_VoicePrevSourcePos[i].vy = 0;
        s_VoicePrevSourcePos[i].vz = 0;
    } while (i != 0);
    s_SourceCoordSum = 0;
    s_SourceDistance.vx = 0;
    s_SourceDistance.vy = 0;
    s_SourceDistance.vz = 0;
}

// Keys off the held voices, gives the others up to 30 frames to end by
// themselves, then keys off all of them.
//! @bug The play counts (s_SoundBank0Active) of the voices are not taken back.
//! The banks stay loaded when a ride restarts, so a sound cut off there
//! maxVoices times is refused until the next level load.
void SfxVoicesStop(void) {
    SfxVoice* voice;
    char status[SFX_VOICE_COUNT];
    s32 i;
    s32 tries;
    s32 allEnded;
    s32 state;

    i = SFX_VOICE_COUNT;
    do {
        i--;
        voice = &s_SfxVoices[i];
        state = voice->state;
        if (state == SFX_VOICE_HELD_EXPIRING || state == SFX_VOICE_HELD ||
            state == SFX_VOICE_HELD_STARTING ||
            state == SFX_VOICE_HELD_PAUSED ||
            state == SFX_VOICE_HELD_STARTING_PAUSED) {
            tries = 0;
            //! @bug `||` for `&&`: the test always holds, so the key off is
            //! sent every time, 20 here and 4 below.
            while ((SpuGetKeyStatus(1 << i) != SPU_OFF ||
                    SpuGetKeyStatus(1 << i) != SPU_OFF_ENV_ON) &&
                   tries < 20) {
                SpuSetKey(SPU_OFF, 1 << i);
                tries++;
            }
        }
        voice->state = SFX_VOICE_FREE;
        voice->soundId = -1;
    } while (i != 0);
    SpuFlush(SPU_EVENT_KEY);
    tries = 0;
    do {
        VSync(0);
        SpuGetAllKeysStatus(status);
        i = SFX_VOICE_COUNT;
        allEnded = 1;
        do {
            i--;
            if (status[i] == SPU_ON) {
                allEnded = 0;
            }
        } while (i != 0);
        tries++;
    } while (!allEnded && tries < 30);
    i = SFX_VOICE_COUNT;
    do {
        i--;
        voice = &s_SfxVoices[i];
        tries = 0;
        while ((SpuGetKeyStatus(1 << i) != SPU_OFF ||
                SpuGetKeyStatus(1 << i) != SPU_OFF_ENV_ON) &&
               tries < 4) {
            SpuSetKey(SPU_OFF, 1 << i);
            tries++;
        }
        voice->state = SFX_VOICE_FREE;
        voice->soundId = -1;
    } while (i != 0);
}

void SoundUnload(void) {
    SfxVoicesStop();
    SoundBankFree(0);
    SoundBankFree(SOUND_BANK1);
    s_SoundBank0Header = NULL;
    s_SoundBank1Header = NULL;
}

void SfxVoicesPause(void) {
    s32 i = SFX_VOICE_COUNT;

    do {
        SfxVoice* voice = &s_SfxVoices[--i];

        switch (voice->state) {
        case SFX_VOICE_HELD:
        case SFX_VOICE_HELD_EXPIRING:
            voice->state = SFX_VOICE_HELD_PAUSED;
            break;
        case SFX_VOICE_HELD_STARTING:
            voice->state = SFX_VOICE_HELD_STARTING_PAUSED;
            break;
        case SFX_VOICE_PLAYING:
            voice->state = SFX_VOICE_PAUSED;
            break;
        case SFX_VOICE_STARTING:
            voice->state = SFX_VOICE_STARTING_PAUSED;
            break;
        }
        SpuSetVoiceVolume(i, 0, 0);
    } while (i != 0);
}

void SfxVoicesResume(void) {
    SfxVoice* voice;
    s32 i = SFX_VOICE_COUNT;

    do {
        i--;
        voice = &s_SfxVoices[i];
        switch (voice->state) {
        case SFX_VOICE_HELD_PAUSED:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->state = SFX_VOICE_HELD;
            break;
        case SFX_VOICE_HELD_STARTING_PAUSED:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->state = SFX_VOICE_HELD_STARTING;
            break;
        case SFX_VOICE_PAUSED:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->state = SFX_VOICE_PLAYING;
            break;
        case SFX_VOICE_STARTING_PAUSED:
            SpuSetVoiceVolume(i, voice->volL, voice->volR);
            voice->state = SFX_VOICE_STARTING;
            break;
        }
    } while (i != 0);
}

void SoundSetMasterVolume(s16 left, s16 right) {
    SpuSetCommonMasterVolume(left, right);
}

void SoundGetMasterVolume(s16* left, s16* right) {
    SpuGetCommonMasterVolume(left, right);
}

// Installs `header` as bank 0 or SOUND_BANK1 and indexes its records by id.
//! @bug Loading bank 0 also frees bank 1's tables but keeps its header, so an
//! id of bank 1 would read through a null table. SoundUnload, called before
//! each level load, hides it.
void SoundBankHeaderLoad(s32 bank, SoundBank* header) {
    Sound* snd;
    s32 i;

    if (bank == 0) {
        if (s_SoundBank0ById != NULL) {
            HeapFree(s_SoundBank0ById);
            s_SoundBank0ById = NULL;
        }
        if (s_SoundBank0Active != NULL) {
            HeapFree(s_SoundBank0Active);
            s_SoundBank0Active = NULL;
        }
        if (s_SoundBank1ById != NULL) {
            HeapFree(s_SoundBank1ById);
            s_SoundBank1ById = NULL;
        }
        if (s_SoundBank1Active != NULL) {
            HeapFree(s_SoundBank1Active);
            s_SoundBank1Active = NULL;
        }
        s_SoundBank0Header = header;
        s_SoundBank0ById = HeapAllocTop(header->idCount * sizeof(Sound*));
        if (s_SoundBank0ById == NULL) {
            exit(0);
        }
        s_SoundBank0Active = HeapAllocTop(header->idCount * sizeof(s16));
        if (s_SoundBank0Active == NULL) {
            exit(0);
        }
        i = header->idCount;
        do {
            i--;
            s_SoundBank0ById[i] = NULL;
            s_SoundBank0Active[i] = 0;
        } while (i != 0);
        snd = header->sounds;
        do {
            s_SoundBank0ById[snd->id] = snd;
            i++;
            snd++;
        } while (i != header->soundCount);
    } else {
        if (s_SoundBank1ById != NULL) {
            HeapFree(s_SoundBank1ById);
            s_SoundBank1ById = NULL;
        }
        if (s_SoundBank1Active != NULL) {
            HeapFree(s_SoundBank1Active);
            s_SoundBank1Active = NULL;
        }
        s_SoundBank1Header = header;
        s_SoundBank1ById = HeapAllocTop(header->idCount * sizeof(Sound*));
        if (s_SoundBank1ById == NULL) {
            exit(0);
        }
        s_SoundBank1Active = HeapAllocTop(header->idCount * sizeof(s16));
        if (s_SoundBank1Active == NULL) {
            exit(0);
        }
        i = header->idCount;
        do {
            i--;
            s_SoundBank1ById[i] = NULL;
            s_SoundBank1Active[i] = 0;
        } while (i != 0);
        snd = header->sounds;
        do {
            s_SoundBank1ById[snd->id] = snd;
            i++;
            snd++;
        } while (i != header->soundCount);
    }
}

// Uploads the samples of a bank to SPU RAM, bank 1 right after bank 0, with the
// library's SpuWrite: the tree names it SpuRead, whose code is the same but for
// its callee, and it calls the write one, _spu_Fw.
void SoundBankDataUpload(s32 bank, u8* data) {
    SoundBank* header;
    Sound* snd;
    u32 base;
    s32 i;

    if (bank == 0) {
        if (s_SoundBank0Header == NULL) {
            exit(0);
        }
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        SpuSetTransferStartAddr(SPU_SAMPLES_START);
        base = SPU_SAMPLES_START;
        SpuRead(data, s_SoundBank0Header->dataSize);
        SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
        header = s_SoundBank0Header;
        snd = header->sounds;
        i = 0;
        do {
            snd->addr += base;
            i++;
            snd++;
        } while (i != header->soundCount);
    } else {
        if (s_SoundBank0Header == NULL) {
            exit(0);
        }
        if (s_SoundBank1Header == NULL) {
            exit(0);
        }
        base = s_SoundBank0Header->dataSize + SPU_SAMPLES_START;
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        SpuSetTransferStartAddr(base);
        SpuRead(data, s_SoundBank1Header->dataSize);
        SpuIsTransferCompleted(SPU_TRANSFER_WAIT);
        header = s_SoundBank1Header;
        snd = header->sounds;
        i = 0;
        do {
            snd->addr += base;
            i++;
            snd++;
        } while (i != header->soundCount);
    }
}

void SoundBankFree(s32 bank) {
    if (bank == 0) {
        if (s_SoundBank0Header != NULL) {
            s_SoundBank0Header = NULL;
        }
        if (s_SoundBank0ById != NULL) {
            HeapFree(s_SoundBank0ById);
            s_SoundBank0ById = NULL;
        }
        if (s_SoundBank0Active != NULL) {
            HeapFree(s_SoundBank0Active);
            s_SoundBank0Active = NULL;
        }
    } else {
        if (s_SoundBank1Header != NULL) {
            s_SoundBank1Header = NULL;
        }
        if (s_SoundBank1ById != NULL) {
            HeapFree(s_SoundBank1ById);
            s_SoundBank1ById = NULL;
        }
        if (s_SoundBank1Active != NULL) {
            HeapFree(s_SoundBank1Active);
            s_SoundBank1Active = NULL;
        }
    }
}

//! @bug With no bank 0 loaded it reads through a null table: the test should be
//! the one of bank 1.
Sound* SoundFind(s32 id) {
    Sound* snd = NULL;

    if (id & SOUND_BANK1) {
        id &= SOUND_INDEX_MASK;
        if (s_SoundBank1Header != NULL && id < s_SoundBank1Header->idCount) {
            snd = s_SoundBank1ById[id];
        }
    } else {
        if (s_SoundBank0Header == NULL || id < s_SoundBank0Header->idCount) {
            snd = s_SoundBank0ById[id];
        }
    }
    return snd;
}

// Returns the id of the first loaded sound of a bank, or -1.
//! @bug Reads the table before it checks the index: one element too many when
//! the bank has no sound.
s32 SoundBankFirstId(s32 bank) {
    u32 i;

    if (bank & SOUND_BANK1) {
        if (s_SoundBank1Header != NULL) {
            for (i = 0;
                 s_SoundBank1ById[i] == NULL && i < s_SoundBank1Header->idCount;
                 i++) {
            }
            if (i < s_SoundBank1Header->idCount) {
                return i | SOUND_BANK1;
            }
        }
    } else {
        if (s_SoundBank0Header != NULL) {
            for (i = 0;
                 s_SoundBank0ById[i] == NULL && i < s_SoundBank0Header->idCount;
                 i++) {
            }
            if (i < s_SoundBank0Header->idCount) {
                return i;
            }
        }
    }
    return -1;
}

s32 SoundBankIdCount(s32 bank) {
    if (bank & SOUND_BANK1) {
        if (s_SoundBank1Header != NULL) {
            return s_SoundBank1Header->idCount;
        }
    } else {
        if (s_SoundBank0Header != NULL) {
            return s_SoundBank0Header->idCount;
        }
    }
    return -1;
}

#define NO_VOICE 99

//! @bug A held sound that expired has already given its count back, but its
//! voice keeps the id until the release ends: taking the voice then counts down
//! twice, and more than maxVoices voices can play the sound.
#define DEC_VOICE_COUNT(voice)                                                 \
    {                                                                          \
        s32 old = s_SfxVoices[voice].soundId;                                  \
        if (old & SOUND_BANK1) {                                               \
            s_SoundBank1Active[old & SOUND_INDEX_MASK]--;                      \
        } else {                                                               \
            s_SoundBank0Active[old]--;                                         \
        }                                                                      \
    }

// Plays sound `id` and returns the voice in the low half and the id in the high
// one, or -1. With no voice free it takes another sound's.
//! @bug At maxVoices it should take a voice of the same sound, but the search
//! goes down from voice 23 and stops at the first free one: if none of the
//! sound's voices is above that, the sound is refused.
s32 SfxPlayVoice(s32 id, s32 volume, s32 pan, s32 flags) {
    Sound* snd;
    s16* counts;
    s32 idx;
    s32 voice;
    s32 steal;
    s32 full;
    s32 i;
    s16 volL;
    s16 volR;
    s32 shift;
    s32 scale;
    s32 moveX;
    s32 moveY;
    s32 moveZ;
    s32 arMode;
    s32 srMode;
    s32 rrMode;

    idx = id;
    if (id & SOUND_BANK1) {
        idx = id & SOUND_INDEX_MASK;
        if (s_SoundBank1Header == NULL || idx >= s_SoundBank1Header->idCount) {
        // The failures share this return: one each makes the code longer.
        fail:
            return -1;
        }
        snd = s_SoundBank1ById[idx];
        counts = s_SoundBank1Active;
    } else {
        if (s_SoundBank0Header == NULL || id >= s_SoundBank0Header->idCount) {
            goto fail;
        }
        snd = s_SoundBank0ById[id];
        counts = s_SoundBank0Active;
    }
    if (snd == NULL) {
        goto fail;
    }
    voice = NO_VOICE;
    steal = NO_VOICE;
    full = 0;
    if (counts[idx] >= snd->maxVoices) {
        full = 1;
    }
    if (snd->exclusive != 0) {
        i = SFX_VOICE_COUNT;
        while (i != 0) {
            i--;
            if (s_SfxVoices[i].state != SFX_VOICE_FREE &&
                s_SfxVoices[i].exclusive == snd->exclusive) {
                goto fail;
            }
        }
    }
    //! @bug The voice taken from the group keeps its old sound's play count,
    //! so a sound cut off maxVoices times by its group, itself included, is
    //! refused until the next level load.
    if (snd->group != 0) {
        i = SFX_VOICE_COUNT;
        do {
            i--;
            if (s_SfxVoices[i].state != SFX_VOICE_FREE &&
                s_SfxVoices[i].group == snd->group) {
                voice = i;
            }
        } while (i != 0 && voice == NO_VOICE);
    }
    if (voice == NO_VOICE) {
        i = SFX_VOICE_COUNT;
        do {
            i--;
            if (s_SfxVoices[i].state == SFX_VOICE_FREE) {
                voice = i;
            } else if (s_SfxVoices[i].unk10 <= volume &&
                       (!full || s_SfxVoices[i].soundId == id)) {
                steal = i;
            }
        } while (i != 0 && voice == NO_VOICE);
    }
    if (counts[idx] >= snd->maxVoices) {
        if (steal == NO_VOICE) {
            goto fail;
        }
        voice = steal;
        DEC_VOICE_COUNT(voice);
        // One increment per arm: jump2 merges them, but local-alloc saw the
        // store below in its own block.
        counts[idx]++;
    } else {
        if (voice == NO_VOICE) {
            //! @bug With a negative volume `steal` is NO_VOICE too, and this
            //! goes past the end of s_SfxVoices.
            voice = steal;
            DEC_VOICE_COUNT(voice);
        }
        counts[idx]++;
    }
    s_SfxVoices[voice].soundId = id;
    if (snd->held != 0) {
        s_SfxVoices[voice].state = SFX_VOICE_HELD_STARTING;
    } else {
        s_SfxVoices[voice].state = SFX_VOICE_STARTING;
    }
    s_SfxVoices[voice].keyOnFrames = 0;
    if (flags & SFX_NO_VOLUME_JITTER) {
        s_SfxVoices[voice].volumeCut = 0;
    } else {
        s_SfxVoices[voice].volumeCut =
            ((((RngNext() & 0x7FFF) * (volume >> 1)) >> 16) *
             snd->volumeJitter) >>
            7;
    }
    volL = ((snd->volumeL * volume) >> 14) - s_SfxVoices[voice].volumeCut;
    if (volL < 0) {
        volL = 0;
    }
    volR = ((snd->volumeR * volume) >> 14) - s_SfxVoices[voice].volumeCut;
    if (volR < 0) {
        volR = 0;
    }
    if (pan < SFX_PAN_CENTER) {
        volR = (volR * pan) >> 6;
    } else if (pan > SFX_PAN_CENTER) {
        volL = (volL * (0x7F - pan)) >> 6;
    }
    if (D_8007B350.vars.sfxVolume != 0x100) {
        volL = (volL * D_8007B350.vars.sfxVolume) >> 8;
        volR = (volR * D_8007B350.vars.sfxVolume) >> 8;
    }
    if (flags & SFX_NO_PITCH_JITTER) {
        s_SfxVoices[voice].pitchOffset = 0;
    } else {
        s_SfxVoices[voice].pitchOffset =
            ((((RngNext() & 0x7FFF) - 0x4000) * (snd->pitch >> 1)) >> 16) *
                snd->pitchJitter >>
            7;
    }
    // The Doppler shift, one axis at a time: up when the source comes nearer.
    //! @bug The flags are the voice's previous ones, set only below.
    shift = 0;
    if (!(s_SfxVoices[voice].flags & SFX_NOT_POSITIONAL)) {
        if (s_SourceDistance.vx != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vx < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vx) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vx < s_SourceDistance.vx) {
                scale = -scale;
            }
            moveX = s_SourcePos.vx - s_VoicePrevSourcePos[voice].vx;
            moveX = ABS(moveX);
            shift = (scale * moveX) / s_DopplerDivisor;
        }
        if (s_SourceDistance.vy != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vy < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vy) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vy < s_SourceDistance.vy) {
                scale = -scale;
            }
            moveY = s_SourcePos.vy - s_VoicePrevSourcePos[voice].vy;
            moveY = ABS(moveY);
            shift += (scale * moveY) / s_DopplerDivisor;
        }
        if (s_SourceDistance.vz != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vz < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vz) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vz < s_SourceDistance.vz) {
                scale = -scale;
            }
            moveZ = s_SourcePos.vz - s_VoicePrevSourcePos[voice].vz;
            moveZ = ABS(moveZ);
            shift += (scale * moveZ) / s_DopplerDivisor;
        }
        if (s_SourceCoordSum < s_FalloffDistance) {
            volL = (volL * (s_FalloffDistance - s_SourceCoordSum)) /
                   s_FalloffDistance;
            volR = (volR * (s_FalloffDistance - s_SourceCoordSum)) /
                   s_FalloffDistance;
        } else {
            volL = 0;
            volR = 0;
        }
    }
    s_SfxVoices[voice].volL = volL;
    s_SfxVoices[voice].volR = volR;
    s_SfxVoices[voice].flags = flags;
    s_SfxVoices[voice].group = snd->group;
    s_SfxVoices[voice].exclusive = snd->exclusive;
    SpuSetVoiceVolume(voice, volL, volR);
    SpuSetVoicePitch(
        voice, snd->pitch + s_SfxVoices[voice].pitchOffset + shift);
    SpuSetVoiceStartAddr(voice, snd->addr);
    arMode = (snd->adsr1 >> 15) == 0 ? SPU_VOICE_LINEARIncN : SPU_VOICE_EXPIncN;
    rrMode =
        ((snd->adsr2 >> 5) & 1) == 0 ? SPU_VOICE_LINEARDecN : SPU_VOICE_EXPDec;
    //! @bug The direction is bit 14 of adsr2, not of adsr1, and the linear and
    //! exponential modes are swapped. Nearly every sound has sustain rate 0x7F,
    //! which does not move the level.
    srMode = (snd->adsr2 >> 15) == 0
                 ? (((snd->adsr1 >> 14) & 1) == 0 ? SPU_VOICE_EXPIncN
                                                  : SPU_VOICE_EXPDec)
                 : SPU_VOICE_LINEARIncN;
    SpuSetVoiceADSRAttr(
        voice, (snd->adsr1 >> 8) & 0x7F, (snd->adsr1 >> 4) & 0xF,
        (snd->adsr2 >> 6) & 0x7F, snd->adsr2 & 0x1F, snd->adsr1 & 0xF, arMode,
        srMode, rrMode);
    SpuSetKey(SPU_ON, 1 << voice);
    return voice | (id << 16);
}

// Sets the volume, pan and pitch (a scale out of 0x80, but SFX_PITCH_NORMAL
// leaves it as is) of `voice`, which is what SfxPlayVoice returned, if it still
// plays `id`, and keeps a held sound going.
void SfxVoiceUpdate(s32 voice, s32 id, s32 volume, s32 pan, s32 pitch) {
    Sound* snd;
    s32 handleId;
    s32 playing;
    s16 volL;
    s16 volR;
    s32 shift;
    s32 freq;
    s32 scale;
    s32 moveX;
    s32 moveY;
    s32 moveZ;

    if (voice == -1) {
        return;
    }
    handleId = (voice >> 16) & 0xFFFF;
    voice &= 0xFFFF;
    if (handleId != id) {
        return;
    }
    playing = s_SfxVoices[voice].soundId;
    if (playing == -1 || playing != handleId) {
        return;
    }
    if (handleId & SOUND_BANK1) {
        snd = s_SoundBank1ById[handleId & SOUND_INDEX_MASK];
    } else {
        snd = s_SoundBank0ById[handleId];
    }
    volL = ((snd->volumeL * volume) >> 14) - s_SfxVoices[voice].volumeCut;
    if (volL < 0) {
        volL = 0;
    }
    volR = ((snd->volumeR * volume) >> 14) - s_SfxVoices[voice].volumeCut;
    if (volR < 0) {
        volR = 0;
    }
    if (pan < SFX_PAN_CENTER) {
        volR = (volR * pan) / 64;
    } else if (pan > SFX_PAN_CENTER) {
        volL = (volL * (0x7F - pan)) / 64;
    }
    if (D_8007B350.vars.sfxVolume != 0x100) {
        volL = (volL * D_8007B350.vars.sfxVolume) >> 8;
        volR = (volR * D_8007B350.vars.sfxVolume) >> 8;
    }
    shift = 0;
    if (!(s_SfxVoices[voice].flags & SFX_NOT_POSITIONAL)) {
        if (s_SourceDistance.vx != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vx < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vx) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vx < s_SourceDistance.vx) {
                scale = -scale;
            }
            moveX = s_SourcePos.vx - s_VoicePrevSourcePos[voice].vx;
            moveX = ABS(moveX);
            shift = (scale * moveX) / s_DopplerDivisor;
        }
        if (s_SourceDistance.vy != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vy < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vy) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vy < s_SourceDistance.vy) {
                scale = -scale;
            }
            moveY = s_SourcePos.vy - s_VoicePrevSourcePos[voice].vy;
            moveY = ABS(moveY);
            shift += (scale * moveY) / s_DopplerDivisor;
        }
        if (s_SourceDistance.vz != 0) {
            scale = snd->pitch >> 4;
            if (s_SourceDistance.vz < s_DopplerRange) {
                scale = (scale * s_SourceDistance.vz) / s_DopplerRange;
            }
            if (s_VoicePrevDistance[voice].vz < s_SourceDistance.vz) {
                scale = -scale;
            }
            moveZ = s_SourcePos.vz - s_VoicePrevSourcePos[voice].vz;
            moveZ = ABS(moveZ);
            shift += (scale * moveZ) / s_DopplerDivisor;
        }
        if (s_SourceCoordSum < s_FalloffDistance) {
            volL = (volL * (s_FalloffDistance - s_SourceCoordSum)) /
                   s_FalloffDistance;
            volR = (volR * (s_FalloffDistance - s_SourceCoordSum)) /
                   s_FalloffDistance;
        } else {
            volL = 0;
            volR = 0;
        }
    }
    freq = snd->pitch + s_SfxVoices[voice].pitchOffset + shift;
    if (pitch != SFX_PITCH_NORMAL) {
        freq = (freq * pitch) >> 7;
    }
    s_SfxVoices[voice].volL = volL;
    s_SfxVoices[voice].volR = volR;
    SpuSetVoicePitch(voice, freq);
    SpuSetVoiceVolume(voice, volL, volR);
    if (s_SfxVoices[voice].state == SFX_VOICE_HELD_EXPIRING) {
        s_SfxVoices[voice].state = SFX_VOICE_HELD;
    }
}

// Moves each voice's state on, once per frame, and in mode 3 of the debug
// overlay prints them.
void SfxVoicesTick(void) {
    char status[SFX_VOICE_COUNT];
    SfxVoice* voice;
    Sound* snd;
    s16* counts;
    s32 i;
    s32 y;

    SpuFlush(SPU_EVENT_KEY);
    SpuGetAllKeysStatus(status);
    voice = s_SfxVoices;
    for (i = 0, y = 35; i != SFX_VOICE_COUNT; voice++, i++) {
        if (voice->soundId == -1) {
            continue;
        }
        if (voice->soundId & SOUND_BANK1) {
            snd = s_SoundBank1ById[voice->soundId & SOUND_INDEX_MASK];
            counts = s_SoundBank1Active;
        } else {
            snd = s_SoundBank0ById[voice->soundId];
            counts = s_SoundBank0Active;
        }
        if (D_80077474[0] == 3) {
            sprintf(D_8007C7A8, s_VoiceMonitorFormat, i, voice->state,
                    status[i], snd->name);
            TextPrint(D_8007C7A8, 10, y, 2);
            y += 10;
        }
        switch (voice->state) {
        case SFX_VOICE_PLAYING:
        case SFX_VOICE_PAUSED:
            if (status[i] == SPU_ON_ENV_OFF) {
                counts[voice->soundId & SOUND_INDEX_MASK]--;
                SpuSetKey(SPU_OFF, 1 << i);
                voice->state = SFX_VOICE_FREE;
                voice->soundId = -1;
            } else if (status[i] == SPU_OFF) {
                voice->state = SFX_VOICE_FREE;
                voice->soundId = -1;
            } else if (status[i] == SPU_OFF_ENV_ON) {
                SpuSetKey(SPU_OFF, 1 << i);
            }
            break;
        case SFX_VOICE_HELD_EXPIRING:
            counts[voice->soundId & SOUND_INDEX_MASK]--;
            SpuSetKey(SPU_OFF, 1 << i);
            voice->state = SFX_VOICE_PLAYING;
            break;
        case SFX_VOICE_HELD:
            voice->state = SFX_VOICE_HELD_EXPIRING;
            break;
        case SFX_VOICE_STARTING:
        case SFX_VOICE_STARTING_PAUSED:
            if (status[i] == SPU_ON) {
                if (voice->state == SFX_VOICE_STARTING) {
                    voice->state = SFX_VOICE_PLAYING;
                } else {
                    voice->state = SFX_VOICE_PAUSED;
                }
            } else {
                voice->keyOnFrames++;
                if (voice->keyOnFrames >= 11) {
                    SpuSetKey(SPU_ON, 1 << i);
                    voice->keyOnFrames = 0;
                }
            }
            break;
        case SFX_VOICE_HELD_STARTING:
        case SFX_VOICE_HELD_STARTING_PAUSED:
            if (status[i] == SPU_ON) {
                if (voice->state == SFX_VOICE_HELD_STARTING) {
                    voice->state = SFX_VOICE_HELD;
                } else {
                    voice->state = SFX_VOICE_HELD_PAUSED;
                }
            } else {
                voice->keyOnFrames++;
                if (voice->keyOnFrames >= 11) {
                    SpuSetKey(SPU_ON, 1 << i);
                    voice->keyOnFrames = 0;
                }
            }
            break;
        }
    }
}

// Nothing calls it, so no sound has a position.
//! @bug The fall-off takes the sum of the coordinates for the distance, and all
//! the voices share one source: the previous position kept for a voice is that
//! of the last voice set.
void SfxSetSourcePosition(s32 voice, s32 x, s32 y, s32 z) {
    voice &= 0xFFFF;
    s_VoicePrevDistance[voice].vx = s_SourceDistance.vx;
    s_VoicePrevDistance[voice].vy = s_SourceDistance.vy;
    s_VoicePrevDistance[voice].vz = s_SourceDistance.vz;
    s_VoicePrevSourcePos[voice].vx = s_SourcePos.vx;
    s_VoicePrevSourcePos[voice].vy = s_SourcePos.vy;
    s_VoicePrevSourcePos[voice].vz = s_SourcePos.vz;
    s_SourceCoordSum = x + y + z;
    s_SourcePos.vx = x;
    s_SourcePos.vy = y;
    s_SourcePos.vz = z;
    s_SourceDistance.vx = ABS(x - s_ListenerX);
    s_SourceDistance.vy = ABS(y - s_ListenerY);
    s_SourceDistance.vz = ABS(z - s_ListenerZ);
}

void SfxSetListenerPosition(s32 x, s32 y, s32 z) {
    s_ListenerX = x;
    s_ListenerY = y;
    s_ListenerZ = z;
}

void SfxSetDopplerDivisor(s32 divisor) { s_DopplerDivisor = divisor; }

s32 SfxGetDopplerDivisor(void) { return s_DopplerDivisor; }

void SfxSetDopplerRange(s32 range) { s_DopplerRange = range; }

s32 SfxGetDopplerRange(void) { return s_DopplerRange; }

void SfxSetFalloffDistance(s32 distance) { s_FalloffDistance = distance; }

s32 SfxGetFalloffDistance(void) { return s_FalloffDistance; }
