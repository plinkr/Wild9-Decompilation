// SPDX-License-Identifier: AGPL-3.0-or-later

// The actor module (src/game/actor.c): the pool of entities (Entity, each
// with its EntityData), the actor classes the level's ENT2 chunks define, the
// actors created from them and the entity lists.

#ifndef WILD9_ACTOR_H
#define WILD9_ACTOR_H

#include "types.h"
#include "decomp.h"

#define ACTOR_CLASS_COUNT 240
#define ENTITY_LIST_COUNT 15

// The actor class of Wex, the player.
#define ACTOR_CLASS_WEX 2

// ENT2 chunk record, 12 bytes (Map-Exporter).
typedef struct {
    u8 meshCount; /* 0x00 */
    u8 pad1[0x1]; /* 0x01 */
    u16 classId;  /* 0x02 */
    u8 pad4[0x8]; /* 0x04 */
} Ent2Record;

extern s32 g_EntityPoolSize;
extern Entity* g_EntityLists[ENTITY_LIST_COUNT];

void EntityPoolInit(s32 count);
ActorClass* ActorClassCreate(Ent2Record* rec);
Entity* EntityPoolAlloc(void);
void EntityPoolFree(Entity* ent);
VcibRecord* ActorClassVcibEntry(u32 classId, u32 variant);
Entity* ActorCreate(s32 classId, u32 variant);
Entity* ActorCreateAtParent(Entity* parent, s32 classId, s32 variant);
void ActorUnlinkAndFree(Entity* ent);
void EntityListPrepend(Entity* ent);
void EntityListAppend(Entity* ent);
void EntityListUnlink(Entity* ent);

#endif
