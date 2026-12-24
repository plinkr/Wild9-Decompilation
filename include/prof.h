// SPDX-License-Identifier: AGPL-3.0-or-later

// The prof module (src/game/prof.c): the timer main and level profile a frame
// with, in 1/64 of an hblank.

#ifndef WILD9_PROF_H
#define WILD9_PROF_H

#include "types.h"

s32 ProfTimerInit(void);
s32 ProfTimerStart(void);
s32 ProfTimerElapsed(s32 start);

#endif
