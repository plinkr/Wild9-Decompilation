// SPDX-License-Identifier: AGPL-3.0-or-later

// The results module (src/game/results.c): the results screen after a level and
// the continue screen after the last life, each a level of its own whose
// STARTUP_CODE script calls a native (NativeResultsScreen,
// NativeContinueScreen) every frame with the step it is at, and goes on to the
// next when the answer is 1. HudPositionGet, in the same file, belongs to the
// HUD in play.

#ifndef WILD9_RESULTS_H
#define WILD9_RESULTS_H

#include "types.h"
#include "decomp.h"

// The elements HudPositionGet knows. The pickups' scripts (class EXTRA_LIFE)
// fly to them: the Rig's energy to ENERGY, gears to GEARS, ammo to WEAPON, a
// heal to HEALTH or, in one variant, to TOP_LEFT, lives and continues to PANEL.
enum {
    HUD_POSITION_ENERGY = 0,
    HUD_POSITION_GEARS = 1,
    HUD_POSITION_WEAPON = 2,
    HUD_POSITION_HEALTH = 3,
    HUD_POSITION_PANEL = 4,
    HUD_POSITION_TOP_LEFT = 5,
    HUD_POSITION_TOP_RIGHT = 6
};

// A position on the screen, in pixels from the top left.
typedef struct {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
} HudPosition;

// Counters of HudCounterUpdate, which HudStatsReset clears: vars.continues, and
// the result being counted.
extern s32 g_ContinuesDigits[3];
extern s32 g_ResultsDigits[3];

void HudPositionGet(s32 element, s32* outX, s32* outY);
s32 ResultsDigitsDraw(s32 x, s32 y, s32* digits, void* buf);
void ResultsDraw(Entity* ent);
void ResultsUpdate(Entity* ent, EntityData* data);
s32 ResultsCountStep(s32 step, Entity* ent, EntityData* data, s32 word);
s32 ResultsScreenStep(s32 step, Entity* ent, EntityData* data);
void* ContinueSpriteDraw(s32 x, s32 y, s32 slot, s32 frameIndex, void* buf);
void ContinueDraw(Entity* ent);
s32 ContinueScreenStep(s32 step, Entity* ent, EntityData* data);

#endif
