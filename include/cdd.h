// SPDX-License-Identifier: AGPL-3.0-or-later

// The cdd module (src/game/cdd.c): loading a block of W9.CDD and handing
// each of its chunks to its handler, the mesh list, the actor class names and
// the animated textures (ATX2).

#ifndef WILD9_CDD_H
#define WILD9_CDD_H

#include "types.h"
#include "decomp.h"

// A chunk tag: four characters, the first in the high byte (the file holds
// "TADV" for VDAT).
#define CDD_TAG(a, b, c, d) ((a) << 24 | (b) << 16 | (c) << 8 | (d))

// Actor class ids (ENT2) run below this.
#define ACTOR_CLASS_COUNT 240

// Header of a level chunk (CddChunkHandle): the tag is four ASCII characters
// ("MES2", "FAC2", ...) and `count` the number of records that follow.
typedef struct {
    u32 tag;      /* 0x00 */
    u16 count;    /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
    s32 size;     /* 0x08 */
} CddChunk;

// VDAT chunk: an image CddChunkHandle loads into VRAM with LoadImage.
typedef struct {
    u16 w;         /* 0x00 */
    u8 pad2[0x2];  /* 0x02 */
    u16 h;         /* 0x04 */
    u8 pad6[0x2];  /* 0x06 */
    u32 pixels[1]; /* 0x08 */
} VdatImage;

// The world's polygons, counted by the INST chunk for the debug overlay.
extern u16 g_WorldQuadCount;
extern u16 g_WorldPolyCount;
extern u16 g_WorldTriCount;

// TOTAL PATH POINTS of the debug overlay: the CPNT chunk's count.
extern s32 g_PathPointCount;

// The level's animated textures: the first ATX2 chunk loaded with no actor
// class, and how many.
extern s32 g_LevelTexAnimCount;
extern TexAnim* g_LevelTexAnims;

void VerticesBoundingBox(SVECTOR* v, s32 count, SVECTOR* out);
void MeshListAppend(MeshNode* node);
MeshNode* MeshListAt(s32 index);
void MemMove(void* dst, void* src, s32 size);
void CddLoadReset(void);
s32 CddBlockLoad(u8* name, s32* offsets, s32 index);
void CddChunkHandle(CddChunk* chunk, void* data);
void IrgbMeshConvert(MeshNode* mesh, u16* colors);
void IrgbConvert(void);
char* ActorClassName(u32 index);
void TexAnimsReset(void);
void TexAnimLevelAdd(TexAnim* anim);
void TexAnimClassAdd(TexAnim* anim, ActorClass* actorClass);
void TexAnimInit(TexAnim* anim, RECT* vdat);
void TexAnimsTick(void);

#endif
