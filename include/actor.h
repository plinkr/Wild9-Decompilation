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

// The lists of g_EntityLists, after the pairs CollisionPass tests and the
// classes the VCIB records put in each. A LIST_TOUCH_* entity only waits for
// the body of what it names. 4 (doors, hazards and some enemies) and 5 (crates,
// mounts, vehicles and finish points) mix too much for a name; 12 is to 5 what
// the LIST_TOUCH_* are to theirs.
enum {
    LIST_PLAYER = 0,
    LIST_ALLY = 1, // POKKIT and Wex's grenades: tested as LIST_PLAYER is
    LIST_ENEMY = 2,
    LIST_SPAWNER = 3, // LGMGEN and LGMDRIP; other generators are in 2 and 4
    LIST_GRAPPLE = 6,
    LIST_PLAYER_ATTACK = 7, // Wex's weapons and what he throws
    LIST_ENEMY_ATTACK = 8,
    LIST_TOUCH_PLAYER = 9,
    LIST_TOUCH_ALLY = 10,  // no class of the USA W9.CDD is in it
    LIST_TOUCH_ENEMY = 11, // LIST_SPAWNER too
    LIST_TOUCH_ALL = 13,   // every list whose body is tested: not 4
    LIST_NO_COLLISION = 14
};

// Actor classes the code names, after their strings in s_ActorClassNames
// (cdd.c). ACTOR_CLASS_WEX is the player.
enum {
    ACTOR_CLASS_STARTUP_CODE = 0x01,
    ACTOR_CLASS_WEX = 0x02,
    ACTOR_CLASS_BARRIER = 0x0B,
    ACTOR_CLASS_GENX = 0x0D,
    ACTOR_CLASS_DTREE = 0x0E,
    ACTOR_CLASS_DBADDIE = 0x10,
    ACTOR_CLASS_MISSILE1 = 0x11,
    ACTOR_CLASS_WEAPON1 = 0x13,
    ACTOR_CLASS_TELEPORT = 0x19,
    ACTOR_CLASS_PLANKS = 0x22,
    ACTOR_CLASS_BOULDERA = 0x23,
    ACTOR_CLASS_ZFAN = 0x24,
    ACTOR_CLASS_EXTRA_LIFE = 0x25,
    ACTOR_CLASS_MANGLER = 0x26,
    ACTOR_CLASS_DECAP = 0x27,
    ACTOR_CLASS_PROPA = 0x28,
    ACTOR_CLASS_FGRUNT = 0x2A,
    ACTOR_CLASS_FGENX = 0x2B,
    ACTOR_CLASS_BEAMBOX = 0x2F,
    ACTOR_CLASS_MIDBOSS = 0x32,
    ACTOR_CLASS_BOAT = 0x39,
    ACTOR_CLASS_NITRO = 0x44,
    ACTOR_CLASS_TUBEA = 0x48,
    ACTOR_CLASS_PROP_PLAT = 0x4B,
    ACTOR_CLASS_PROP_FAN = 0x4C,
    ACTOR_CLASS_GRUNTA = 0x51,
    ACTOR_CLASS_GRUNTB = 0x52,
    ACTOR_CLASS_CRYSTAL = 0x63,
    ACTOR_CLASS_POKKIT = 0x64,
    ACTOR_CLASS_SKY1 = 0x65,
    ACTOR_CLASS_GRUNTH = 0x71,
    ACTOR_CLASS_GATEA = 0x72,
    ACTOR_CLASS_GRUNTF = 0x75,
    ACTOR_CLASS_GRUNTST = 0x77,
    ACTOR_CLASS_DBLOCK1 = 0x82,
    ACTOR_CLASS_LGM = 0x89,
    ACTOR_CLASS_BACKGROUND = 0x95,
    ACTOR_CLASS_GEARGUY = 0xA4,
    ACTOR_CLASS_CRATEV = 0xA5,
    ACTOR_CLASS_CRATEX = 0xA6,
    ACTOR_CLASS_FILBERT = 0xB4,
    ACTOR_CLASS_HELP = 0xB6,
    ACTOR_CLASS_BIGYELLOWGRUNT = 0xC0,
    ACTOR_CLASS_GRUNTLGM = 0xC5,
    ACTOR_CLASS_KARN = 0xE4,
    ACTOR_CLASS_BIGEGM = 0xEA
};

// The variants of EXTRA_LIFE, the class of every pickup, that the C code uses.
enum {
    EXTRA_LIFE_GEAR = 0,
    EXTRA_LIFE_MISSILES = 1,
    EXTRA_LIFE_GRENADES = 2,
    EXTRA_LIFE_ENERGY = 7,        // what the Rig's victims drop
    EXTRA_LIFE_RIDE_MISSILE = 13, // plus a RIDE_PICKUP_*
    EXTRA_LIFE_FREEFALL_HEALTH = 15
};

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
