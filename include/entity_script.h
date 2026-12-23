// SPDX-License-Identifier: AGPL-3.0-or-later

// The entity_script module (src/game/entity_script.c): the script threads of
// the entities. An entity has three of its own in EntityData (`thread0`,
// `thread1` and `mainThread`, which script op 0x46 restarts by number) and a
// list of extra ones from the heap (`extraThreads`): script op 0x6F starts one,
// and EntityRunScriptThreads frees it once it ends (a NULL pc). ScriptThreadRun
// (script.h) runs one thread, EntityListsRunScripts those of every entity, once
// per logic frame.

#ifndef WILD9_ENTITY_SCRIPT_H
#define WILD9_ENTITY_SCRIPT_H

#include "types.h"
#include "decomp.h"

void ScriptThreadInit(ScriptCtx* ctx);
void ScriptThreadCopy(ScriptCtx* src, ScriptCtx* dst);
ScriptCtx* EntityAddScriptThread(EntityData* data);
void EntityFreeScriptThread(EntityData* data, ScriptCtx* ctx);
void EntityFreeScriptThreadList(EntityData* data);
void EntityRunScriptThreads(EntityData* data);
void EntityListsRunScripts(void);
void EntityListsRunScriptsPaused(void);

#endif
