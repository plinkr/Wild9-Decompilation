// SPDX-License-Identifier: AGPL-3.0-or-later

// The sound module (src/game/sound.c): the sound banks of W9.CDD and the 24 SPU
// voices. A level loads bank 0, and the title screen bank 1 too; the chunk SNBH
// is a SoundBank and SNBD its samples.

#ifndef WILD9_SOUND_H
#define WILD9_SOUND_H

#include "types.h"

#define SFX_VOICE_COUNT 24

// The ids of bank 1 have this bit; it also selects the bank by itself.
#define SOUND_BANK1 0x8000
#define SOUND_INDEX_MASK 0xFFF

// Arguments of SfxPlayVoice and SfxVoiceUpdate. The pan goes from 0 to 0x7F.
#define SFX_VOLUME_FULL 0x3FFF
#define SFX_PAN_CENTER 0x40
#define SFX_PITCH_NORMAL 0x7F

// Sounds that every bank 0 has, but the title screen's.
enum {
    SOUND_PAUSE_CODE = 0x2C,
    SOUND_MENU_MOVE = 0x2D,
    SOUND_MENU_SELECT = 0x2E
};

// Flags of SfxPlayVoice.
#define SFX_NOT_POSITIONAL 0x1
#define SFX_NO_PITCH_JITTER 0x2
#define SFX_NO_VOLUME_JITTER 0x4

// SfxVoice.state. A held sound loops: SfxVoicesTick stops it unless
// SfxVoiceUpdate was called for it since the last tick. A starting voice waits
// for its envelope to leave 0, and is keyed on again every 11 ticks until then.
// A paused voice is only muted: its sample plays on.
enum {
    SFX_VOICE_FREE = 0,
    SFX_VOICE_PLAYING = 1,
    SFX_VOICE_HELD_EXPIRING = 2,
    SFX_VOICE_HELD = 3,
    SFX_VOICE_STARTING = 4,
    SFX_VOICE_HELD_STARTING = 5,
    SFX_VOICE_PAUSED = 6,
    SFX_VOICE_HELD_PAUSED = 7,
    SFX_VOICE_STARTING_PAUSED = 8,
    SFX_VOICE_HELD_STARTING_PAUSED = 9,
};

// `addr` is the offset in the samples until SoundBankDataUpload adds the bank's
// place in SPU RAM, and `pitch` 0x1000 is 44100 Hz. A sound with a `group`
// takes the voice of another of the group, one with `exclusive` is refused
// while a voice with the same value plays. The jitters are out of 0x80: of 1/8
// of the pitch, up or down, and of 1/4 of the volume asked for, down only.
typedef struct {
    u16 id;          /* 0x00 */
    u16 held;        /* 0x02 */
    u32 addr;        /* 0x04 */
    u16 maxVoices;   /* 0x08 */
    u16 unkA;        /* 0x0A */
    u16 pitch;       /* 0x0C */
    u16 volumeL;     /* 0x0E */
    u16 volumeR;     /* 0x10 */
    u16 adsr1;       /* 0x12 */
    u16 adsr2;       /* 0x14 */
    u8 pitchJitter;  /* 0x16 */
    u8 volumeJitter; /* 0x17 */
    u16 group;       /* 0x18 */
    u16 exclusive;   /* 0x1A */
    char name[20];   /* 0x1C */
} Sound;

// `idCount` is one more than the highest id of the `soundCount` sounds.
typedef struct {
    s32 idCount;     /* 0x00 */
    s32 soundCount;  /* 0x04 */
    u32 dataSize;    /* 0x08 */
    Sound sounds[1]; /* 0x0C */
} SoundBank;

// `soundId` is -1 for none. `volumeCut` and `pitchOffset` are the random part
// of the sound. Outside its group, a new sound only takes a voice whose `unk10`
// is not above the new volume, but nothing sets it other than to 0.
typedef struct {
    s32 soundId;     /* 0x00 */
    s32 state;       /* 0x04 */
    s32 group;       /* 0x08 */
    s32 exclusive;   /* 0x0C */
    s32 unk10;       /* 0x10 */
    s32 volL;        /* 0x14 */
    s32 volR;        /* 0x18 */
    s32 volumeCut;   /* 0x1C */
    s32 pitchOffset; /* 0x20 */
    s32 flags;       /* 0x24 */
    s32 keyOnFrames; /* 0x28 */
} SfxVoice;

void SoundSetCdVolume(s16 left, s16 right);
void SoundGetCdVolume(s16* left, s16* right);
void func_8004EB10(void);
s32 func_8004EB20(void);
void func_8004EB2C(void);
void SoundInit(void);
void SfxVoicesStop(void);
void SoundUnload(void);
void SfxVoicesPause(void);
void SfxVoicesResume(void);
void SoundSetMasterVolume(s16 left, s16 right);
void SoundGetMasterVolume(s16* left, s16* right);
void SoundBankHeaderLoad(s32 bank, SoundBank* header);
void SoundBankDataUpload(s32 bank, u8* data);
void SoundBankFree(s32 bank);
Sound* SoundFind(s32 id);
s32 SoundBankFirstId(s32 bank);
s32 SoundBankIdCount(s32 bank);
s32 SfxPlayVoice(s32 id, s32 volume, s32 pan, s32 flags);
void SfxVoiceUpdate(s32 voice, s32 id, s32 volume, s32 pan, s32 pitch);
void SfxVoicesTick(void);
void SfxSetSourcePosition(s32 voice, s32 x, s32 y, s32 z);
void SfxSetListenerPosition(s32 x, s32 y, s32 z);
void SfxSetDopplerDivisor(s32 divisor);
s32 SfxGetDopplerDivisor(void);
void SfxSetDopplerRange(s32 range);
s32 SfxGetDopplerRange(void);
void SfxSetFalloffDistance(s32 distance);
s32 SfxGetFalloffDistance(void);

#endif
