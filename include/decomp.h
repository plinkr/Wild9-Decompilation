// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_DECOMP_H
#define WILD9_DECOMP_H

#include "types.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

#ifndef NULL
#define NULL ((void*)0)
#endif

// Screen parameters, set by ScreenInit(width, height): `unk0`/`unk2`
// the size, `unk4`/`unk6` its half (the GTE geometry offset), `unkC`/`unkE`
// the last pixel (PointsOffScreen clips against them), `unk1C` the projection
// distance (GTE H).
typedef struct {
    s16 unk0;  /* 0x00 */
    s16 unk2;  /* 0x02 */
    s16 unk4;  /* 0x04 */
    s16 unk6;  /* 0x06 */
    s16 unk8;  /* 0x08 */
    s16 unkA;  /* 0x0A */
    s16 unkC;  /* 0x0C */
    s16 unkE;  /* 0x0E */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
} D_80081258_Type;

// True when `p` is neither in the scratchpad (0x1F800000..0x1F8003FF) nor in
// main RAM (0x80000000..0x80200000). The functions that test it count such
// pointers in g_ErrorCount instead of using them.
#define IS_BAD_PTR(p)                                                          \
    ((u32)(p) <= 0x1F7FFFFFU || (u32)(p) + 0xE07FFC00 <= 0x607FFBFFU ||        \
     (u32)(p) > 0x80200000U)

// The game's abs() calls are expanded inline (bgez, negu), which -fno-builtin
// would turn into calls. It evaluates `x` once: `x >= 0 ? x : -x` written on a
// difference folds into two subtractions and a branch (func_8003F558).
#define ABS(x) __builtin_abs(x)

// Draw and display environments of one frame: g_FrameEnvs holds two
// (ScreenInit fills them with SetDefDrawEnv and SetDefDispEnv),
// FrameBeginSwapOt points g_CurDrawEnv to the current one and VSyncSubmitFrame
// puts g_SubmitDrawEnv on the GPU.
typedef struct {
    DRAWENV draw; /* 0x00 */
    DISPENV disp; /* 0x5C */
} FrameEnv;

// Level descriptor, 0xF0 bytes, that D_80077A44 points to. By
// D_8007B350.vars.unk300, func_8003E950 selects D_8006F8B4, D_8006F9A4,
// D_8006FA94 or D_8006FB84 and func_80046560 D_8007AFB8 or D_8007B0A8.
typedef struct {
    u8 unk0;         /* 0x00 */
    u8 pad1[0x3];    /* 0x01 */
    u8 unk4;         /* 0x04 */
    u8 pad5[0x3];    /* 0x05 */
    u8 unk8;         /* 0x08 */
    u8 pad9[0x3];    /* 0x09 */
    s32 unkC;        /* 0x0C */
    s32 unk10;       /* 0x10 */
    s32 unk14;       /* 0x14 */
    s32 unk18;       /* 0x18 */
    s32 unk1C;       /* 0x1C */
    s32 unk20;       /* 0x20 */
    s32 count;       /* 0x24 */
    s32 unk28;       /* 0x28 */
    s32 unk2C;       /* 0x2C */
    s32 unk30;       /* 0x30 */
    s32 unk34;       /* 0x34 */
    s16 unk38;       /* 0x38 */
    u8 pad3A[0x2];   /* 0x3A */
    s32 unk3C;       /* 0x3C */
    s32 unk40;       /* 0x40 */
    s32 unk44;       /* 0x44 */
    s32 unk48;       /* 0x48 */
    s32 unk4C;       /* 0x4C */
    s32 unk50;       /* 0x50 */
    s32 unk54;       /* 0x54 */
    s32 unk58;       /* 0x58 */
    s32 unk5C;       /* 0x5C */
    s32 unk60[3][3]; /* 0x60 */
    s32 unk84;       /* 0x84 */
    s16* unk88;      /* 0x88 */
    u16* unk8C;      /* 0x8C */
    s32 unk90;       /* 0x90 */
    s32 unk94;       /* 0x94 */
    s32 unk98;       /* 0x98 */
    s32 unk9C;       /* 0x9C */
    s32 unkA0;       /* 0xA0 */
    s32 unkA4;       /* 0xA4 */
    s32 unkA8;       /* 0xA8 */
    s32 unkAC;       /* 0xAC */
    s32 unkB0;       /* 0xB0 */
    s32 unkB4;       /* 0xB4 */
    s32 unkB8;       /* 0xB8 */
    s32 unkBC;       /* 0xBC */
    s32 unkC0;       /* 0xC0 */
    s32 unkC4;       /* 0xC4 */
    s32 unkC8;       /* 0xC8 */
    s32 unkCC;       /* 0xCC */
    s32 unkD0;       /* 0xD0 */
    s32 unkD4;       /* 0xD4 */
    s32 unkD8;       /* 0xD8 */
    s32 unkDC;       /* 0xDC */
    s32 unkE0;       /* 0xE0 */
    s32 unkE4;       /* 0xE4 */
    s32 unkE8;       /* 0xE8 */
    s32 unkEC;       /* 0xEC */
} Ctx;

typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
} Afc;

// Per port entry of D_8007C100: two values (`unk0`, `unk8`), each with the
// frames it lasts (`unk4`, `unkC`). func_8001DA34 and func_8001DA70 raise
// them; func_8001DAAC passes each to func_8001D96C or func_8001D9B8 until its
// countdown ends, then passes 0.
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_8007C100_Entry;

// FAC2 chunk face, 0x20 bytes: a textured triangle. CddChunkHandle moves its
// texture coordinates, CLUT and texture page to where the VDAT image was
// loaded. Bit 0 of `flags` marks a quad (MeshQuad).
typedef struct {
    u8 pad0[0x6];  /* 0x00 */
    u8 flags;      /* 0x06 */
    u8 pad7;       /* 0x07 */
    u8 u0;         /* 0x08 */
    u8 v0;         /* 0x09 */
    u16 clut;      /* 0x0A */
    u8 padC[0x8];  /* 0x0C */
    u8 u1;         /* 0x14 */
    u8 v1;         /* 0x15 */
    u16 tpage;     /* 0x16 */
    u8 pad18[0x6]; /* 0x18 */
    u8 u2;         /* 0x1E */
    u8 v2;         /* 0x1F */
} MeshFace;

// FAC2 quad, 0x28 bytes: a face followed by its fourth vertex.
typedef struct {
    MeshFace tri;  /* 0x00 */
    u8 pad20[0x6]; /* 0x20 */
    u8 u3;         /* 0x26 */
    u8 v3;         /* 0x27 */
} MeshQuad;

// Mesh of a MES2 chunk. MeshListAppend links it into the list g_MeshListHead,
// g_WorldMeshes indexes the meshes of the world, and CddChunkHandle attaches
// the FAC2 and MRG2 chunks that follow it. WorldRenderModel draws it (from
// WorldRenderPathModels, and as Entity.data from EntityPartsDraw): one
// primitive of 0x34 bytes per face, and in debug mode its bounding box.
typedef struct MeshNode {
    struct MeshNode* next; /* 0x00 */
    u8* unk4;              /* 0x04 */
    u16 flags;             /* 0x08 */
    u16 faceCount;         /* 0x0A */
    u8 padC[0x2];          /* 0x0C */
    u16 triCount;          /* 0x0E */
    MeshFace* faces;       /* 0x10 */
    u8 pad14[0x4];         /* 0x14 */
    u8* mrg;               /* 0x18 */
    SVECTOR boxMin;        /* 0x1C */
    SVECTOR boxMax;        /* 0x24 */
} MeshNode;

// INST chunk record, 0x24 bytes: an instance of the world mesh
// g_WorldMeshes[mesh] (CddChunkHandle, IrgbConvert, WorldRenderPathModels).
// Laid out as a MATRIX with `mesh` in its padding: WorldRenderPathModels
// rotates the columns of `unk0` and adds `unk14` to the translation.
typedef struct {
    s16 unk0[3][3]; /* 0x00 */
    s16 mesh;       /* 0x12 */
    s32 unk14[3];   /* 0x14 */
    s32 unk20;      /* 0x20 */
} WorldInstance;

// A centre coordinate of a KxpsBox, also read by bytes:
// CollisionModelBoxTransform takes the sign from bit 7 of `byte[1]` (`lbu` at
// 0x5, 0x7 and 0x9 of the box, `srl 7`) and the low 15 bits from `half`.
typedef union {
    s16 half;   /* 0x0 */
    u8 byte[2]; /* 0x0 */
} KxpsBoxCoord;

// Box record of a KxpsFrame, 0x10 bytes, relative to the entity; scripts and
// natives also build one for CollisionBoxAdd. `type` is its list in
// EntityData.boxLists. CollisionModelBoxTransform copies `unk1` to `unk3`
// into the CollisionBox, CollisionBoxAdd `unk1` only.
typedef struct {
    u8 type;              /* 0x00 */
    u8 unk1;              /* 0x01 */
    u8 unk2;              /* 0x02 */
    u8 unk3;              /* 0x03 */
    KxpsBoxCoord centerX; /* 0x04 */
    KxpsBoxCoord centerY; /* 0x06 */
    KxpsBoxCoord centerZ; /* 0x08 */
    s16 halfX;            /* 0x0A */
    s16 halfY;            /* 0x0C */
    s16 halfZ;            /* 0x0E */
} KxpsBox;

// Point record of a KxpsFrame, 0xC bytes: CollisionAddModelBoxes copies `id`
// and rotates `pos` into an EntityPoint.
typedef struct {
    u8 id;        /* 0x00 */
    u8 pad1[0x1]; /* 0x01 */
    s16 pos[3];   /* 0x02 */
    u8 pad8[0x4]; /* 0x08 */
} KxpsPoint;

// Part record of a KxpsFrame, 0x10 bytes, one per part of the entity
// (EntityAnimTick): the handwritten blend helpers func_80024328 and
// func_80024398 read `m` as a 3x3 rotation of s8 values (`lb 0x1..0x9`, each
// << 5 a 4.12 value), func_8002455C and func_80024578 `t` as the translation
// (`lh 0xA..0xE`). Bit 0 of `flags` hides the part for the frame.
typedef struct {
    u8 flags; /* 0x00 */
    s8 m[9];  /* 0x01 */
    s16 t[3]; /* 0x0A */
} KxpsPart;

// First word of a KxpsFrame: `byte[0]` is the mode (KXPS_FRAME_* in anim.c),
// `byte[2]` the number of boxes and `byte[3]` of points;
// CollisionAddModelBoxes tests both counts at once through `word` (`lw`,
// `& 0xFFFF0000`).
typedef union {
    u32 word;   /* 0x0 */
    u8 byte[4]; /* 0x0 */
} KxpsFrameHead;

// One frame of a KxpsClip: CddChunkHandle turns its three offsets into
// pointers. EntityData.animFrame points to the current one.
typedef struct {
    KxpsFrameHead head; /* 0x00 */
    KxpsPart* parts;    /* 0x04 */
    KxpsBox* boxes;     /* 0x08 */
    KxpsPoint* points;  /* 0x0C */
} KxpsFrame;

// A KXPS chunk record, one animation clip: `frameCount` frames follow the
// header. `blendMask` picks the mode 0 frames EntityAnimTick blends from their
// neighbours. EntityData.clips is the actor class's table of them, `clip` the
// current.
typedef struct {
    u16 blendMask;       /* 0x00 */
    u16 frameCount;      /* 0x02 */
    KxpsFrame frames[1]; /* 0x04 */
} KxpsClip;

// CLNK chunk record, 8 bytes: flags, then the animation (`unk2`) and the
// frame (`unk4`) PathTakeLink links to.
typedef struct {
    u8 flags;     /* 0x00 */
    u8 pad1;      /* 0x01 */
    u16 path;     /* 0x02 */
    u16 point;    /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
} PathLink;

// VCIB chunk record, 0x48 bytes (ActorClass.vcib), one per variant of an
// actor class: ActorCreate and EntityInitFromVcib build an actor from it.
// `scriptEntry` is the byte offset in the class's VC_A where the actor's
// main script starts (0xFFFF: none), and `attackScript` to `removeScript` are
// those of the scripts EntityFireEvent runs for each event (0: none); `unk46`
// is event 4's, which nothing fires.
typedef struct {
    u16 scriptEntry;  /* 0x00 */
    u16 unk2;         /* 0x02 */
    u16 unk4;         /* 0x04 */
    u16 unk6;         /* 0x06 */
    u16 unk8;         /* 0x08 */
    u8 unkA;          /* 0x0A */
    u8 padB[0x1];     /* 0x0B */
    u16 unkC;         /* 0x0C */
    u16 unkE;         /* 0x0E */
    u16 ignoreLists;  /* 0x10 */
    u8 list;          /* 0x12 */
    u8 pad13[0x1];    /* 0x13 */
    s16 unk14;        /* 0x14 */
    s16 unk16;        /* 0x16 */
    s16 unk18;        /* 0x18 */
    s16 unk1A;        /* 0x1A */
    s16 unk1C;        /* 0x1C */
    s16 unk1E;        /* 0x1E */
    s16 unk20;        /* 0x20 */
    s16 unk22;        /* 0x22 */
    s16 unk24;        /* 0x24 */
    s16 unk26;        /* 0x26 */
    s16 unk28;        /* 0x28 */
    s16 unk2A;        /* 0x2A */
    s16 unk2C;        /* 0x2C */
    s16 unk2E;        /* 0x2E */
    s16 scale;        /* 0x30 */
    s16 hitPoints;    /* 0x32 */
    s16 attack;       /* 0x34 */
    s16 unk36;        /* 0x36 */
    s16 unk38;        /* 0x38 */
    u16 attackScript; /* 0x3A */
    u16 touchScript;  /* 0x3C */
    u16 hurtScript;   /* 0x3E */
    u16 bodyScript;   /* 0x40 */
    u16 deathScript;  /* 0x42 */
    u16 removeScript; /* 0x44 */
    u16 unk46;        /* 0x46 */
} VcibRecord;

#define ACTOR_CLASS_MESH_MAX 32

// Actor class of an ENT2 chunk, 0xA4 bytes, in g_ActorClasses[id]
// (ActorClassCreate). CddChunkHandle attaches the chunks that follow it.
// ActorCreate builds an entity of `nodeCount` nodes, the root and one per
// mesh.
typedef struct {
    s32 id;                                 /* 0x00 */
    s32 nodeCount;                          /* 0x04 */
    MeshNode* meshes[ACTOR_CLASS_MESH_MAX]; /* 0x08 */
    KxpsClip** kxps;                        /* 0x88 */
    s32 kxpsCount;                          /* 0x8C */
    u8* vca;                                /* 0x90 */
    s32 vcibCount;                          /* 0x94 */
    VcibRecord* vcib;                       /* 0x98 */
    struct TexAnim* texAnims;               /* 0x9C */
    s32 texAnimCount;                       /* 0xA0 */
} ActorClass;

// A frame of a SpriteSheet. `u0` to `tpage` are laid out as in a primitive
// (copyUV0Clut, copyUV1TPage). `flags` holds its page's colour depth (bits 0
// and 1) and semi transparency rate (bits 2 and 3), and
// SPRITE_FRAME_SEMI_TRANS. u/v and the positions `tpageX` to `clutY` are
// relative to the sheet's image: SpriteSheetRelocate shifts u/v in place and
// computes `tpage` and `clut` from the positions.
typedef struct SpriteFrame {
    u8 u0;      /* 0x00 */
    u8 v0;      /* 0x01 */
    u16 clut;   /* 0x02 */
    u8 u1;      /* 0x04 */
    u8 v1;      /* 0x05 */
    u16 tpage;  /* 0x06 */
    s16 x0;     /* 0x08 */
    s16 y0;     /* 0x0A */
    s16 x1;     /* 0x0C */
    s16 y1;     /* 0x0E */
    s32 flags;  /* 0x10 */
    u16 tpageX; /* 0x14 */
    u16 tpageY; /* 0x16 */
    u16 clutX;  /* 0x18 */
    u16 clutY;  /* 0x1A */
} SpriteFrame;

#define SPRITE_FRAME_SEMI_TRANS 0x10

// An FR2D record of W9.CDD: `frameCount` frames, registered in g_SpriteTable
// at `id` (SpriteTableRegister). `vram` is where CddChunkHandle loaded its
// image. `use` holds a font's fixed advance (8 when 0) and flags, or the
// columns and rows of a background layer's tiles.
typedef struct SpriteSheet {
    s32 id;         /* 0x00 */
    s32 frameCount; /* 0x04 */
    RECT vram;      /* 0x08 */
    union {
        struct {
            u16 advance; /* 0x10 */
            u16 flags;   /* 0x12 */
        } font;
        struct {
            u16 columns; /* 0x10 */
            u16 rows;    /* 0x12 */
        } layer;
    } use;                 /* 0x10 */
    SpriteFrame frames[1]; /* 0x14 */
} SpriteSheet;

// Particle.arg, the word a particle's `update` reads. ParticleEmit stores in
// it, by its emitter's mode (`flags & 0xFF00`), the Entity it was given
// (0x100), the entity's facing (0x200), an emitter pointer (0x300) or the
// emitter's `arg` as it is; ParticleUpdateBurstOnEnd passes it on as an
// angle, ParticleUpdateEmitOnEnd as an emitter.
typedef union {
    void* ptr; /* 0x00 */
    s32 val;   /* 0x00 */
} ParticleArg;

// A sprite's colour: SpriteDraw has the GTE depth cue it (gte_ldrgb), or in
// screen space stores `word` over the primitive's rgb and code (setRGBC0).
// 0x80 is the texture's own colour.
typedef union {
    struct {
        u8 r;    /* 0x00 */
        u8 g;    /* 0x01 */
        u8 b;    /* 0x02 */
        s8 unk3; /* 0x03 */
    } c;
    s32 word; /* 0x00 */
} SpriteColor;

// A particle's colour (+0x0C..+0x13): ParticlesUpdateDraw copies `word` to
// its sprite (lw 0xC, sw 0x8; step[0] lands in the sprite's `unk3`) and each
// frame adds step[i] to rgb[i], clamped to 0..255 (`rgb` is the view that
// loop walks); ParticleUpdateBounce tests r, g and b at once (lw 0xC, and
// 0xFFFFFF). `life` is in the union because the word view pads its six
// colour bytes to 8.
typedef union {
    struct {
        u8 r;       /* 0x00 */
        u8 g;       /* 0x01 */
        u8 b;       /* 0x02 */
        s8 step[3]; /* 0x03 */
        u16 life;   /* 0x06 */
    } c;
    u8 rgb[3];        /* 0x00 */
    SpriteColor word; /* 0x00 */
} ParticleColor;

// Frame `frame` of `sheet`, which SpriteDraw draws as a quad. SpriteTickFrame
// advances `framePos` (8.8 frames) by `frameStep`. `scale` and `scaleY` are
// 8.8 (0x100 is the frame's size). Each particle owns one; the HUD and the
// shadows build theirs on the stack.
typedef struct {
    s16 framePos;       /* 0x00 */
    s16 frameStep;      /* 0x02 */
    s16 scale;          /* 0x04 */
    s16 scaleY;         /* 0x06 */
    SpriteColor color;  /* 0x08 */
    u8 flags;           /* 0x0C */
    u8 frame;           /* 0x0D */
    u8 padE[0x2];       /* 0x0E */
    s32 unk10;          /* 0x10 */
    u8 pad14[0x4];      /* 0x14 */
    SpriteSheet* sheet; /* 0x18 */
} Sprite;

// Sprite.flags. SPRITE_SCREEN: the position is on screen (x and y from the
// centre) and the quad goes at OT entry 2, in front of the world and behind
// the text; otherwise it is a world position, and the quad faces the camera
// unless SPRITE_ORIENTED, which turns its matrix with the camera's.
// EntityListDraw gives a kind 4 entity's particle the entity's angles
// (SPRITE_ENTITY_ANGLES) and its sprite the entity's scale
// (SPRITE_ENTITY_SCALE). SPRITE_SCALE_XY: `scaleY` scales y apart from x,
// except on a SPRITE_ORIENTED sprite.
#define SPRITE_FLIP_X 0x1
#define SPRITE_SCREEN 0x4
#define SPRITE_ORIENTED 0x8
#define SPRITE_ENTITY_ANGLES 0x10
#define SPRITE_ENTITY_SCALE 0x20
#define SPRITE_SCALE_XY 0x40

// A particle, a 0x54-byte node of g_ParticlePool. Particles move between the
// active list (g_ActiveParticles) and the free list (g_FreeParticles, linked
// through `next` only). After `delay` updates, ParticlesUpdateDraw calls
// `update`, draws its sprite at x, y, z (20.12) turned by its angles, adds
// its spins, and while its life (`color.c.life`) lasts steps its colour, its
// sprite's scale, its velocity and its position; then it frees it.
typedef struct Particle {
    struct Particle* prev;            /* 0x00 */
    struct Particle* next;            /* 0x04 */
    u16 index;                        /* 0x08 */
    u8 flags;                         /* 0x0A */
    u8 delay;                         /* 0x0B */
    ParticleColor color;              /* 0x0C */
    s32 x;                            /* 0x14 */
    s32 y;                            /* 0x18 */
    s32 z;                            /* 0x1C */
    s32 velX;                         /* 0x20 */
    s32 velY;                         /* 0x24 */
    s32 velZ;                         /* 0x28 */
    s32 accelX;                       /* 0x2C */
    s32 accelY;                       /* 0x30 */
    s32 accelZ;                       /* 0x34 */
    s16 rotX;                         /* 0x38 */
    s16 rotY;                         /* 0x3A */
    s16 rotZ;                         /* 0x3C */
    s16 spinX;                        /* 0x3E */
    s16 spinY;                        /* 0x40 */
    s16 spinZ;                        /* 0x42 */
    s32 scaleStep;                    /* 0x44 */
    Sprite* sprite;                   /* 0x48 */
    void (*update)(struct Particle*); /* 0x4C */
    ParticleArg arg;                  /* 0x50 */
} Particle;

// Particle.flags tested by ParticlesUpdateDraw and ParticlesTickFrames.
// PARTICLE_NO_LIFE: its life does not count down, so nothing below ends it.
// PARTICLE_LOOP: the wrap of its sprite's animation does not end it.
// PARTICLE_FADE_END and PARTICLE_SHRINK_END: it ends once its colour has
// faded to black or its scale to 0. ParticleSpawn also leaves the request's
// PARTICLE_PRIORITY_HIGH (particle.h) in bit 0x80.
#define PARTICLE_NO_LIFE 0x1
#define PARTICLE_LOOP 0x4
#define PARTICLE_FADE_END 0x20
#define PARTICLE_SHRINK_END 0x40

// 0x114-byte record of D_8007BD18 (two of them; func_800451E8 indexes it by
// EntityData.unk160[0]). `unkC4[unk20]` is a ring of particle nodes whose
// offsets from D_8007BF40 sit in `unk24`.
typedef struct {
    s32 unk0;            /* 0x00 */
    s32 unk4;            /* 0x04 */
    s32 unk8;            /* 0x08 */
    u8 padC[0x4];        /* 0x0C */
    s32 unk10;           /* 0x10 */
    s32 unk14;           /* 0x14 */
    s32 unk18;           /* 0x18 */
    s32 unk1C;           /* 0x1C */
    s32 unk20;           /* 0x20 */
    s16 unk24[20][4];    /* 0x24 */
    Particle* unkC4[20]; /* 0xC4 */
} D_8007BD18_Slot;

struct Entity;

// Script interpreter state, 0x64 bytes (func_8004AF38 allocates and links
// it). ScriptThreadRun runs the bytecode at `pc`, one D_8006E8C8 handler per
// opcode, while `unk58` counts frames to wait. The stream handlers address
// the words at `unk8` with an index read from the bytecode.
typedef struct ScriptCtx {
    struct ScriptCtx* next; /* 0x00 */
    struct ScriptCtx* prev; /* 0x04 */
    s32 unk8[15];           /* 0x08 */
    struct Entity* unk44;   /* 0x44 */
    u8* pc;                 /* 0x48 */
    u8* unk4C;              /* 0x4C */
    s32 unk50;              /* 0x50 */
    VcibRecord* unk54;      /* 0x54 */
    s16 unk58;              /* 0x58 */
    s16 unk5A;              /* 0x5A */
    u8* unk5C;              /* 0x5C */
    u8* unk60;              /* 0x60 */
} ScriptCtx;

// Opcode of the script interpreter (D_8006E8C8, 0xBC entries): the handler
// ScriptThreadRun calls with the stream past the opcode byte (it returns 0 to
// stop), and the size func_8003BF84 adds to skip the whole instruction.
typedef struct {
    s32 (*handler)(ScriptCtx*); /* 0x00 */
    s8 size;                    /* 0x04 */
    u8 pad5[0x3];               /* 0x05 */
} ScriptOpcode;

// Object variable of the script (D_8006EEB0, 0x81 entries): byte offset into
// the object's data block and access width (1, 2 or 4), as func_80036B9C,
// func_80036C18, func_80036CC4 and func_80036D64 read and write it.
typedef struct {
    u16 offset; /* 0x00 */
    u8 size;    /* 0x02 */
    u8 pad3;    /* 0x03 */
} D_8006EEB0_Field;

// A word the game reads both whole (`lw`, one mask over both halves) and as
// two halfwords (`lhu`): Entity + 0xC, EntityData + 0x4 and
// PathState + 0x8 (RigCarrySpring).
typedef union {
    u32 word;    /* 0x0 */
    u16 half[2]; /* 0x0 */
} HalfwordPair;

// Game object, 0x50 bytes: an actor's comes from the pool (EntityPoolAlloc),
// the camera's from the heap (EntityAlloc, EntityInit clears it). Actors sit
// in the 15 lists of g_EntityLists, linked both ways; a free node is linked
// into the pool's free list. `data` points to a block whose layout depends on
// the kind of object (`unkC.half[1]`): EntityData for those built by
// ActorCreate, CameraEntityData for the camera, a MeshNode for a part (kind 3)
// of an actor (kind 5). An actor's parts are one heap block, chained through
// `prev` and `next` from `parts`. CameraUpdate builds the camera's matrix at
// `matrix`.
typedef struct Entity {
    struct Entity* prev;     /* 0x00 */
    struct Entity* next;     /* 0x04 */
    struct Entity* parts;    /* 0x08 */
    HalfwordPair unkC;       /* 0x0C */
    void* data;              /* 0x10 */
    struct Particle* sprite; /* 0x14 */
    MATRIX matrix;           /* 0x18 */
    HalfwordPair unk38;      /* 0x38 */
    s16 unk3C;               /* 0x3C */
    s16 unk3E;               /* 0x3E */
    s16 unk40;               /* 0x40 */
    s16 unk42;               /* 0x42 */
    s32 unk44;               /* 0x44 */
    s32 unk48;               /* 0x48 */
    s32 unk4C;               /* 0x4C */
} Entity;

// Entity.unkC.half[0] bits of a part. EntityAnimTick recomputes PART_NOT_DRAWN
// each tick from the frame's part record and PART_HIDE (script op 0x7D,
// func_80034788); script op 0x75 (func_80039944) sets PART_SCATTERED, which
// sends the parts flying.
#define PART_NOT_DRAWN 0x2
#define PART_HIDE 0x1000
#define PART_SCATTERED 0x2000

// Data block of the camera object g_CameraEntity (0x6C bytes, CameraCreate).
// LevelLogicFrame copies the camera path's pose into it every frame; the
// angles are in 4096ths of a turn. CameraUpdate turns unk18..unk20 (a point
// in the world) and unkC..unk14 (an offset in the camera's axes) into the
// camera's translation. The offsets, eased by CameraOffsetsUpdate, are [0]
// the side lead, [1] the look up or down and [2] the depth.
typedef struct {
    s32 flags;           /* 0x00 */
    s16 rotX;            /* 0x04 */
    s16 rotY;            /* 0x06 */
    s16 roll;            /* 0x08 */
    s16 pathAngle;       /* 0x0A */
    s32 unkC;            /* 0x0C */
    s32 unk10;           /* 0x10 */
    s32 unk14;           /* 0x14 */
    s32 unk18;           /* 0x18 */
    s32 unk1C;           /* 0x1C */
    s32 unk20;           /* 0x20 */
    u8 pad24[0x18];      /* 0x24 */
    s32 offsetDelay[3];  /* 0x3C */
    s32 offset[3];       /* 0x48 */
    s32 offsetTarget[3]; /* 0x54 */
    s32 offsetSpeed[3];  /* 0x60 */
} CameraEntityData;

// Frame of an ATX2 animated texture, 0x18 bytes: a CLUT run and a texel
// rectangle, each copied in VRAM from its source to its destination (VRAM
// words; TexAnimInit adds the VDAT's position to the eight coordinates).
typedef struct {
    u8 pad0[0x2];  /* 0x00 */
    u16 clutWidth; /* 0x02 */
    u16 clutDstX;  /* 0x04 */
    u16 clutDstY;  /* 0x06 */
    u16 clutSrcX;  /* 0x08 */
    u16 clutSrcY;  /* 0x0A */
    u16 width;     /* 0x0C */
    u16 height;    /* 0x0E */
    u16 dstX;      /* 0x10 */
    u16 dstY;      /* 0x12 */
    u16 srcX;      /* 0x14 */
    u16 srcY;      /* 0x16 */
} TexAnimFrame;

// ATX2 chunk, an animated texture, linked into the list g_TexAnims by
// TexAnimInit. g_LevelTexAnims keeps the level's first one and
// ActorClass.texAnims a class's, which ActorCreate copies to
// EntityData.texAnims; func_8003ABF4 walks them through `next`. `frame` and
// the scroll offsets are 8.8 fixed point, stepped once a frame by
// TexAnimsTick; bit 0 of `flags` makes it copy the current frame again.
typedef struct TexAnim {
    struct TexAnim* next;   /* 0x00 */
    u8 flags;               /* 0x04 */
    u8 unk5;                /* 0x05 */
    s16 frameCount;         /* 0x06 */
    s16 frame;              /* 0x08 */
    u16 frameStep;          /* 0x0A */
    s16 scrollX;            /* 0x0C */
    s16 scrollY;            /* 0x0E */
    s16 scrollStepX;        /* 0x10 */
    s16 scrollStepY;        /* 0x12 */
    TexAnimFrame frames[1]; /* 0x14 */
} TexAnim;

// Spawn point of the list D_8007768C, 0x30 bytes: func_8004B558 walks them
// as an array (stride 0x30) after the TRIG chunk header. `unkC` and `unkE`
// are the class and variant passed to ActorCreate, and `unk8` the object
// spawned from it. With flag 8 in `unk10`, the next element is its saved copy
// (func_8004B494 refreshes it, func_8004BB54 tests it).
typedef struct D_8007768C_Node {
    struct D_8007768C_Node* next; /* 0x00 */
    s32 unk4;                     /* 0x04 */
    struct Entity* unk8;          /* 0x08 */
    u16 unkC;                     /* 0x0C */
    u16 unkE;                     /* 0x0E */
    u16 unk10;                    /* 0x10 */
    s16 unk12;                    /* 0x12 */
    s16 unk14;                    /* 0x14 */
    s16 unk16;                    /* 0x16 */
    s16 unk18;                    /* 0x18 */
    s16 unk1A;                    /* 0x1A */
    s16 unk1C;                    /* 0x1C */
    s16 unk1E;                    /* 0x1E */
    s32 unk20;                    /* 0x20 */
    s32 unk24;                    /* 0x24 */
    s32 unk28;                    /* 0x28 */
    u16 unk2C;                    /* 0x2C */
    u16 unk2E;                    /* 0x2E */
} D_8007768C_Node;

// TRIG chunk header; its spawn points follow it and `unk4` points to the
// first (CddChunkHandle).
typedef struct {
    s32 unk0;               /* 0x00 */
    D_8007768C_Node* unk4;  /* 0x04 */
    u8 pad8[0x8];           /* 0x08 */
    D_8007768C_Node* unk10; /* 0x10 */
    u8 pad14[0x4];          /* 0x14 */
} D_8007768C_List;

// One axis (x, y, z) of EntityProps.velocity. PhysicsVelocityFree and
// PhysicsVelocityPath step `speed` toward `targetSpeed`, clamp it to
// +-`maxSpeed`, add `unkC` and leave `speed + unk10` in `unk14`;
// EntityPropsTick writes the oscillation into `oscOffset`, and
// EntityApplyMotion adds last frame's (`unk1C`) to the position it gives the
// object.
typedef struct {
    s32 speed;       /* 0x00 */
    s32 targetSpeed; /* 0x04 */
    s32 maxSpeed;    /* 0x08 */
    s32 unkC;        /* 0x0C */
    s32 unk10;       /* 0x10 */
    s32 unk14;       /* 0x14 */
    s32 oscOffset;   /* 0x18 */
    s32 unk1C;       /* 0x1C */
} VelocityAxis;

// Record func_8001938C fills through its second argument (func_800351D4
// copies it to EntityData + 0x2A0).
typedef struct {
    u16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s32 unk8; /* 0x08 */
} func_8001938C_Out;

// One of the three rotation axes at EntityData + 0x24E (x, y, z; selected by
// the masks 1, 2 and 4 in func_80033C3C): a 12-bit angle. EntityPropsInit
// initializes them with RotAxisInit; EntityPropsTick passes each to
// RotAxisStep, which reads every member with `lh` but `flags` (`lhu`).
typedef struct {
    u16 flags;    /* 0x00 */
    s16 angle;    /* 0x02 */
    s16 target;   /* 0x04 */
    s16 speed;    /* 0x06 */
    s16 accel;    /* 0x08 */
    s16 maxSpeed; /* 0x0A */
    s16 damping;  /* 0x0C */
} RotAxis;

// EntityProps.flags bits. CollisionAddModelBoxes gives the entity its
// animation frame's points with PROPS_POINTS and boxes with PROPS_COLLIDABLE;
// with PROPS_ON_PATH it moves along its path (EntityUpdateVelocity), and
// EntityApplyDamage leaves the hit points of a PROPS_INVULNERABLE one alone.
// PROPS_HELD marks the actor the Rig holds (with ENTITY_HELD). Each tick sets
// the contacts: EntityMoveOnPath PROPS_ON_GROUND on the path's ground and
// PROPS_CEILING against its ceiling; then, in the collision pass,
// EntitySolidCollide (and native NativeTiltOnContact) PROPS_ON_SOLID on the
// entity on top of a solid and, on both entities of the pair, the
// PROPS_CONTACT_* of the side the other one is on (behind and ahead along the
// path). EntityApplyMotion clears the PROPS_CONTACT_* of the tick before.
#define PROPS_HELD 0x4
#define PROPS_POINTS 0x8
#define PROPS_COLLIDABLE 0x40
#define PROPS_ON_PATH 0x80
#define PROPS_INVULNERABLE 0x2000
#define PROPS_ON_GROUND 0x40000
#define PROPS_ON_SOLID 0x80000
#define PROPS_CEILING 0x200000
#define PROPS_CONTACT_BEHIND 0x400000
#define PROPS_CONTACT_AHEAD 0x800000
#define PROPS_CONTACT_ABOVE 0x1000000
#define PROPS_CONTACT_BELOW 0x2000000

// EntityProps.grabFlags bits, from the VCIB record: how the Rig's beam treats
// the entity (Wild 9 Recomp's wild9_beam_color_plugin.c: W9_GRABBED_SWING).
// The beam's point stops at a GRAB_STOPS_BEAM entity. The beam does not grab
// a GRAB_IMMUNE entity and drops a held one that becomes it; Wex hangs from a
// GRAB_SWING one (RigSwingCableUpdate). Bits 1, 2 and 0x20 are unnamed:
// RigCarrySpring swings no entity with 2, nor one with 1 unless the beam is
// red, and RigBeamStateUpdate reads 0x20 too.
#define GRAB_IMMUNE 0x4
#define GRAB_STOPS_BEAM 0x8
#define GRAB_SWING 0x10

// The props block at EntityData + 0x190, 0x13C bytes (up to
// EntityData.pathState): ActorCreate passes its address to
// EntityInitFromVcib, which copies the VCIB record into it and has
// EntityPropsInit initialize the rest. `prevFlags` is `flags` as
// EntityPropsTick found it, before this tick's moves and collisions; the
// scripts run before it, so they see the last tick's contacts in `flags` and
// those of the tick before in `prevFlags`. `flags` 0x80 puts the
// entity on a path (EntityUpdateVelocity). `scale` is the record's (0x100 is
// 1.0);
// EntityPropsTick eases each `axisScale` toward its `axisScaleTarget` by
// `axisScaleStep` and drives each axis' oscillation
// (`oscPhase` advances by `oscStep`, `oscAmplitude` its size). Bit n of
// `ignoreLists` keeps the collision pass from testing the entity against list
// n of g_EntityLists. `attack` is the damage that script op 0x77
// (func_80039B80) deals to its target when this entity is the source.
typedef struct {
    s32 flags;                /* 0x000 */
    s32 prevFlags;            /* 0x004 */
    s32 unk8;                 /* 0x008 */
    s16 unkC;                 /* 0x00C */
    s16 unkE;                 /* 0x00E */
    s32 unk10;                /* 0x010 */
    s32 unk14;                /* 0x014 */
    s32 unk18;                /* 0x018 */
    s32 unk1C;                /* 0x01C */
    s32 unk20;                /* 0x020 */
    s32 unk24;                /* 0x024 */
    s16 targetPeriod;         /* 0x028 */
    s16 targetTimer;          /* 0x02A */
    s16 unk2C;                /* 0x02C */
    s16 gravityScale;         /* 0x02E */
    s16 unk30;                /* 0x030 */
    s16 hitPoints;            /* 0x032 */
    s16 attack;               /* 0x034 */
    s16 height;               /* 0x036 */
    s16 unk38;                /* 0x038 */
    u16 grabFlags;            /* 0x03A */
    s16 unk3C;                /* 0x03C */
    s16 ignoreLists;          /* 0x03E */
    u16 unk40;                /* 0x040 */
    s16 unk42;                /* 0x042 */
    u8 unk44;                 /* 0x044 */
    s8 unk45;                 /* 0x045 */
    s16 unk46;                /* 0x046 */
    s16 width;                /* 0x048 */
    u8 pad4A[0x2];            /* 0x04A */
    VelocityAxis velocity[3]; /* 0x04C */
    s32 unkAC;                /* 0x0AC */
    s16 unkB0;                /* 0x0B0 */
    s16 unkB2;                /* 0x0B2 */
    s16 unkB4;                /* 0x0B4 */
    s16 unkB6;                /* 0x0B6 */
    s16 unkB8;                /* 0x0B8 */
    s16 unkBA;                /* 0x0BA */
    s16 unkBC;                /* 0x0BC */
    RotAxis rot[3];           /* 0x0BE */
    s16 scale;                /* 0x0E8 */
    s16 axisScale[3];         /* 0x0EA */
    s16 axisScaleTarget[3];   /* 0x0F0 */
    s16 axisScaleStep[3];     /* 0x0F6 */
    s16 oscAmplitude[3];      /* 0x0FC */
    s16 oscStep[3];           /* 0x102 */
    s16 oscPhase[3];          /* 0x108 */
    s16 slope;                /* 0x10E */
    func_8001938C_Out unk110; /* 0x110 */
    s32 unk11C;               /* 0x11C */
    struct Entity* unk120;    /* 0x120 */
    s32 unk124;               /* 0x124 */
    s32 unk128;               /* 0x128 */
    s32 unk12C;               /* 0x12C */
    s32 unk130;               /* 0x130 */
    s32 unk134;               /* 0x134 */
    u16 shadowWidth;          /* 0x138 */
    u16 shadowLength;         /* 0x13A */
} EntityProps;

// Variable length list at CameraKey.unk14 (CddChunkHandle relocates
// it from g_CameraModelLists): `count`, then that many indexes into
// g_WorldInstances, the world instances WorldRenderPathModels draws for that
// key.
typedef struct {
    s16 count;    /* 0x00 */
    u16 index[1]; /* 0x02 */
} CameraModelList;

// Animation tables read by CameraPathUpdate.
typedef struct {
    s16 unk0;                /* 0x00 */
    s16 unk2;                /* 0x02 */
    s16 unk4;                /* 0x04 */
    s16 unk6;                /* 0x06 */
    s16 unk8;                /* 0x08 */
    s16 unkA;                /* 0x0A */
    s16 unkC;                /* 0x0C */
    s16 rotX;                /* 0x0E */
    s16 rotY;                /* 0x10 */
    s16 unk12;               /* 0x12 */
    CameraModelList* models; /* 0x14 */
} CameraKey;

typedef struct {
    u8 unk0;           /* 0x00 */
    u8 surface;        /* 0x01 */
    u8 flags[2];       /* 0x02 */
    u16 steps;         /* 0x04 */
    u16 unk6;          /* 0x06 */
    s16 angle;         /* 0x08 */
    s16 slope;         /* 0x0A */
    s16 ceilingHeight; /* 0x0C */
    u8 link;           /* 0x0E */
    u8 unkF;           /* 0x0F */
    s32 x;             /* 0x10 */
    s32 y;             /* 0x14 */
    s32 z;             /* 0x18 */
    s32 distance;      /* 0x1C */
} PathPoint;

typedef struct {
    u16 pointCount;        /* 0x00 */
    u16 id;                /* 0x02 */
    PathPoint* points;     /* 0x04 */
    PathLink* links;       /* 0x08 */
    CameraKey* cameraKeys; /* 0x0C */
} PathHeader;

// Block at EntityData + 0x2CC, 0x40 bytes: PathStateCopy copies it,
// PathMove works on a copy, D_8007748C points to the player's.
typedef struct {
    PathHeader* paths;  /* 0x00 */
    PathHeader* path;   /* 0x04 */
    HalfwordPair flags; /* 0x08 */
    s16 pathIndex;      /* 0x0C */
    s16 point;          /* 0x0E */
    s16 step;           /* 0x10 */
    u8 pad12[0x2];      /* 0x12 */
    s32 pathX;          /* 0x14 */
    s32 groundY;        /* 0x18 */
    s32 pathZ;          /* 0x1C */
    s32 x;              /* 0x20 */
    s32 y;              /* 0x24 */
    s32 z;              /* 0x28 */
    s32 ceilingY;       /* 0x2C */
    s32 distance;       /* 0x30 */
    s16 angle;          /* 0x34 */
    s16 slope;          /* 0x36 */
    u8 pad38[0x1];      /* 0x38 */
    u8 surface;         /* 0x39 */
    u8 pathFlags[2];    /* 0x3A */
    s16 height;         /* 0x3C */
    s16 unk3E;          /* 0x3E */
} PathState;

// Pose CameraPathUpdate writes, 0x40 bytes (D_8007F6B0).
typedef struct {
    s32 flags;     /* 0x00 */
    s32 unk4;      /* 0x04 */
    s32 unk8;      /* 0x08 */
    s32 unkC;      /* 0x0C */
    s32 unk10;     /* 0x10 */
    s32 unk14;     /* 0x14 */
    s32 unk18;     /* 0x18 */
    s16 rotX;      /* 0x1C */
    s16 rotY;      /* 0x1E */
    u16 unk20;     /* 0x20 */
    u8 pad22[0x2]; /* 0x22 */
    s32 unk24;     /* 0x24 */
    s32 unk28;     /* 0x28 */
    s32 unk2C;     /* 0x2C */
    s32 unk30;     /* 0x30 */
    s32 unk34;     /* 0x34 */
    s32 unk38;     /* 0x38 */
    s32 pathAngle; /* 0x3C */
} CameraPose;

// Axis aligned box in world space (20.12). Boxes that only touch overlap
// (AabbOverlap).
typedef struct {
    s32 min[3]; /* 0x00 */
    s32 max[3]; /* 0x0C */
} Aabb;

// CollisionBoxAdd and CollisionAddModelBoxes take these from
// g_CollisionBoxPool and link them through `next` into
// EntityData.boxLists[type].
typedef struct CollisionBox {
    struct CollisionBox* next; /* 0x00 */
    u8 type;                   /* 0x04 */
    u8 unk5;                   /* 0x05 */
    u8 unk6;                   /* 0x06 */
    u8 unk7;                   /* 0x07 */
    Aabb bounds;               /* 0x08 */
} CollisionBox;

// CollisionBox.type, and the event CollisionTestEntityPair fires on an entity
// whose box of that type met another's. CollisionPass tests attack boxes
// against touch zones and hurtboxes, and touch zones against bodies; a body is
// not in a list but built from props.width and height. The names follow
// Wild 9 Recomp's wild9_collision_boxes_plugin.c.
#define BOX_ATTACK 1
#define BOX_TOUCH 2
#define BOX_HURT 3
#define BOX_BODY 6

// A point of the entity's animation frame in world space (20.12), 0x10
// bytes: CollisionAddModelBoxes fills EntityData.points from the frame's
// KxpsPoint records, and EntityData.boxCounts[5] counts them.
typedef struct {
    u8 id;        /* 0x00 */
    u8 pad1[0x3]; /* 0x01 */
    s32 pos[3];   /* 0x04 */
} EntityPoint;

// 0x80 byte point of BeamTrail. func_8004C4DC copies Wex's path state into
// `unk40` (PathStateCopy) and steps it (PathMove).
typedef struct {
    s32 unk0;        /* 0x00 */
    s32 unk4[3];     /* 0x04 */
    s32 unk10[3];    /* 0x10 */
    s32 unk1C[3];    /* 0x1C */
    u8 pad28[0x8];   /* 0x28 */
    s32 unk30;       /* 0x30 */
    s32 unk34;       /* 0x34 */
    u8 pad38[0x4];   /* 0x38 */
    s32 unk3C;       /* 0x3C */
    PathState unk40; /* 0x40 */
} BeamTrailPoint;

// The Rig beam's trail (EntityData.beamTrail), 0x101C bytes, which
// func_8004C464 allocates, func_8004C4DC steps and func_8004C8F0 draws: a
// ring of up to 31 points from `first`, textured with sprite slot
// `spriteSlot` (0x1E, 0x2E for the red beam, 0x3A while Wex swings). `origin`
// is where it starts (20.12): RigBeamStateUpdate copies the holder's frame
// point into it (func_8004C464 seeds it with pos >> 12). RigCarrySpring puts
// the held actor's speeds and path angle in heldSpeed to heldAngle (0x7FFF
// none), which carry the trail's free points (flag 2) along.
typedef struct {
    s8 first;                  /* 0x00 */
    s8 count;                  /* 0x01 */
    s16 spriteSlot;            /* 0x02 */
    s32 origin[3];             /* 0x04 */
    s32 heldSpeed;             /* 0x10 */
    s32 heldSpeedY;            /* 0x14 */
    s32 heldAngle;             /* 0x18 */
    BeamTrailPoint points[32]; /* 0x1C */
} BeamTrail;

// Receive buffer of one pad port as PadInitDirect fills it (two of 0x24
// bytes, indexed by port in func_8001DF7C): `unk0` the status (0 ok, 0xFF
// none), `unk1` the terminal type (0x41 digital, 0x73 analog), `unk2` the
// buttons (byte swapped, active low), `unk4`..`unk7` the analog sticks.
typedef struct {
    u8 unk0;       /* 0x00 */
    u8 unk1;       /* 0x01 */
    u16 unk2;      /* 0x02 */
    u8 unk4;       /* 0x04 */
    u8 unk5;       /* 0x05 */
    u8 unk6;       /* 0x06 */
    u8 unk7;       /* 0x07 */
    u8 pad8[0x1C]; /* 0x08 */
} D_8007C230_Pad;

// Pad recording of D_80077B84, indexed by D_800777D8: func_8001DCE8 stores
// the frame (`unk0`, g_LogicFrameCount - D_800779DC) and the raw buttons
// (`unk4`) each time they change, and replays them.
typedef struct {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
} D_80077B84_Entry;

// 16 byte pad state of D_8007C788 (func_8001DF7C fills one per port).
typedef struct {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
    s16 unkE; /* 0x0E */
} D_8007C788_Pad;

// Block at EntityData + 0x3B4, 0x1C bytes: PathStateMeasure compares two
// animation states and writes `unk10`..`unk18`, returning `unk10`.
typedef struct {
    struct Entity* entity; /* 0x00 */
    struct Entity* unk4;   /* 0x04 */
    s32 generation;        /* 0x08 */
    s32 unkC;              /* 0x0C */
    s32 distance;          /* 0x10 */
    s32 heightDiff;        /* 0x14 */
    s32 side;              /* 0x18 */
} EntityTarget;

// Data block of the objects ActorCreate builds, 0x404 bytes (EntityPoolInit
// gives each node of the pool one). `generation` tells this use of the block
// from the earlier ones a saved EntityTarget may point to (0 while free);
// `list` is its list in g_EntityLists and `classId` and `variant` the class
// and VCIB record it was created from; `flags` are the ENTITY_* bits below.
// func_8004B070 runs its three scripts, `mainThread` first (ActorCreate starts
// it at the record's scriptEntry; EntityFireEvent runs the event scripts on
// its registers), and then the list at `unk15C` (func_8004AF38 adds to it,
// func_8004AFA8 removes). EntityFindNearestInList skips the entities of class
// `ignoreClass` (0xFFFF, none, from ActorCreate; scripts write it as object
// variable 0x7A). The use of `unk160` depends on the class
// ([0] is an index into g_Weapons or D_8007BD18); LevelLoad clears Wex's 12
// words. The Rig's grabber keeps its swing in [0] to [4] (RigCarrySpring;
// Wild 9 Recomp's wild9_riglock_plugin.c, W9_RIG_SWING to
// W9_RIG_SWING_TARGET): [0] the angle the held actor turns around the beam's
// origin this frame, [1] the actor's angle from that origin, [2] the most [0]
// is steered to, [3] the most [0] changes in a frame, [4] the aim; the
// grabber sets its holder's (Wex's) [8].
// EntityAnimTick plays `clip`, one of the class's `clips`: `animTime` is the
// next tick's position in frames (24.8), `animCurTime` the one shown and
// `animSpeed` the step per tick (0x100 is one frame). `animFlags` are the
// ANIM_* of anim.h; bit n of `lockedParts` skips the rotation of part n.
// `boxLists[type]` links `boxCounts[type]` collision boxes; `boxCounts[5]`
// counts `points`. When a box of the entity meets another entity's in the
// collision pass, `contactBox` is that box and `contact` the other entity; a
// BOX_BODY box is on CollisionTestEntityPair's stack, valid only during the
// event.
typedef struct {
    s32 generation;                 /* 0x000 */
    HalfwordPair flags;             /* 0x004 */
    u8 list;                        /* 0x008 */
    u8 variant;                     /* 0x009 */
    u16 classId;                    /* 0x00A */
    u8 unkC;                        /* 0x00C */
    u8 padD[0x1];                   /* 0x00D */
    u16 ignoreClass;                /* 0x00E */
    KxpsClip** clips;               /* 0x010 */
    KxpsClip* clip;                 /* 0x014 */
    KxpsFrame* animFrame;           /* 0x018 */
    u8 animFlags;                   /* 0x01C */
    u8 clipCount;                   /* 0x01D */
    u8 pad1E[0x2];                  /* 0x01E */
    s32 lockedParts;                /* 0x020 */
    s32 animTime;                   /* 0x024 */
    s32 animCurTime;                /* 0x028 */
    s32 animSpeed;                  /* 0x02C */
    ScriptCtx unk30;                /* 0x030 */
    ScriptCtx unk94;                /* 0x094 */
    ScriptCtx mainThread;           /* 0x0F8 */
    ScriptCtx* unk15C;              /* 0x15C */
    s32 unk160[12];                 /* 0x160 */
    EntityProps props;              /* 0x190 */
    PathState pathState;            /* 0x2CC */
    s8 boxCounts[8];                /* 0x30C */
    CollisionBox* boxLists[8];      /* 0x314 */
    EntityPoint points[8];          /* 0x334 */
    EntityTarget target;            /* 0x3B4 */
    struct Entity* parent;          /* 0x3D0 */
    struct Entity* held;            /* 0x3D4 */
    struct Entity* contact;         /* 0x3D8 */
    CollisionBox* contactBox;       /* 0x3DC */
    D_8007768C_Node* unk3E0;        /* 0x3E0 */
    BeamTrail* beamTrail;           /* 0x3E4 */
    s16 unk3E8;                     /* 0x3E8 */
    s16 unk3EA;                     /* 0x3EA */
    s16 unk3EC;                     /* 0x3EC */
    s16 unk3EE;                     /* 0x3EE */
    TexAnim* texAnims;              /* 0x3F0 */
    s32 texAnimCount;               /* 0x3F4 */
    s16 unk3F8;                     /* 0x3F8 */
    s16 unk3FA;                     /* 0x3FA */
    s32 unk3FC;                     /* 0x3FC */
    void (*unk400)(struct Entity*); /* 0x400 */
} EntityData;

// EntityData.flags.half[0] bits. EntityApplyDamage sets ENTITY_DEAD when an
// entity other than Wex runs out of hit points; the script runner
// (func_8004B0F4) then fires ENTITY_EVENT_DEATH on it every frame, and
// EntityFireEvent runs that script once, setting ENTITY_DEATH_FIRED.
// ENTITY_REMOVE asks for the entity to go: the script runner skips its
// scripts and EntityListsDraw frees it. An entity the trigger spawner
// (func_8004BB54) created has 0x80 set, and the spawner frees it instead,
// after firing ENTITY_EVENT_REMOVE. ENTITY_NEW is set by ActorCreate and
// cleared by the script runner the first time it reaches the entity. Until
// then its target is not measured, the handlers of its frame points do not
// run, its scripts add no boxes, and CollisionTestLists skips it as the first
// entity of a pair (see its @bug). ENTITY_HELD marks the actor the Rig holds
// (with PROPS_HELD).
#define ENTITY_DEAD 0x1
#define ENTITY_DEATH_FIRED 0x8
#define ENTITY_REMOVE 0x10
#define ENTITY_HELD 0x40
#define ENTITY_NEW 0x200

// A block, not a do-while (0), which changes func_80043764's code.
#define ENTITY_SET_UNKB8(data, n)                                              \
    {                                                                          \
        (data)->props.unkB8 = (n);                                             \
        (data)->props.unkBA = (n);                                             \
        (data)->props.unkBC = (n);                                             \
        (data)->animFlags &= 0x7F;                                             \
        (data)->animTime = 0;                                                  \
    }

// Record func_80045DF0 returns, kept per slot in D_80077834 (func_80048D84).
typedef struct {
    s16 unk0;  /* 0x00 */
    s16 unk2;  /* 0x02 */
    s16 unk4;  /* 0x04 */
    s16 unk6;  /* 0x06 */
    s16 unk8;  /* 0x08 */
    s16 unkA;  /* 0x0A */
    s16 unkC;  /* 0x0C */
    s16 unkE;  /* 0x0E */
    s16 unk10; /* 0x10 */
    s16 unk12; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    s16 unk18; /* 0x18 */
    s16 unk1A; /* 0x1A */
} func_80045DF0_Rec;

// D_8007C828 and D_8007F630, 0x80 bytes each: func_80046ABC and
// func_80048D84 use the same members of both.
typedef struct {
    s32 unk0;          /* 0x00 */
    s32 unk4;          /* 0x04 */
    s32 unk8;          /* 0x08 */
    u8 padC[0x4];      /* 0x0C */
    s32 unk10;         /* 0x10 */
    s32 unk14;         /* 0x14 */
    s32 unk18;         /* 0x18 */
    u8 pad1C[0x4];     /* 0x1C */
    EntityData* unk20; /* 0x20 */
    s32 unk24;         /* 0x24 */
    s32 unk28;         /* 0x28 */
    s32 unk2C;         /* 0x2C */
    s32 unk30;         /* 0x30 */
    s32 unk34;         /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C */
    s32 unk40;         /* 0x40 */
    s32 unk44;         /* 0x44 */
    s32 unk48;         /* 0x48 */
    s32 unk4C;         /* 0x4C */
    s32 unk50;         /* 0x50 */
    s32 unk54;         /* 0x54 */
    s32 unk58;         /* 0x58 */
    s32 unk5C;         /* 0x5C */
    s32 unk60;         /* 0x60 */
    s32 unk64;         /* 0x64 */
    s32 unk68;         /* 0x68 */
    s32 unk6C;         /* 0x6C */
    s32 unk70;         /* 0x70 */
    s32 unk74;         /* 0x74 */
    s32 unk78;         /* 0x78 */
    s32 unk7C;         /* 0x7C */
} D_8007C828_Type;

// One of the three background layers at D_8007B350.vars.bgLayers that
// BgLayersDraw scrolls and draws by `type` (1 to 6, 0 none), from the sprite
// sheet g_SpriteTable[sheetIndex]. `flags`: 0x1 flashes all three layers
// (LayerFlashTick), 0x4 keeps the layer from scrolling with the camera, 0x8
// scrolls it with the frame count, 0x10 bobs it, 0x20 moves it by a sine of
// the camera's unk4, 0x40 changes how TiledLayerDraw fills the screen
// vertically. `unkC` and `unk10` depend on the type: the wrap width of
// StripLayerDraw (StripLayerInit defaults them to the screen's size), the
// split row and the dim flag of ReflectLayerDraw.
typedef struct {
    s32 sheetIndex; /* 0x00 */
    s32 type;       /* 0x04 */
    s32 flags;      /* 0x08 */
    s32 unkC;       /* 0x0C */
    s32 unk10;      /* 0x10 */
    s32 scrollX;    /* 0x14 */
    s32 scrollY;    /* 0x18 */
    s32 originX;    /* 0x1C */
    s32 originY;    /* 0x20 */
    s32 brightness; /* 0x24 */
    u8 pad28[0x4];  /* 0x28 */
} BgLayer;

// Game state block, 0x578 bytes (g_TextStrings follows it). func_800550DC
// clears its first 50 words (up to `unkC8`), func_80055100 the 250 words from
// `unkC8` on and func_80055138 the 50 words from `unk4B0` on. The scripts
// read and write it as words (op 0x59). `difficulty` is word 9: the code only
// tests it against DIFFICULTY_EASY, and per Ghidra the options menu's script
// stores 0 or 1 (hard) in it.
typedef struct {
    s32 unk0;              /* 0x000 */
    s32 nextLevel;         /* 0x004 */
    s32 unk8;              /* 0x008 */
    s32 unkC;              /* 0x00C */
    s32 unk10;             /* 0x010 */
    s32 musicVolume;       /* 0x014 */
    s32 unk18;             /* 0x018 */
    u8 pad1C[0x8];         /* 0x01C */
    s32 difficulty;        /* 0x024 */
    s32 unk28;             /* 0x028 */
    s32 unk2C;             /* 0x02C */
    s32 unk30;             /* 0x030 */
    s32 prevLevel;         /* 0x034 */
    u8 pad38[0x4];         /* 0x038 */
    s32 unk3C;             /* 0x03C */
    s32 unk40;             /* 0x040 */
    s32 unk44;             /* 0x044 */
    s32 unk48;             /* 0x048 */
    u8 pad4C[0x4];         /* 0x04C */
    s32 unk50;             /* 0x050 */
    s32 unk54;             /* 0x054 */
    s32 unk58;             /* 0x058 */
    s32 unk5C;             /* 0x05C */
    s32 unk60;             /* 0x060 */
    s32 language;          /* 0x064 */
    u8 pad68[0x60];        /* 0x068 */
    s32 unkC8;             /* 0x0C8 */
    u8 padCC[0x18];        /* 0x0CC */
    s32 weapon;            /* 0x0E4 */
    struct Entity* unkE8;  /* 0x0E8 */
    s32 rigCableDist;      /* 0x0EC */
    s32 unkF0;             /* 0x0F0 */
    s32 unkF4;             /* 0x0F4 */
    s32 unkF8;             /* 0x0F8 */
    s32 unkFC;             /* 0x0FC */
    s32 unk100;            /* 0x100 */
    s32 unk104;            /* 0x104 */
    struct Entity* unk108; /* 0x108 */
    s32 unk10C;            /* 0x10C */
    s32 unk110;            /* 0x110 */
    s32 unk114;            /* 0x114 */
    u8 pad118[0x14];       /* 0x118 */
    s32 unk12C;            /* 0x12C */
    s32 unk130;            /* 0x130 */
    u8 pad134[0x1AC];      /* 0x134 */
    s32 unk2E0;            /* 0x2E0 */
    s32 unk2E4;            /* 0x2E4 */
    s32 rigRedBeam;        /* 0x2E8 */
    u8 pad2EC[0x4];        /* 0x2EC */
    s32 unk2F0;            /* 0x2F0 */
    u8 pad2F4[0x4];        /* 0x2F4 */
    s32 unk2F8;            /* 0x2F8 */
    s32 unk2FC;            /* 0x2FC */
    s32 unk300;            /* 0x300 */
    s32 unk304;            /* 0x304 */
    s32 unk308;            /* 0x308 */
    s32 unk30C;            /* 0x30C */
    s32 unk310;            /* 0x310 */
    u8 pad314[0x8];        /* 0x314 */
    s32 unk31C;            /* 0x31C */
    s32 unk320;            /* 0x320 */
    s32 unk324;            /* 0x324 */
    s32 unk328;            /* 0x328 */
    s32 unk32C;            /* 0x32C */
    u8 pad330[0x4];        /* 0x330 */
    BgLayer bgLayers[3];   /* 0x334 */
    s32 unk3B8;            /* 0x3B8 */
    u8 pad3BC[0x4];        /* 0x3BC */
    s32 unk3C0;            /* 0x3C0 */
    u8 pad3C4[0x10];       /* 0x3C4 */
    s32 unk3D4;            /* 0x3D4 */
    s32 unk3D8;            /* 0x3D8 */
    s32 unk3DC;            /* 0x3DC */
    s32 unk3E0;            /* 0x3E0 */
    s32 unk3E4;            /* 0x3E4 */
    s32 unk3E8;            /* 0x3E8 */
    s32 unk3EC;            /* 0x3EC */
    s32 unk3F0;            /* 0x3F0 */
    u8 pad3F4[0x4];        /* 0x3F4 */
    s32 unk3F8;            /* 0x3F8 */
    s32 unk3FC;            /* 0x3FC */
    u8 pad400[0xB0];       /* 0x400 */
    s32 unk4B0;            /* 0x4B0 */
    u8 pad4B4[0x2C];       /* 0x4B4 */
    s32 rigSparkTimer;     /* 0x4E0 */
    s32 unk4E4;            /* 0x4E4 */
    s32 unk4E8;            /* 0x4E8 */
    u8 pad4EC[0x8];        /* 0x4EC */
    s32 warpId;            /* 0x4F4 */
    s32 firedWeapon;       /* 0x4F8 */
    u8 pad4FC[0x7C];       /* 0x4FC */
} D_8007B350_Type;

// D_8007B350.vars.difficulty on easy (Ghidra's Wild9Difficulty EASY): the
// player, Wex, takes half damage (EntityApplyDamage).
#define DIFFICULTY_EASY 0

// func_80037E70 and func_80037F9C index it as words. Their bound check
// (`sltiu 0x15F`) lets index 0x15E through, one word past the 0x578 bytes
// that func_80055138 and g_TextStrings delimit.
typedef union {
    D_8007B350_Type vars; /* 0x000 */
    s32 words[0x15E];     /* 0x000 */
} D_8007B350_Union;

// Projection result: depth (MAC3) and screen position (SXY2). One struct, as
// the ROM keeps both in a single 8 byte stack slot.
typedef struct {
    s32 z; /* 0x00 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
} func_8004BB54_Screen;

typedef struct {
    s16 vx; /* 0x00 */
    s16 vy; /* 0x02 */
    s16 vz; /* 0x04 */
} func_80051194_Vel;

// Trail drawn by func_80051194 relative to `pos`: each frame `vel` steps
// toward `tgt - pts` by at most `unk0` and is added to `pts`. When `timer`
// reaches 0 it is reloaded from `reload` and `pos` moves to the start point.
typedef struct {
    s16 unk0;                  /* 0x00 */
    s16 pad2;                  /* 0x02 */
    s16 timer;                 /* 0x04 */
    s16 reload;                /* 0x06 */
    s32 pos[3];                /* 0x08 */
    SVECTOR pts[17];           /* 0x14 */
    SVECTOR tgt[17];           /* 0x9C */
    func_80051194_Vel vel[17]; /* 0x124 */
} func_80051194_Obj;

// Third argument of func_80050B18, 0xC bytes (D_80073E0C, D_80073E18):
// `unk8` is the slot of g_SpriteTable it reads.
typedef struct {
    u16 unk0;     /* 0x00 */
    u16 unk2;     /* 0x02 */
    s32 unk4;     /* 0x04 */
    u16 unk8;     /* 0x08 */
    u8 padA[0x2]; /* 0x0A */
} func_80050B18_Arg;

typedef struct {
    u16 unk0;        /* 0x00 */
    u16 unk2;        /* 0x02 */
    u32 unk4;        /* 0x04 */
    u16 unk8;        /* 0x08 */
    u16 unkA;        /* 0x0A */
    u16 unkC;        /* 0x0C */
    u16 unkE;        /* 0x0E */
    u16 unk10;       /* 0x10 */
    u16 unk12;       /* 0x12 */
    u16 unk14;       /* 0x14 */
    u8 unk16;        /* 0x16 */
    u8 unk17;        /* 0x17 */
    u16 unk18;       /* 0x18 */
    u16 unk1A;       /* 0x1A */
    char name[0x14]; /* 0x1C */
} func_80050024_Sound;

// Sound bank D_800776AC (bank 0) and D_800776B0 (bank 0x8000) point to:
// func_8004F03C indexes its records by their first byte in D_800776B4 or
// D_800776B8 (`unk0` entries), and func_8004F260 uploads `unk8` bytes of
// samples to SPU RAM and moves each record's `unk4` past them.
typedef struct {
    s32 unk0;                    /* 0x00 */
    s32 unk4;                    /* 0x04 */
    u32 unk8;                    /* 0x08 */
    func_80050024_Sound unkC[1]; /* 0x0C */
} D_800776AC_Bank;

// Voice slot of D_80078090, one per SPU voice: func_80050024 keeps the
// volumes it sets in `volL` and `volR`, and func_8004EF08 sets them again.
typedef struct {
    s32 unk0;  /* 0x00 */
    s32 unk4;  /* 0x04 */
    s32 unk8;  /* 0x08 */
    s32 unkC;  /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 volL;  /* 0x14 */
    s32 volR;  /* 0x18 */
    s32 unk1C; /* 0x1C */
    s32 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
} func_80050024_Voice;

// Movie table entry of D_80074078 (0x28 bytes, func_80056C38 takes an index
// below 8): `name` is copied for CdSearchFile, `mode` passed to DecDCTin.
typedef struct {
    char* name; /* 0x00 */
    s32 mode;   /* 0x04 */
    s32 unk8;   /* 0x08 */
    s32 unkC;   /* 0x0C */
    u32 unk10;  /* 0x10 */
    s32 unk14;  /* 0x14 */
    s32 unk18;  /* 0x18 */
    s32 unk1C;  /* 0x1C */
    s32 unk20;  /* 0x20 */
    s32 unk24;  /* 0x24 */
} D_80074078_Entry;

// Movie player state, 0x68 bytes, allocated by func_80056C38 into
// D_80077AA0. The first 0x38 bytes are the DECENV of Sony's movie samples
// (the buffers go to DecDCTvlc2, DecDCTout and LoadImage as theirs do).
typedef struct {
    u32* vlcbuf[2]; /* 0x00 */
    s32 vlcid;      /* 0x08 */
    u32* imgbuf[2]; /* 0x0C */
    s32 imgid;      /* 0x14 */
    RECT rect[2];   /* 0x18 */
    s32 rectid;     /* 0x28 */
    RECT slice;     /* 0x2C */
    s32 isdone;     /* 0x34 */
    s32 unk38;      /* 0x38 */
    u32* unk3C;     /* 0x3C StSetRing buffer */
    u16* unk40;     /* 0x40 DecDCTvlcBuild table */
    s32 unk44;      /* 0x44 */
    s32 unk48;      /* 0x48 */
    DISPENV disp;   /* 0x4C */
    s32 unk60;      /* 0x60 */
    s32 unk64;      /* 0x64 */
} D_80077AA0_Movie;

// Game title of the memory card header, "Wild 9" in full-width Shift-JIS (14
// bytes at D_80074068). Halfword aligned: func_80055F24 copies it with lwl/lwr
// and a final lh/sh. D_80074068 itself is word aligned (its extern says so):
// the inlined memcpy of func_80055724 reads it with lw.
typedef struct {
    u16 chars[7]; /* 0x00 */
} D_80074068_Title;

// First 0x80 bytes of a memory card save as func_80055F24 builds it (the
// PS1 memory card file header: "SC" magic, icon type 0x11, block count,
// Shift-JIS title, 16 colour icon CLUT at 0x60).
typedef struct {
    char magic[2];          /* 0x00 */
    u8 type;                /* 0x02 */
    u8 blocks;              /* 0x03 */
    D_80074068_Title title; /* 0x04 */
    u8 pad12[0x4E];         /* 0x12 */
    u16 clut[16];           /* 0x60 */
} D_8007D1C0_Header;

// 0x1C-byte entry of D_8007D248 (three of them, stepped by func_80052000):
// `unkC` moves by `unk14` each frame and wraps back to the right when x
// passes -0xC8000. func_80051A28 reads `unk4`, `unkC >> 12` and `unk0/unk2`
// as pairs of words.
typedef struct {
    s16 unk0;     /* 0x00 */
    s16 unk2;     /* 0x02 */
    s32 unk4[2];  /* 0x04 */
    s32 unkC[2];  /* 0x0C */
    s32 unk14[2]; /* 0x14 */
} D_8007D248_Entry;

// Gauge stepped by func_800539C0 (D_8007BF50, D_8007C218, D_8007F618; each
// has 0x18 bytes in the map): `unk4` (8.8 fixed point) chases `unk8` with the
// damped speed `unkC`, `unk0` is the shown value (0..999, wobbling with
// `unk10` while the target is not 0). func_80052ED4 draws `unk0`.
typedef struct {
    s32 unk0;  /* 0x00 */
    s32 unk4;  /* 0x04 */
    s32 unk8;  /* 0x08 */
    s32 unkC;  /* 0x0C */
    s32 unk10; /* 0x10 */
} func_800539C0_Gauge;

// HUD counters at D_8007B2F0, 0x5C bytes (func_800521DC clears them).
// `unk0` and `unk4` chase two values by 20 per frame (func_80053C40); the two
// gauges are stepped by func_800539C0; `unk30`, `unk3C` and `unk48` are
// decimal digit triples filled by func_800538C8 and drawn by func_8005231C;
// func_80053B28 steps `unk54` by 0x100 toward `unk58`.
typedef struct {
    s32 unk0;                  /* 0x00 */
    s32 unk4;                  /* 0x04 */
    func_800539C0_Gauge unk8;  /* 0x08 */
    func_800539C0_Gauge unk1C; /* 0x1C */
    s32 unk30[3];              /* 0x30 */
    s32 unk3C[3];              /* 0x3C */
    s32 unk48[3];              /* 0x48 */
    s32 unk54;                 /* 0x54 */
    s32 unk58;                 /* 0x58 */
} D_8007B2F0_Type;

// 4 byte entry of D_80073FBC (three of them): func_80053E6C picks one by the
// range D_8007B2F0.unk0 is in and returns it relative to D_80081258.unk4/unk6.
typedef struct {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
} D_80073FBC_Entry;

// Packet func_80054978 builds backwards in a caller's buffer: a sprite of a
// g_SpriteTable sheet frame and the texture page it needs, both linked into
// g_CurOt[1].
typedef struct {
    SPRT sprt;      /* 0x00 */
    DR_TPAGE tpage; /* 0x14 */
} func_80054978_Sprite;

// POLY_GT4 packet as func_800524A4 fills it: each colour and each xy pair is
// written as a word, each u/v pair as a halfword, the GPU code alone.
typedef struct {
    u32 tag; /* 0x00 */
    union {
        struct {
            u8 r0;   /* 0x04 */
            u8 g0;   /* 0x05 */
            u8 b0;   /* 0x06 */
            u8 code; /* 0x07 */
        } c;
        u32 word; /* 0x04 */
    } rgbc;
    u32 xy0;   /* 0x08 */
    u16 uv0;   /* 0x0C */
    u16 clut;  /* 0x0E */
    u32 rgb1;  /* 0x10 */
    u32 xy1;   /* 0x14 */
    u16 uv1;   /* 0x18 */
    u16 tpage; /* 0x1A */
    u32 rgb2;  /* 0x1C */
    u32 xy2;   /* 0x20 */
    u16 uv2;   /* 0x24 */
    u16 pad26; /* 0x26 */
    u32 rgb3;  /* 0x28 */
    u32 xy3;   /* 0x2C */
    u16 uv3;   /* 0x30 */
    u16 pad32; /* 0x32 */
} func_800524A4_Quad;

// 0x40-byte memory card save at D_8006F0B4; its first and last words are the
// markers "aaaa" and "zzzz". func_8003B634 reads it with func_800559A4 and
// writes it with func_80055724; `unkC` mirrors D_8007B350.words[0..11].
typedef struct {
    s32 unk0;     /* 0x00 */
    s32 unk4;     /* 0x04 */
    s32 unk8;     /* 0x08 */
    s32 unkC[12]; /* 0x0C */
    s32 unk3C;    /* 0x3C */
} D_8006F0B4_Save;

// One 0x80-byte memory card sector as func_800559A4 copies it out of its
// read buffer (a struct copy: the ROM checks the destination alignment and
// moves 16 bytes per step).
typedef struct {
    u8 data[0x80]; /* 0x00 */
} func_800559A4_Block;

// Memory card sector buffer at D_8007D1C0: func_80055F24 builds the file
// header in it, func_80056200 reads and writes every 0x80-byte sector of a
// file through it (icon frames copied in as whole blocks).
typedef union {
    D_8007D1C0_Header header;  /* 0x00 */
    func_800559A4_Block block; /* 0x00 */
} D_8007D1C0_Union;

#endif
