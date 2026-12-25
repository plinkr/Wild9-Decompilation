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

// Each button is a game pad word shifted to the high half, where pad 0's
// state keeps the buttons pressed this frame (1 Up, 2 Down, 4 Left, 8 Right,
// 0x10 Triangle, 0x20 Circle, 0x40 Cross, 0x80 Square, 0x200 R2, 0x400 L1,
// 0x800 R1).

// Left Up Left Triangle Down Triangle Circle.
u32 g_PauseCodeDebugFly[] = {
    0,          0x00040000, 0x00010000, 0x00040000, 0x00100000,
    0x00020000, 0x00100000, 0x00200000, 0,
};
// Cross Circle R1 Right Triangle Cross Triangle.
u32 g_PauseCodeMissiles[] = {
    0,          0x00400000, 0x00200000, 0x08000000, 0x00080000,
    0x00100000, 0x00400000, 0x00100000, 0,
};
// R1 Cross R1 Right Square Right Square.
u32 g_PauseCodeGrenades[] = {
    0,          0x08000000, 0x00400000, 0x08000000, 0x00080000,
    0x00800000, 0x00080000, 0x00800000, 0,
};
// R1 Triangle L1 Left Triangle Circle Cross.
u32 g_PauseCodeHealth[] = {
    0,          0x08000000, 0x00100000, 0x04000000, 0x00040000,
    0x00100000, 0x00200000, 0x00400000, 0,
};
// Right Up Left Circle Up Circle Circle.
u32 g_PauseCodeRedBeam[] = {
    0,          0x00080000, 0x00010000, 0x00040000, 0x00200000,
    0x00010000, 0x00200000, 0x00200000, 0,
};
// Cross Right Down Triangle Up Cross Triangle.
u32 g_PauseCodeSpawnRescue[] = {
    0,          0x00400000, 0x00080000, 0x00020000, 0x00100000,
    0x00010000, 0x00400000, 0x00100000, 0,
};
// Up Left Down R2 Right Square Cross.
u32 g_PauseCodeUnlockLevels[] = {
    0,          0x00010000, 0x00040000, 0x00020000, 0x02000000,
    0x00080000, 0x00800000, 0x00400000, 0,
};
// Circle Down Down Circle Up R2 Triangle: LevelLogicFrame never checks it.
static u32 s_PauseCodeUnused[] = {
    0,          0x00200000, 0x00020000, 0x00020000, 0x00200000,
    0x00010000, 0x02000000, 0x00100000, 0,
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

    // A flag the level's script sets where the codes are off.
    if (g_ScriptGlobals.vars.levelFlags & 0x80) {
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
                    SfxPlayVoice(0x2C, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                                 SFX_NOT_POSITIONAL);
                    seq[0] = 0;
                }
            } else if (g_Pads[0].buttons & 0xFFFF0000) {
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
    //! copies the sign, so bit 31 is set whenever bit 31 or bit 0 was.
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
