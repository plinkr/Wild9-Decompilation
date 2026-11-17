// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libpad_padseqd.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"

/**
 * Installs the direct ports' sequencer.
 */
void _padInitDirSeq(void) {
    D_80076444 = func_800672BC;
    D_80076448 = func_80067710;
    D_8007644C = func_800673CC;
}
