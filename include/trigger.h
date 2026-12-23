// SPDX-License-Identifier: AGPL-3.0-or-later

// The trigger module (src/game/trigger.c): the spawn points of the level, the
// records of its TRIG chunk (SpawnPoint, in decomp.h). SpawnPointsUpdate
// creates their actors as the camera gets near and removes them as it leaves. A
// checkpoint saves the points (SpawnPointsSave) and a respawn restores them
// (SpawnPointsRestore).

#ifndef WILD9_TRIGGER_H
#define WILD9_TRIGGER_H

#include "types.h"
#include "decomp.h"

// TRIG chunk header. `points` are the `count` records after it
// (CddChunkHandle), `head` the list of those SpawnPointsInit links.
// EntityAddSpawnPoint puts more in the list and counts them in `count` too.
typedef struct {
    s32 count;          /* 0x00 */
    SpawnPoint* points; /* 0x04 */
    u8 pad8[0x8];       /* 0x08 */
    SpawnPoint* head;   /* 0x10 */
    u8 pad14[0x4];      /* 0x14 */
} SpawnPointList;

// Projection result: depth (MAC3) and screen position (SXY2). One struct, as
// the ROM keeps both in a single 8 byte stack slot.
typedef struct {
    s32 z; /* 0x00 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
} ProjectedPoint;

extern SpawnPointList* g_SpawnPoints;

void SpawnPointsClear(void);
void SpawnPointCopy(SpawnPoint* dst, SpawnPoint* src);
s32 func_8004B2A8(SpawnPoint* node);
void SpawnPointsRestore(void);
void SpawnPointsSave(void);
void SpawnPointsInit(SpawnPointList* list);
s32 EntityDistanceApprox(EntityData* data, SpawnPoint* node, EntityData* other);
void SpawnPointsUpdate(SpawnPointList* list);
void EntityAddSpawnPoint(Entity* ent);
SpawnPoint* SpawnPointFindUnspawned(s32 classId);

#endif
