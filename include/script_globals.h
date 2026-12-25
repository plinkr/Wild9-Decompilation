// SPDX-License-Identifier: AGPL-3.0-or-later

// The script_globals module (src/game/script_globals.c): clears the words of
// g_ScriptGlobals, the scripts' globals, and saves some at a checkpoint. They
// are in three parts by how long they last: from boot on, through every game; a
// level (these a checkpoint saves and a respawn restores); and a life of Wex.

#ifndef WILD9_SCRIPT_GLOBALS_H
#define WILD9_SCRIPT_GLOBALS_H

#include "types.h"

// The first word of the level's part and of the life's, and the end.
#define SCRIPT_GLOBALS_LEVEL 50
#define SCRIPT_GLOBALS_LIFE 300
#define SCRIPT_GLOBALS_END 350

void ScriptGlobalsSave(void);
void ScriptGlobalsRestore(void);
void ScriptGlobalsClearGame(void);
void ScriptGlobalsClearLevel(void);
void ScriptGlobalsClearLife(void);

#endif
