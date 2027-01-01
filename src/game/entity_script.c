// SPDX-License-Identifier: AGPL-3.0-or-later
// The entity_script module (ScriptThreadInit to EntityListsRunScriptsPaused):
// see entity_script.h.

#include "types.h"
#include "decomp.h"
#include "heap.h"
#include "actor.h"
#include "entity_event.h"
#include "script.h"
#include "entity_script.h"

// An empty thread: ScriptThreadRun runs nothing while `pc` is NULL. A
// `waitFrames` of 1 is no wait: only 2 or more skips a run.
void ScriptThreadInit(ScriptCtx* ctx) {
    ctx->pc = NULL;
    ctx->base = NULL;
    ctx->loopStart = NULL;
    ctx->returnPc = NULL;
    ctx->waitFrames = 1;
}

// Copies neither the registers (see the bug in ScriptOpStartOrEndThread) nor
// the open loop and call.
void ScriptThreadCopy(ScriptCtx* src, ScriptCtx* dst) {
    dst->entity = src->entity;
    dst->pc = src->pc;
    dst->base = src->base;
    dst->unk50 = src->unk50;
    dst->record = src->record;
}

// A new, empty thread at the head of the entity's extra ones; NULL when the
// heap is full.
ScriptCtx* EntityAddScriptThread(EntityData* data) {
    ScriptCtx* ctx = HeapAlloc(sizeof(ScriptCtx));

    if (ctx != NULL) {
        ScriptThreadInit(ctx);
        if (data->extraThreads != NULL) {
            data->extraThreads->prev = ctx;
        }
        ctx->prev = NULL;
        ctx->next = data->extraThreads;
        data->extraThreads = ctx;
    }
    return ctx;
}

// Only for a thread of `extraThreads`: the entity's own three are not heap
// blocks.
void EntityFreeScriptThread(EntityData* data, ScriptCtx* ctx) {
    if (ctx->prev != NULL) {
        ctx->prev->next = ctx->next;
    }
    if (ctx->next != NULL) {
        ctx->next->prev = ctx->prev;
    }
    if (data->extraThreads == ctx) {
        data->extraThreads = ctx->next;
    }
    HeapFree(ctx);
}

void EntityFreeScriptThreadList(EntityData* data) {
    while (data->extraThreads != NULL) {
        EntityFreeScriptThread(data, data->extraThreads);
    }
}

void EntityRunScriptThreads(EntityData* data) {
    ScriptCtx* ctx;
    ScriptCtx* next;

    ScriptThreadRun(&data->mainThread);
    ScriptThreadRun(&data->thread1);
    ScriptThreadRun(&data->thread0);
    for (ctx = data->extraThreads; ctx != NULL; ctx = next) {
        ScriptThreadRun(ctx);
        next = ctx->next;
        if (ctx->pc == NULL) {
            EntityFreeScriptThread(data, ctx);
        }
    }
}

void EntityListsRunScripts(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        //! @bug `next` is read after the scripts ran. When one moves its entity
        //! to another list (script op 0x57, ScriptOpSetList, which prepends),
        //! the walk goes on from that list's old head: the rest of this list
        //! misses the frame and the other list runs twice in it, the entity
        //! included when that list comes later.
        for (ent = g_EntityLists[i]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (data->flags.half[0] & ENTITY_DEAD) {
                EntityFireEvent(data, ENTITY_EVENT_DEATH);
            }
            if (!(data->flags.half[0] & ENTITY_REMOVE)) {
                EntityRunScriptThreads(data);
            }
            if (data->flags.half[0] & ENTITY_NEW) {
                data->flags.half[0] &= ~ENTITY_NEW;
            }
        }
    }
}

void EntityListsRunScriptsPaused(void) {
    s32 i;
    Entity* ent;
    EntityData* data;

    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = ent->next) {
            data = ent->data;
            // Two tests: joined with &&, GCC folds them into one `andi 0x8211`.
            if (!(data->flags.half[0] &
                  (ENTITY_NEW | ENTITY_REMOVE | ENTITY_DEAD))) {
                if (data->flags.half[0] & ENTITY_RUN_PAUSED) {
                    EntityRunScriptThreads(data);
                }
            }
        }
    }
}
