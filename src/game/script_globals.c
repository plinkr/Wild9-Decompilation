// SPDX-License-Identifier: AGPL-3.0-or-later
// The script_globals module (ScriptGlobalsSave to ScriptGlobalsClearLife): see
// script_globals.h.

#include "types.h"
#include "decomp.h"
#include "globals.h"
#include "script_globals.h"

// The level's part. A tentative definition: a common in the ROM.
s32 g_SavedScriptGlobals[SCRIPT_GLOBALS_LIFE - SCRIPT_GLOBALS_LEVEL];

// Runs at the start of a level and at each checkpoint.
void ScriptGlobalsSave(void) {
    s32* src = &g_ScriptGlobals.words[SCRIPT_GLOBALS_LEVEL];
    s32* dst = g_SavedScriptGlobals;
    s32 i;

    for (i = 0; i < SCRIPT_GLOBALS_LIFE - SCRIPT_GLOBALS_LEVEL; i++) {
        *dst++ = *src++;
    }
}

// Runs at a respawn. The checkpoint's script sets `checkpointReached` only
// after the save, so the saved copy of the first checkpoint lacks it. BEAMBOX
// and NITRO actors count themselves in `unk2F8` and `unk2FC` while they are
// active; SpawnPointsRestore, called just before, frees them without counting
// them off.
void ScriptGlobalsRestore(void) {
    s32* dst = &g_ScriptGlobals.words[SCRIPT_GLOBALS_LEVEL];
    s32* src = g_SavedScriptGlobals;
    s32 checkpointReached = g_ScriptGlobals.vars.checkpointReached;
    s32 i;

    for (i = 0; i < SCRIPT_GLOBALS_LIFE - SCRIPT_GLOBALS_LEVEL; i++) {
        *dst++ = *src++;
    }
    g_ScriptGlobals.vars.checkpointReached = checkpointReached;
    g_ScriptGlobals.vars.unk2F8 = 0;
    g_ScriptGlobals.vars.unk2FC = 0;
}

void ScriptGlobalsClearGame(void) {
    s32* word = g_ScriptGlobals.words;
    s32 i;

    for (i = 0; i < SCRIPT_GLOBALS_LEVEL; i++) {
        *word++ = 0;
    }
}

void ScriptGlobalsClearLevel(void) {
    s32* word = &g_ScriptGlobals.words[SCRIPT_GLOBALS_LEVEL];
    s32* saved = g_SavedScriptGlobals;
    s32 i;

    for (i = 0; i < SCRIPT_GLOBALS_LIFE - SCRIPT_GLOBALS_LEVEL; i++) {
        *word++ = 0;
        *saved++ = 0;
    }
}

// Also script op 0x9B (ScriptOpClearLifeGlobals), which Wex's script runs
// before each respawn.
void ScriptGlobalsClearLife(void) {
    s32* word = &g_ScriptGlobals.words[SCRIPT_GLOBALS_LIFE];
    s32 i;

    for (i = 0; i < SCRIPT_GLOBALS_END - SCRIPT_GLOBALS_LIFE; i++) {
        *word++ = 0;
    }
}
