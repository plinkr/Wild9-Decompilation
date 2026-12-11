// SPDX-License-Identifier: AGPL-3.0-or-later

// The rng module (src/game/rng.c): the pause codes, button sequences matched
// against pad 0 every frame, and the pseudo-random generator.

#ifndef WILD9_RNG_H
#define WILD9_RNG_H

#include "types.h"

// A pause code: the index of the next button to press (0 once completed),
// the buttons as pad words, and a zero. LevelLogicFrame applies a completed
// code and sets its index back to 1.
extern u32 g_PauseCodeDebugFly[];
extern u32 g_PauseCodeMissiles[];
extern u32 g_PauseCodeGrenades[];
extern u32 g_PauseCodeHealth[];
extern u32 g_PauseCodeRedBeam[];
extern u32 g_PauseCodeSpawnRescue[];
extern u32 g_PauseCodeUnlockLevels[];

void PauseCodesReset(void);
void PauseCodesMatch(void);
void RngSeed(void);
s32 RngNext(void);
s32 RngBelow(s32 limit);
s32 RngRange(s32 a, s32 b);

#endif
