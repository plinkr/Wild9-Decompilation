// SPDX-License-Identifier: AGPL-3.0-or-later
// The cdd module (VerticesBoundingBox to TexAnimsTick): loading a block of
// W9.CDD and handing each of its chunks to a handler (meshes, VRAM images,
// actor classes, the world's instances, paths, triggers, sound banks), the
// mesh list, the actor class names and the animated textures (ATX2).

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "cd.h"
#include "cdd.h"
#include "frame.h"
#include "heap.h"
#include "path.h"
#include "prim.h"
#include "sprite_table.h"
#include "vram.h"
#include "actor.h"
#include "trigger.h"
#include "sound.h"

// Indexed by class id (ActorClass.id, the ENT2 chunk's class).
static char s_ActorClassNames[ACTOR_CLASS_COUNT][32] = {
    "",
    "STARTUP_CODE",
    "WEX",
    "GRUNTX_MISSILE",
    "NOZZLE",
    "ROCKFALL",
    "INSECT",
    "TANK",
    "BANGUS",
    "CHOMP",
    "GRUNT_MISSILE",
    "BARRIER",
    "BIGPIST",
    "GENX",
    "DTREE",
    "TEETER",
    "DBADDIE",
    "MISSILE1",
    "CRATE",
    "WEAPON1",
    "CRATER_A",
    "LAVAPOOL",
    "CRATER_BLOB",
    "LAMP",
    "WATER",
    "TELEPORT",
    "PROPGUYB",
    "WEAPON_GRABBER",
    "ROCKROLL",
    "BAT",
    "CONTINUE09",
    "PT_FL00",
    "PT_BNCE",
    "PT_DRIFT",
    "PLANKS",
    "BOULDERA",
    "ZFAN",
    "EXTRA_LIFE",
    "MANGLER",
    "DECAP",
    "PROPA",
    "FMANGLER",
    "FGRUNT",
    "FGENX",
    "DEBRIS",
    "GRUNT",
    "IRIS",
    "BEAMBOX",
    "SHARD",
    "GLOLITE",
    "MIDBOSS",
    "BLAST",
    "SPARKS",
    "SPLASH",
    "JET_ENEMY",
    "NITROPNT",
    "BALLOON2",
    "BOAT",
    "BOATTAIL",
    "GUNB2B",
    "MBBASE",
    "PROP",
    "TREE",
    "DTREEB",
    "EFIELD",
    "TINGLER",
    "EXPPLAT",
    "EXPDOOR",
    "NITRO",
    "PT_MOVE",
    "GRAPPLE_POINT",
    "WEXFALL",
    "TUBEA",
    "TUBEB",
    "WILD9",
    "PROP_PLAT",
    "PROP_FAN",
    "FAN_TIME",
    "FAN_KILL",
    "DTREEC",
    "PFAN_SWITCH",
    "GRUNTA",
    "GRUNTB",
    "SHIPA",
    "GRUNTC",
    "STEAM",
    "PROPGUY",
    "FLAMES",
    "SMALL_FAN",
    "BIG_FAN",
    "GENERATOR",
    "NITRO_DOOR",
    "KEY_DOOR",
    "GOOD_PELLA_SISTER",
    "BAD_PELLA_SISTER",
    "HAPPY",
    "ONLYWEX",
    "DEBRIS_FALL1",
    "KRAGG",
    "CRYSTAL",
    "POKKIT",
    "SKY1",
    "SKY2",
    "LEAVES1",
    "CRYSTAL_LIGHT1",
    "CRYSTAL_LIGHT2",
    "CRYSTAL_LIGHT3",
    "CRYSTAL_LIGHT4",
    "CRYSTAL_SWITCH1",
    "CRYSTAL_LEVER1",
    "VOLSTAG",
    "CAGE",
    "ROLLER",
    "GRUNTH",
    "GATEA",
    "PTPLAT",
    "GATEB",
    "GRUNTF",
    "GRUNTL",
    "GRUNTST",
    "SUNGOD",
    "MACSHEEN",
    "BATTERY",
    "TNT",
    "GASPOP",
    "CELLMID",
    "KEYBLUE",
    "BIGDOOR",
    "FINPT",
    "CELLX",
    "DBLOCK1",
    "BEAMDOOR",
    "TEST_1",
    "TEST_2",
    "TEST_3",
    "SPIDER",
    "HAND",
    "LGM",
    "CHANDELIER",
    "FLAME2",
    "UPSLOT",
    "DOWNSLOT",
    "ONSLOT",
    "OFFSLOT",
    "KEYHOLE",
    "HVLAUNCH",
    "MOBILGEN",
    "LGMGEN",
    "BIGLMGEN",
    "BACKGROUND",
    "HVYGRUNT",
    "WLKLMGEN",
    "LGMCRATE",
    "LGMSTOMP",
    "LGMDRIP",
    "LGMTURET",
    "LGMSPITR",
    "HENRY",
    "BUTLER",
    "TRAIN",
    "LGMGUN",
    "DRAPE",
    "WALLWALKER",
    "GEAR",
    "GEARGUY",
    "CRATEV",
    "CRATEX",
    "CRATER",
    "CRATEE",
    "KICK",
    "CRATEL",
    "LUCIE",
    "TRASHBIKE",
    "BIGCRATE",
    "SPIKEFLR",
    "MACHINE",
    "GENBIG",
    "CRUSH",
    "BLASTARM",
    "ACMACH",
    "FILBERT",
    "GASER",
    "HELP",
    "MIX",
    "TRUCK",
    "TAXI",
    "SPORTSW ",
    "HOTWIRES",
    "NEONSIGN",
    "SNIPER",
    "PYLON",
    "BEAST",
    "BIGYELLOWGRUNT",
    "NEONSIGN2",
    "2D_TRAFFIC",
    "GASPIPE",
    "GOODBIKE",
    "GRUNTLGM",
    "LASER",
    "BST_BARV",
    "BST_BARH",
    "BST_BARU",
    "BST_BARD",
    "DR_BOMB",
    "TONGUE",
    "PODMACA",
    "PODMACB",
    "PODMACC",
    "DOORDRA",
    "DOORDRB",
    "BAR_DRB",
    "PLAT_DR",
    "MB_ARM",
    "MB_BOMB",
    "PLAT_BRK",
    "CRATSNIP",
    "MB_HEAD",
    "TUBECOLL",
    "MEATHOOK",
    "RACK_BRIDGE",
    "FLYWHEEL",
    "LTTOWER",
    "CRYSGATE",
    "DIZZY",
    "SOUNDER",
    "BEAST_LEVER",
    "BST_TRAP",
    "GRUNT06W",
    "KARN",
    "SPRING",
    "CHASE",
    "KARN_DOOR",
    "EXIT",
    "COW",
    "BIGEGM",
    "BIGFOOT",
    "FLAG",
    "BGMPIPE",
    "NO_HANG",
    "FOOTSTEP",
};

static ActorClass* s_CurActorClass = NULL;
static s32 s_ActorMeshSlot = -1;
static MeshNode* s_CurMesh = NULL;
static s32 s_CddBlockIndex = 0;
static s32 s_CddUnknownChunks = 0;

s32 g_WorldMeshStart;
RECT g_VdatRect;
u16 g_WorldQuadCount;
s32 g_LevelTexAnimCount;
s32 g_PathPointCount;
u16 g_WorldPolyCount;
TexAnim* g_LevelTexAnims;
MeshNode* g_MeshListHead;
MeshNode* g_MeshListTail;
CddChunk* g_CddCurChunk;
u8* g_CddFileName;
s32 g_TexAnimCount;
CddChunk* g_CddNextChunk;
s32 g_SoundNextIsBank1;
TexAnim* g_TexAnims;
u16 g_WorldTriCount;

// Up to five VRAM moves per animated texture and tick: the CLUT run and the
// four pieces of a scrolled texel rectangle.
#define TEX_ANIM_MOVES 5

// g_VdatRect as CddChunkHandle reaches its fields: under one name GCC
// rewrites each field address from a register holding a related one (cse's
// use_related_value) where the ROM has symbolic accesses.
extern RECT DAT_80077798;

// Bounding box of count vertices: out[0] gets the minimum, out[1] the maximum.
void VerticesBoundingBox(SVECTOR* v, s32 count, SVECTOR* out) {
    VECTOR min;
    VECTOR max;

    min.vx = min.vy = min.vz = 0x7FFFFFFF;
    max.vx = max.vy = max.vz = 0x80000000;
    while (count--) {
        if (v->vx < min.vx) {
            min.vx = v->vx;
        }
        if (v->vy < min.vy) {
            min.vy = v->vy;
        }
        if (v->vz < min.vz) {
            min.vz = v->vz;
        }
        if (v->vx > max.vx) {
            max.vx = v->vx;
        }
        if (v->vy > max.vy) {
            max.vy = v->vy;
        }
        if (v->vz > max.vz) {
            max.vz = v->vz;
        }
        v++;
    }
    out[0].vx = min.vx;
    out[0].vy = min.vy;
    out[0].vz = min.vz;
    out[1].vx = max.vx;
    out[1].vy = max.vy;
    out[1].vz = max.vz;
}

// The mesh list holds every MES2 chunk in load order (INST indexes it).
void MeshListAppend(MeshNode* node) {
    if (g_MeshListHead == NULL) {
        g_MeshListHead = node;
        g_MeshListTail = node;
        node->next = NULL;
    } else {
        g_MeshListTail->next = node;
        g_MeshListTail = node;
    }
}

// Mesh `index` of the list, NULL past its end.
MeshNode* MeshListAt(s32 index) {
    MeshNode* node = g_MeshListHead;

    // The counter must be the parameter itself: a separate copy makes GCC
    // emit a guard before the loop that the ROM lacks.
    while (index-- != 0 && node != NULL) {
        node = node->next;
    }

    return node;
}

// !FAKE: hand written word copy. The ROM stores with swl and swr at the same
// offset (no compiler or assembler expansion of an unaligned store does
// that), in $v0, with nothing scheduled between the load and the stores.
#define COPY_WORD(d, s)                                                        \
    __asm__ volatile("lw $2, 0(%1)\n\tswl $2, 0(%0)\n\tswr $2, 0(%0)"          \
                     :                                                         \
                     : "r"(d), "r"(s)                                          \
                     : "$2", "memory")

// memmove: copies size bytes from src to dst, a word at a time once src is
// word aligned.
//! @bug The forward alignment loop does not subtract its bytes from size, so
//! up to 3 bytes too many are copied.
void MemMove(void* dst, void* src, s32 size) {
    u8* d = dst;
    u8* s = src;

    if (d < s) {
        if (size >= 8) {
            while ((u32)s & 3) {
                *d++ = *s++;
            }
            while (size >= 4) {
                COPY_WORD(d, s);
                s += 4;
                d += 4;
                size -= 4;
            }
        }
        while (--size != -1) {
            *d++ = *s++;
        }
    } else {
        d += size - 1;
        s += size - 1;
        if (size >= 8) {
            while ((u32)(s + 1) & 3) {
                *d-- = *s--;
                size--;
            }
            s -= 3;
            d -= 3;
            while (size >= 4) {
                COPY_WORD(d, s);
                s -= 4;
                d -= 4;
                size -= 4;
            }
            s += 3;
            d += 3;
        }
        while (--size != -1) {
            *d-- = *s--;
        }
    }
}

// The chunk handlers' state before a level's blocks: no mesh, no actor class,
// and the next sound bank is bank 0.
void CddLoadReset(void) {
    g_MeshCount = 0;
    D_80077A5C = 0;
    g_MeshListHead = NULL;
    g_MeshListTail = NULL;
    g_SoundNextIsBank1 = 0;
    s_CurActorClass = NULL;
    s_ActorMeshSlot = -1;
}

// Loads entry `index` of the level archive `name` and hands each chunk up to
// "EXIT" to CddChunkHandle. The chunks that stay in memory are moved to the
// start of the buffer, which is then shrunk to them; the others are used in
// place. Returns 0 when the file cannot be read.
s32 CddBlockLoad(u8* name, s32* offsets, s32 index) {
    u8* data;
    CddChunk* chunk;
    CddChunk* next;
    CddChunk header;
    s32 kept;
    s32 result;

    g_CddFileName = name;
    s_CddBlockIndex = index;
    data = CddBlockRead(name, offsets, index);
    if (data == NULL) {
        return 0;
    }
    while ((result = FileReadPoll()) == 0) {
    }
    kept = 0;
    if (result < 0) {
        HeapFree(data);
        return 0;
    }
    for (chunk = (CddChunk*)data; chunk->tag != CDD_TAG('E', 'X', 'I', 'T');
         chunk = next) {
        next = (CddChunk*)((u8*)chunk + chunk->size);
        g_CddCurChunk = &header;
        header = *chunk;
        g_CddNextChunk = next;
        switch (header.tag) {
        case CDD_TAG('S', 'N', 'B', 'D'):
        case CDD_TAG('E', 'N', 'T', '2'):
        case CDD_TAG('V', 'D', 'A', 'T'):
        case CDD_TAG('T', 'M', 'A', 'P'):
        case CDD_TAG('W', 'R', 'L', 'D'):
            CddChunkHandle(&header, chunk + 1);
            break;
        case CDD_TAG('C', 'A', 'I', 'H'):
            break;
        default:
            MemMove(data + kept, chunk + 1, header.size - sizeof(CddChunk));
            CddChunkHandle(&header, data + kept);
            kept += header.size - sizeof(CddChunk);
            break;
        }
    }
    if (kept == 0) {
        HeapFree(data);
    } else {
        HeapShrink(data, kept);
    }
    return 1;
}

// Adds `offset` to a texture coordinate, up to 255. `v` is the function's: with
// a local of its own the registers change.
#define OFFSET_TEXEL(texel, offset, v)                                         \
    {                                                                          \
        v = (texel) + (offset);                                                \
        if (v > 0xFF) {                                                        \
            v = 0xFF;                                                          \
        }                                                                      \
        (texel) = v;                                                           \
    }

// The mesh also goes to the actor class being loaded, while it has room.
static inline void CddMeshLoad(MeshNode* mesh) {
    s32 index;

    s_CurMesh = mesh;
    g_MeshCount++;
    if (s_CurMesh->unk4 != NULL) {
        s_CurMesh->unk4 += (s32)mesh;
    }
    MeshListAppend(s_CurMesh);
    if (s_CurActorClass != NULL) {
        index = s_ActorMeshSlot;
        if (index >= 0) {
            if (index < ACTOR_CLASS_MESH_MAX) {
                s_ActorMeshSlot = index + 1;
                s_CurActorClass->meshes[index] = s_CurMesh;
            }
        }
    }
}

// Loads one chunk of a level file; `data` points to the records after the
// chunk header.
void CddChunkHandle(CddChunk* chunk, void* data) {
    // The original reuses these across cases: VDAT keeps its column slack in
    // `du` and the packed VRAM position in `i`, INST its mesh count in `j`.
    s32 i;
    s32 j;
    s32 du;

    switch (chunk->tag) {
    case CDD_TAG('V', 'D', 'A', 'T'):
        // Read through `data`: a typed local here is copied to a register of
        // its own, which the ROM does not do.
        DAT_80077798.w = ((VdatImage*)data)->w;
        DAT_80077798.h = ((VdatImage*)data)->h;
        // A narrow image may start that many words into a 64 word texture
        // page column, so that every texel stays in one page.
        du = 0;
        if (DAT_80077798.w <= 16) {
            du = 48;
        } else if (DAT_80077798.w <= 32) {
            du = 32;
        } else if (DAT_80077798.w <= 48) {
            du = 16;
        }
        if (DAT_80077798.w != 0 || DAT_80077798.h != 0) {
            i = VramAlloc(&g_VdatRect, du);
        } else {
            i = 0;
        }
        //! @bug VramAlloc returns -1 when VRAM has no room: the error is
        //! counted, but the image is still uploaded, at (-1, -1).
        if (i == -1) {
            g_ErrorCount++;
        }
        DAT_80077798.y = i >> 16;
        g_VdatRect.x = i;
        if (DAT_80077798.w != 0 || DAT_80077798.h != 0) {
            LoadImage(&g_VdatRect, ((VdatImage*)data)->pixels);
            DrawSync(0);
        }
        break;
    case CDD_TAG('F', 'R', '2', 'D'): {
        SpriteSheet* sheet = data;

        sheet->vram = g_VdatRect;
        SpriteSheetRelocate(sheet);
        SpriteTableRegister(sheet);
        break;
    }
    case CDD_TAG('E', 'N', 'T', '2'):
        s_CurActorClass = ActorClassCreate(data);
        s_ActorMeshSlot = 0;
        break;
    case CDD_TAG('M', 'E', 'S', '2'):
        CddMeshLoad(data);
        break;
    case CDD_TAG('F', 'A', 'C', '2'): {
        MeshFace* face;
        MeshQuad* quad;
        s32 v;
        u16 clut;
        u16 tpage;
        s32 mode;

        s_CurMesh->faces = data;
        face = data;
        for (i = 0; i < chunk->count; i++) {
            du = (u16)g_VdatRect.x & 0x3F;
            if (du != 0) {
                mode = face->tpage & 3;
                if (mode != TEXTURE_4BIT) {
                    if (mode == TEXTURE_8BIT) {
                        du *= 2;
                    }
                } else {
                    du *= 4;
                }
                OFFSET_TEXEL(face->u0, du, v);
                OFFSET_TEXEL(face->u1, du, v);
                OFFSET_TEXEL(face->u2, du, v);
            }
            OFFSET_TEXEL(face->v0, (u8)DAT_80077798.y, v);
            OFFSET_TEXEL(face->v1, (u8)DAT_80077798.y, v);
            OFFSET_TEXEL(face->v2, (u8)DAT_80077798.y, v);
            clut = face->clut;
            face->clut = GetClut(((clut & 0x7E00) >> 5) + DAT_80077798.x,
                                 (clut & 0x1FF) + DAT_80077798.y);
            tpage = face->tpage;
            face->tpage = GetTPage(tpage & 3, (tpage & 0xC) >> 2,
                                   ((tpage & 0x1E0) * 2) + DAT_80077798.x,
                                   ((tpage & 0x10) * 0x10) + DAT_80077798.y);
            if (face->flags & FACE_QUAD) {
                quad = (MeshQuad*)face;
                OFFSET_TEXEL(quad->u3, du, v);
                OFFSET_TEXEL(quad->v3, (u8)DAT_80077798.y, v);
                face = (MeshFace*)(quad + 1);
            } else {
                face++;
            }
        }
        break;
    }
    case CDD_TAG('M', 'R', 'G', '2'):
        s_CurMesh->mrg = data;
        break;
    case CDD_TAG('K', 'X', 'P', 'S'):
        if (s_CurActorClass != NULL) {
            // The clip table and each frame's three tables hold offsets.
            KxpsClip** clips = data;

            for (i = 0; i < chunk->count; i++, clips++) {
                KxpsClip* clip;

                clip = *clips = (KxpsClip*)((u8*)data + (s32)*clips);
                for (j = 0; j < clip->frameCount; j++) {
                    KxpsFrame* frame = &clip->frames[j];

                    frame->parts = (KxpsPart*)((u8*)clip + (s32)frame->parts);
                    frame->boxes = (KxpsBox*)((u8*)clip + (s32)frame->boxes);
                    frame->points =
                        (KxpsPoint*)((u8*)clip + (s32)frame->points);
                }
            }
            s_CurActorClass->kxps = data;
            s_CurActorClass->kxpsCount = chunk->count;
        }
        break;
    case CDD_TAG('V', 'C', '_', 'A'):
        if (s_CurActorClass != NULL) {
            s_CurActorClass->vca = data;
        }
        break;
    case CDD_TAG('V', 'C', 'I', 'B'):
        if (s_CurActorClass != NULL) {
            s_CurActorClass->vcib = data;
            s_CurActorClass->vcibCount = chunk->count;
        }
        break;
    case CDD_TAG('W', 'R', 'L', 'D'):
        g_WorldMeshStart = g_MeshCount;
        break;
    case CDD_TAG('I', 'N', 'S', 'T'): {
        MeshNode* mesh;

        j = g_MeshCount - g_WorldMeshStart;
        g_WorldInstances = data;
        g_WorldInstanceCount = chunk->count;
        mesh = MeshListAt(g_WorldMeshStart);
        for (i = 0; i < j; i++) {
            g_WorldMeshes[i] = mesh;
            mesh = mesh->next;
        }
        g_WorldPolyCount = 0;
        g_WorldTriCount = 0;
        g_WorldQuadCount = 0;
        for (i = 0; i < g_WorldInstanceCount; i++) {
            mesh = g_WorldMeshes[g_WorldInstances[i].mesh];
            g_WorldPolyCount += mesh->faceCount;
            g_WorldQuadCount += mesh->faceCount - mesh->triCount;
            g_WorldTriCount += mesh->triCount;
        }
        break;
    }
    case CDD_TAG('I', 'R', 'G', 'B'):
        g_InstanceColors = data;
        g_InstanceColorCount = chunk->count;
        IrgbConvert();
        break;
    case CDD_TAG('I', 'R', 'G', '2'):
        g_InstanceColors = data;
        g_InstanceColorCount = chunk->count;
        break;
    case CDD_TAG('C', 'P', 'N', 'T'):
        g_PathPoints = data;
        g_PathPointCount = chunk->count;
        break;
    case CDD_TAG('C', 'L', 'N', 'K'):
        g_PathLinks = data;
        break;
    case CDD_TAG('C', 'C', 'A', 'M'):
        g_CameraKeys = data;
        break;
    case CDD_TAG('C', 'C', 'M', 'V'):
        g_CameraModelLists = data;
        break;
    case CDD_TAG('C', 'H', 'D', 'R'):
        // Turns the CPNT, CLNK, CCAM and CCMV indices into pointers.
        g_Paths = data;
        g_PathCount = chunk->count;
        for (i = 0; i < chunk->count; i++) {
            PathHeader* path = g_Paths;

            path->points = &g_PathPoints[(s32)path->points];
            path->links = &g_PathLinks[(s32)path->links];
            path->cameraKeys = &g_CameraKeys[(s32)path->cameraKeys];
            for (j = 0; j < path->pointCount; j++) {
                path->cameraKeys[j].models =
                    (CameraModelList*)(g_CameraModelLists +
                                       (s32)path->cameraKeys[j].models);
            }
            g_Paths++;
        }
        g_Paths = data;
        break;
    case CDD_TAG('T', 'R', 'I', 'G'): {
        SpawnPointList* list = data;

        g_SpawnPoints = list;
        list->points = (SpawnPoint*)(list + 1);
        SpawnPointsInit(list);
        break;
    }
    case CDD_TAG('A', 'T', 'X', '2'):
        // An animated texture belongs to the actor class being loaded, if
        // any; otherwise to the level.
        TexAnimInit(data, &g_VdatRect);
        if (s_CurActorClass != NULL && s_ActorMeshSlot >= 0) {
            TexAnimClassAdd(data, s_CurActorClass);
        } else {
            TexAnimLevelAdd(data);
        }
        break;
    // The second sound bank of a load is bank 1, its ids ORed with SOUND_BANK1.
    case CDD_TAG('S', 'N', 'B', 'H'):
        if (g_SoundNextIsBank1 != 0) {
            SoundBankHeaderLoad(SOUND_BANK1, data);
        } else {
            SoundBankHeaderLoad(0, data);
        }
        break;
    case CDD_TAG('S', 'N', 'B', 'D'):
        if (g_SoundNextIsBank1 != 0) {
            SoundBankDataUpload(SOUND_BANK1, data);
        } else {
            SoundBankDataUpload(0, data);
            g_SoundNextIsBank1 = 1;
        }
        break;
    case CDD_TAG('M', 'A', 'T', 'L'):
    case CDD_TAG('C', 'A', 'I', 'H'):
    case CDD_TAG('F', 'A', 'C', 'E'):
    case CDD_TAG('S', 'T', 'R', 'G'):
    case CDD_TAG('M', 'R', 'G', 'B'):
    case CDD_TAG('M', 'E', 'S', 'H'):
    case CDD_TAG('N', 'R', 'M', 'L'):
    case CDD_TAG('T', 'M', 'A', 'P'):
    case CDD_TAG('V', 'R', 'T', 'X'):
        break;
    default:
        s_CddUnknownChunks++;
        break;
    }
}

// Sets the semi-transparency bit of each corner colour from its face's
// FACE_SEMI_TRANS, and marks the mesh MESH_DRAWABLE.
void IrgbMeshConvert(MeshNode* mesh, u16* colors) {
    MeshFace* face;
    s32 i;
    s32 j;
    s32 count;

    face = mesh->faces;
    mesh->flags |= MESH_DRAWABLE;
    for (i = 0; i < mesh->faceCount; i++) {
        count = (face->flags & FACE_QUAD) ? 4 : 3;
        if (face->flags & FACE_SEMI_TRANS) {
            for (j = 0; j < count; j++) {
                colors[j] |= 0x8000;
            }
        } else {
            for (j = 0; j < count; j++) {
                colors[j] &= 0x7FFF;
            }
        }
        colors += count;
        if (face->flags & FACE_QUAD) {
            face = (MeshFace*)((MeshQuad*)face + 1);
        } else {
            face++;
        }
    }
}

// Converts the IRGB colours of each world instance's mesh.
void IrgbConvert(void) {
    WorldInstance* inst = g_WorldInstances;
    s32 i;

    for (i = 0; i < g_WorldInstanceCount; i++, inst++) {
        IrgbMeshConvert(g_WorldMeshes[inst->mesh],
                        (u16*)(g_InstanceColors + inst->colorOffset));
    }
}

// An id out of range gives class 0's name, as ActorClassCreate does.
char* ActorClassName(u32 index) {
    if (index >= ACTOR_CLASS_COUNT) {
        index = 0;
    }
    return s_ActorClassNames[index];
}

void TexAnimsReset(void) {
    g_TexAnims = NULL;
    g_TexAnimCount = 0;
    g_LevelTexAnims = NULL;
    g_LevelTexAnimCount = 0;
}

// Keeps the level's first animated texture and counts them; the script
// reaches them by index from it.
void TexAnimLevelAdd(TexAnim* anim) {
    if (g_LevelTexAnims == NULL) {
        g_LevelTexAnims = anim;
    }
    g_LevelTexAnimCount++;
}

// The same for an actor class, whose entities copy them.
void TexAnimClassAdd(TexAnim* anim, ActorClass* actorClass) {
    if (actorClass->texAnims == NULL) {
        actorClass->texAnims = anim;
    }
    actorClass->texAnimCount++;
}

// Moves the frames' coordinates, relative to the VDAT image, to where `vdat`
// was loaded and appends the animation to g_TexAnims. One without frames is
// left out of the list (its adder above still counts it).
void TexAnimInit(TexAnim* anim, RECT* vdat) {
    TexAnim** link;
    TexAnim* node;
    TexAnimFrame* frame;
    s32 i;

    if (anim->frameCount <= 0) {
        return;
    }
    anim->flags = 0;
    anim->unk5 = 0;
    frame = anim->frames;
    for (i = 0; i < anim->frameCount; i++, frame++) {
        frame->clutDstX += vdat->x;
        frame->clutDstY += vdat->y;
        frame->clutSrcX += vdat->x;
        frame->clutSrcY += vdat->y;
        frame->dstX += vdat->x;
        frame->dstY += vdat->y;
        frame->srcX += vdat->x;
        frame->srcY += vdat->y;
    }
    link = &g_TexAnims;
    while ((node = *link) != NULL) {
        link = &node->next;
    }
    *link = anim;
    g_TexAnimCount++;
}

// Steps each animated texture's frame and scroll offset and queues the VRAM
// moves that show them: the frame's CLUT run when it changes, and its texel
// rectangle, rotated by the scroll offset (up to four pieces), when the
// frame's source or the offset changes. Bit 0 of `flags` forces both.
void TexAnimsTick(void) {
    TexAnim* anim;
    TexAnimFrame* cur;
    TexAnimFrame* prev;
    DR_MOVE* buf;
    DR_MOVE* prim;
    RECT rect;
    s32 x;
    s32 y;
    s32 oldX;
    s32 oldY;

    if (g_TexAnimCount == 0) {
        return;
    }
    buf = HeapAllocTop(g_TexAnimCount * TEX_ANIM_MOVES * sizeof(DR_MOVE) + 4);
    if (buf == NULL) {
        return;
    }
    prim = buf + g_TexAnimCount * TEX_ANIM_MOVES - 1;
    for (anim = g_TexAnims; anim != NULL; anim = anim->next) {
        if (anim->frame < 0) {
            anim->frame = 0;
        } else if (anim->frame >= anim->frameCount << 8) {
            anim->frame = (anim->frameCount << 8) - 1;
        }
        prev = &anim->frames[anim->frame >> 8];
        anim->frame += anim->frameStep;
        if (anim->frame < 0) {
            anim->frame = (anim->frameCount << 8) - 1;
        } else if (anim->frame >= anim->frameCount << 8) {
            anim->frame = 0;
        }
        cur = &anim->frames[anim->frame >> 8];
        if ((cur != prev && (cur->clutSrcX != prev->clutSrcX ||
                             cur->clutSrcY != prev->clutSrcY)) ||
            (anim->flags & TEX_ANIM_REFRESH)) {
            rect.x = cur->clutSrcX;
            rect.y = cur->clutSrcY;
            rect.w = cur->clutWidth;
            rect.h = 1;
            SetDrawMove(prim, &rect, cur->clutDstX, cur->clutDstY);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 5);
            prim--;
        }

        oldY = anim->scrollY;
        y = oldY + anim->scrollStepY;
        while (y >= cur->height << 8) {
            y -= cur->height << 8;
        }
        while (y < 0) {
            y += cur->height << 8;
        }
        anim->scrollY = y;
        y >>= 8;
        oldY >>= 8;

        oldX = anim->scrollX;
        x = oldX + anim->scrollStepX;
        while (x >= cur->width << 8) {
            x -= cur->width << 8;
        }
        while (x < 0) {
            x += cur->width << 8;
        }
        anim->scrollX = x;
        x >>= 8;
        x &= ~3;
        oldX >>= 8;
        oldX &= ~3;

        if (y == oldY && x == oldX &&
            (cur == prev ||
             (cur->srcX == prev->srcX && cur->srcY == prev->srcY)) &&
            !(anim->flags & TEX_ANIM_REFRESH)) {
            continue;
        }
        anim->flags &= ~TEX_ANIM_REFRESH;
        rect.x = cur->srcX + x;
        rect.y = cur->srcY + y;
        rect.w = cur->width - x;
        rect.h = cur->height - y;
        SetDrawMove(prim, &rect, cur->dstX, cur->dstY);
        addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 5);
        prim--;
        if (x != 0) {
            rect.x = cur->srcX;
            rect.y = cur->srcY + y;
            rect.w = x;
            rect.h = cur->height - y;
            SetDrawMove(prim, &rect, cur->dstX + cur->width - x, cur->dstY);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 5);
            prim--;
        }
        if (y != 0) {
            rect.x = cur->srcX + x;
            rect.y = cur->srcY;
            rect.w = cur->width - x;
            rect.h = y;
            SetDrawMove(prim, &rect, cur->dstX, cur->dstY + cur->height - y);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 5);
            prim--;
        }
        if (x != 0 && y != 0) {
            rect.x = cur->srcX;
            rect.y = cur->srcY;
            rect.w = x;
            rect.h = y;
            SetDrawMove(prim, &rect, cur->dstX + cur->width - x,
                        cur->dstY + cur->height - y);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 5);
            prim--;
        }
    }
    HeapFreeDeferred(HeapShrinkFront(buf, prim));
}
