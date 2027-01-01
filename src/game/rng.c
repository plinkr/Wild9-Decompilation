// SPDX-License-Identifier: AGPL-3.0-or-later
// The rng module (PauseCodesReset to RngRange): the pause codes, eight button
// sequences matched against pad 0 every frame, and the pseudo-random
// generator, seeded before each level.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "sound.h"

// The starting multiplier and state of the generator: the initial values and
// what RngSeed stores again.
#define RNG_SEED_MUL 0x22AC8EE1
#define RNG_SEED_STATE 0x047AE927
#define RNG_SEED_ACC 13

u32 g_PauseCodeDebugFly[] = {
    0,
    PRESSED_LEFT,
    PRESSED_UP,
    PRESSED_LEFT,
    PRESSED_TRIANGLE,
    PRESSED_DOWN,
    PRESSED_TRIANGLE,
    PRESSED_CIRCLE,
    0,
};
u32 g_PauseCodeMissiles[] = {
    0,
    PRESSED_CROSS,
    PRESSED_CIRCLE,
    PRESSED_R1,
    PRESSED_RIGHT,
    PRESSED_TRIANGLE,
    PRESSED_CROSS,
    PRESSED_TRIANGLE,
    0,
};
u32 g_PauseCodeGrenades[] = {
    0,
    PRESSED_R1,
    PRESSED_CROSS,
    PRESSED_R1,
    PRESSED_RIGHT,
    PRESSED_SQUARE,
    PRESSED_RIGHT,
    PRESSED_SQUARE,
    0,
};
u32 g_PauseCodeHealth[] = {
    0,
    PRESSED_R1,
    PRESSED_TRIANGLE,
    PRESSED_L1,
    PRESSED_LEFT,
    PRESSED_TRIANGLE,
    PRESSED_CIRCLE,
    PRESSED_CROSS,
    0,
};
u32 g_PauseCodeRedBeam[] = {
    0,
    PRESSED_RIGHT,
    PRESSED_UP,
    PRESSED_LEFT,
    PRESSED_CIRCLE,
    PRESSED_UP,
    PRESSED_CIRCLE,
    PRESSED_CIRCLE,
    0,
};
u32 g_PauseCodeSpawnRescue[] = {
    0,
    PRESSED_CROSS,
    PRESSED_RIGHT,
    PRESSED_DOWN,
    PRESSED_TRIANGLE,
    PRESSED_UP,
    PRESSED_CROSS,
    PRESSED_TRIANGLE,
    0,
};
u32 g_PauseCodeUnlockLevels[] = {
    0,          PRESSED_UP,    PRESSED_LEFT,   PRESSED_DOWN,
    PRESSED_R2, PRESSED_RIGHT, PRESSED_SQUARE, PRESSED_CROSS,
    0,
};
// LevelLogicFrame never checks it.
static u32 s_PauseCodeUnused[] = {
    0,
    PRESSED_CIRCLE,
    PRESSED_DOWN,
    PRESSED_DOWN,
    PRESSED_CIRCLE,
    PRESSED_UP,
    PRESSED_R2,
    PRESSED_TRIANGLE,
    0,
};
static u32* s_PauseCodes[] = {
    g_PauseCodeDebugFly,     g_PauseCodeMissiles, g_PauseCodeGrenades,
    g_PauseCodeHealth,       g_PauseCodeRedBeam,  g_PauseCodeSpawnRescue,
    g_PauseCodeUnlockLevels, s_PauseCodeUnused,   NULL,
};

static s32 s_RngMul = RNG_SEED_MUL;
static s32 s_RngState = RNG_SEED_STATE;
static s32 s_RngAcc = RNG_SEED_ACC;

void PauseCodesReset(void) {
    u32** code = s_PauseCodes;

    while (*code != NULL) {
        **code++ = 1;
    }
}

// Advances each armed code whose next button is the one pressed this frame
// and the only one held, through the default button map (pad 0's
// `defaultButtons`), and rearms it on any other press, through the player's map
// (`buttons`). A completed code plays a sound and waits at index 0 for
// LevelLogicFrame.
void PauseCodesMatch(void) {
    u32** code;
    u32* seq;
    u32 want;

    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_NO_PAUSE_CODES) {
        return;
    }
    for (code = s_PauseCodes; *code != NULL; code++) {
        seq = *code;
        if (seq[0] != 0) {
            want = seq[seq[0]];
            want |= want >> 16;
            if (g_Pads[0].defaultButtons == want) {
                seq[0]++;
                if (seq[seq[0]] == 0) {
                    SfxPlayVoice(SOUND_PAUSE_CODE, SFX_VOLUME_FULL,
                                 SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                    seq[0] = 0;
                }
            } else if (g_Pads[0].buttons & PRESSED_ANY) {
                seq[0] = 1;
            }
        }
    }
}

// main calls it before each level load, so a level replays the same values
// for the same calls.
void RngSeed(void) {
    s_RngMul = RNG_SEED_MUL;
    s_RngState = RNG_SEED_STATE;
    s_RngAcc = RNG_SEED_ACC;
}

s32 RngNext(void) {
    s32 state = s_RngState;
    s32 acc = s_RngAcc;
    s32 next;

    //! @bug Meant as a rotate right by one, but `state` is signed: the shift
    //! copies the sign, so before the xor bit 31 is set whenever bit 31 or
    //! bit 0 was.
    next = ((state >> 1) | (state << 31)) ^ acc;
    s_RngState = next;
    s_RngAcc = (acc | next) * s_RngMul;
    return next;
}

// Returns 0 to limit - 1: the low half of RngNext scaled to limit.
s32 RngBelow(s32 limit) { return FixedMulShift(RngNext() & 0xFFFF, limit, 16); }

// Returns a value from the lower of a and b up to, not including, the higher.
s32 RngRange(s32 a, s32 b) {
    s32 base = a;
    s32 range;

    if (b >= a) {
        range = b - a;
    } else {
        range = a - b;
        base = b;
    }

    // Never negative by now, but the ROM has the test.
    if (range < 0) {
        range = -range;
    }

    return FixedMulShift(RngNext() & 0xFFFF, range, 16) + base;
}
