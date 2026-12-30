// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_DECOMP_H
#define WILD9_DECOMP_H

#include "types.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

#ifndef NULL
#define NULL ((void*)0)
#endif

// Screen parameters, set by ScreenInit(width, height): the size, its half (the
// GTE geometry offset), the last pixel (PointsOffScreen clips against it), the
// depths a primitive may have in the ordering table and the projection distance
// (GTE H).
typedef struct {
    s16 width;    /* 0x00 */
    s16 height;   /* 0x02 */
    s16 centerX;  /* 0x04 */
    s16 centerY;  /* 0x06 */
    s16 unk8;     /* 0x08 */
    s16 unkA;     /* 0x0A */
    s16 maxX;     /* 0x0C */
    s16 maxY;     /* 0x0E */
    s32 minOtz;   /* 0x10 */
    s32 maxOtz;   /* 0x14 */
    s32 unk18;    /* 0x18 */
    s32 projDist; /* 0x1C */
} ScreenParams;

// True when `p` is neither in the scratchpad (0x1F800000..0x1F8003FF) nor in
// main RAM (0x80000000..0x80200000). The functions that test it count such
// pointers in g_ErrorCount instead of using them.
#define IS_BAD_PTR(p)                                                          \
    ((u32)(p) <= 0x1F7FFFFFU || (u32)(p) + 0xE07FFC00 <= 0x607FFBFFU ||        \
     (u32)(p) > 0x80200000U)

// The game's abs() calls are expanded inline (bgez, negu), which -fno-builtin
// would turn into calls. It evaluates `x` once: `x >= 0 ? x : -x` written on a
// difference folds into two subtractions and a branch (RidePlayerUpdate).
#define ABS(x) __builtin_abs(x)

// A whole number as 20.12 fixed point.
#define FIXED(x) ((x) << 12)

// Draw and display environments of one frame: g_FrameEnvs holds two
// (ScreenInit fills them with SetDefDrawEnv and SetDefDispEnv),
// FrameBeginSwapOt points g_CurDrawEnv to the current one and VSyncSubmitFrame
// puts g_SubmitDrawEnv on the GPU.
typedef struct {
    DRAWENV draw; /* 0x00 */
    DISPENV disp; /* 0x5C */
} FrameEnv;

typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
} Afc;

// Per port entry of g_PadRumbles: the level of each motor and the frames it
// lasts. PadRumbleSmall and PadRumbleBig raise them; PadRumblesTick passes each
// level to PadSetSmallMotor or PadSetBigMotor until its countdown ends, then 0.
typedef struct {
    s32 smallLevel;
    s32 smallFrames;
    s32 bigLevel;
    s32 bigFrames;
} PadRumble;

// FAC2 chunk face, 0x20 bytes: a textured triangle. CddChunkHandle moves its
// texture coordinates, CLUT and texture page to where the VDAT image was
// loaded.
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

// MeshFace.flags bits. The mesh builders (polys.s, blend.s) also draw both
// sides of a face with bit 0x2, which no C code tests.
#define FACE_QUAD 0x1       // a MeshQuad
#define FACE_SEMI_TRANS 0x4 // drawn semi-transparent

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

// MeshNode.flags bit: WorldRenderModel draws only the meshes with it.
#define MESH_DRAWABLE 0x2000

// INST chunk record, 0x24 bytes: an instance of the world mesh
// g_WorldMeshes[mesh] (CddChunkHandle, IrgbConvert, WorldRenderPathModels).
// Laid out as a MATRIX with `mesh` in its padding: WorldRenderPathModels
// rotates the columns of `m` and adds `t` to the translation. `colorOffset` is
// where its colours start in g_InstanceColors.
typedef struct {
    s16 m[3][3];     /* 0x00 */
    s16 mesh;        /* 0x12 */
    s32 t[3];        /* 0x14 */
    s32 colorOffset; /* 0x20 */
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
// EntityData.boxLists. CollisionModelBoxTransform copies `id` to `unk3`
// into the CollisionBox, CollisionBoxAdd `id` only.
typedef struct {
    u8 type;              /* 0x00 */
    u8 id;                /* 0x01 */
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
// (EntityAnimTick): the handwritten blend helpers ExpandKeyRot and
// BlendKeyRotHalf read `m` as a 3x3 rotation of s8 values (`lb 0x1..0x9`, each
// << 5 a 4.12 value), ExpandKeyTrans and BlendKeyTransHalf `t` as the
// translation (`lh 0xA..0xE`). Bit 0 of `flags` hides the part for the frame.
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

// PathLink.flags bits. Most links of W9.CDD come in pairs, there and back: of
// 779 pairs the 0x2 side leads to a lower point in 756, to a level one in 18.
// Bit 0x4 is always the opposite of 0x2, and nothing sets 0x80.
#define PATH_LINK_FORWARD 0x1 // taken moving forward along the path, else back
#define PATH_LINK_DOWN 0x2
#define PATH_LINK_DISABLED 0x80

// CLNK chunk record, 8 bytes: flags, then the path and the point
// PathTakeLink links to.
typedef struct {
    u8 flags;     /* 0x00 */
    u8 pad1;      /* 0x01 */
    u16 path;     /* 0x02 */
    u16 point;    /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
} PathLink;

// VCIB chunk record, 0x48 bytes (ActorClass.vcib), one per variant of an
// actor class: ActorCreate and EntityInitFromVcib build an actor from it.
// `viewMarginX` to `viewDepth` are the actor's view box (SpawnPoint).
// `scriptEntry` is the byte offset in the class's VC_A where the actor's
// main script starts (0xFFFF: none), and `attackScript` to `removeScript` are
// those of the scripts EntityFireEvent runs for each event (0: none);
// `event4Script` is event 4's, which nothing fires.
typedef struct {
    u16 scriptEntry;      /* 0x00 */
    u16 viewMarginX;      /* 0x02 */
    u16 viewTop;          /* 0x04 */
    u16 viewBottom;       /* 0x06 */
    u16 viewDepth;        /* 0x08 */
    u8 dropCount;         /* 0x0A */
    u8 padB[0x1];         /* 0x0B */
    u16 grabFlags;        /* 0x0C */
    u16 heldImpactDamage; /* 0x0E */
    u16 ignoreLists;      /* 0x10 */
    u8 list;              /* 0x12 */
    u8 pad13[0x1];        /* 0x13 */
    s16 moveSpeed;        /* 0x14 */
    s16 slopeSpeedNeg;    /* 0x16 */
    s16 slopeSpeedPos;    /* 0x18 */
    s16 moveSpeedY;       /* 0x1A */
    s16 jumpSpeed;        /* 0x1C */
    s16 accel;            /* 0x1E */
    s16 decel;            /* 0x20 */
    s16 accelY;           /* 0x22 */
    s16 decelY;           /* 0x24 */
    s16 gravityScale;     /* 0x26 */
    s16 unk28;            /* 0x28 */
    s16 bounce;           /* 0x2A */
    s16 width;            /* 0x2C */
    s16 height;           /* 0x2E */
    s16 scale;            /* 0x30 */
    s16 hitPoints;        /* 0x32 */
    s16 attack;           /* 0x34 */
    s16 unk36;            /* 0x36 */
    s16 targetPeriod;     /* 0x38 */
    u16 attackScript;     /* 0x3A */
    u16 touchScript;      /* 0x3C */
    u16 hurtScript;       /* 0x3E */
    u16 bodyScript;       /* 0x40 */
    u16 deathScript;      /* 0x42 */
    u16 removeScript;     /* 0x44 */
    u16 event4Script;     /* 0x46 */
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

// Colour depth of a texture page (getTPage's `tp`), in the two low bits of
// SpriteFrame.flags and, as W9.CDD has it, of MeshFace.tpage.
enum { TEXTURE_4BIT, TEXTURE_8BIT };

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
// it, by its emitter's EMITTER_ARG_MODE (script_native.h), the Entity it was
// given, the entity's facing, an emitter pointer or the emitter's `arg` as it
// is; ParticleUpdateBurstOnEnd passes it on as an angle,
// ParticleUpdateEmitOnEnd as an emitter.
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
    s32 screenXY;       /* 0x10 */
    u8 pad14[0x4];      /* 0x14 */
    SpriteSheet* sheet; /* 0x18 */
} Sprite;

// Sprite.flags. SPRITE_SCREEN: the position is on screen (x and y from the
// centre) and the quad goes at OT entry 2, in front of the world and behind
// the text; otherwise it is a world position, and the quad faces the camera
// unless SPRITE_ORIENTED, which turns its matrix with the camera's.
// EntityListDraw gives an ENTITY_KIND_SPRITE's particle the entity's angles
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

struct Entity;

// Script interpreter state, 0x64 bytes (EntityAddScriptThread allocates and
// links it). ScriptThreadRun runs the bytecode at `pc`, one s_ScriptOpcodes
// handler per opcode, while `waitFrames` counts frames to wait. The handlers
// address the 15 registers `regs` with an index read from the bytecode;
// `entity` is the entity the thread acts on, `base` the start of its class's
// scripts (jumps add an offset to it), `record` its VCIB record, `loopCount`
// and `loopStart` its one loop and `returnPc` its one call.
typedef struct ScriptCtx {
    struct ScriptCtx* next; /* 0x00 */
    struct ScriptCtx* prev; /* 0x04 */
    s32 regs[15];           /* 0x08 */
    struct Entity* entity;  /* 0x44 */
    u8* pc;                 /* 0x48 */
    u8* base;               /* 0x4C */
    s32 unk50;              /* 0x50 */
    VcibRecord* record;     /* 0x54 */
    s16 waitFrames;         /* 0x58 */
    s16 loopCount;          /* 0x5A */
    u8* loopStart;          /* 0x5C */
    u8* returnPc;           /* 0x60 */
} ScriptCtx;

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
// the kind of object (ENTITY_KIND_*): EntityData for those built by
// ActorCreate, CameraEntityData for the camera, a MeshNode for a part of an
// actor. An actor's parts are one heap block, chained through `prev` and `next`
// from `parts`. CameraUpdate builds the camera's matrix at `matrix`.
typedef struct Entity {
    struct Entity* prev;     /* 0x00 */
    struct Entity* next;     /* 0x04 */
    struct Entity* parts;    /* 0x08 */
    HalfwordPair flagsKind;  /* 0x0C */
    void* data;              /* 0x10 */
    struct Particle* sprite; /* 0x14 */
    MATRIX matrix;           /* 0x18 */
    HalfwordPair scaleXY;    /* 0x38 */
    s16 scaleZ;              /* 0x3C */
    s16 rotX;                /* 0x3E */
    s16 unk40;               /* 0x40 */
    s16 unk42;               /* 0x42 */
    s32 velX;                /* 0x44 */
    s32 velY;                /* 0x48 */
    s32 velZ;                /* 0x4C */
} Entity;

// Entity.flagsKind.half[1]. An actor is a MODEL or a SPRITE
// (ScriptOpSetSpriteMode); nothing found uses 2.
enum {
    ENTITY_KIND_NONE = 0, // from EntityInit, until its owner sets it
    ENTITY_KIND_CAMERA = 1,
    ENTITY_KIND_PART = 3,   // of a MODEL
    ENTITY_KIND_SPRITE = 4, // drawn by the particle in `sprite`
    ENTITY_KIND_MODEL = 5   // drawn part by part
};

// Entity.flagsKind.half[0] bits of a part. EntityAnimTick recomputes
// PART_NOT_DRAWN each tick from the frame's part record and PART_HIDE (script
// op 0x7D, ScriptOpSetPartVisible); script op 0x75 (ScriptOpScatterParts) sets
// PART_SCATTERED, which sends the parts flying.
#define PART_NOT_DRAWN 0x2
#define PART_HIDE 0x1000
#define PART_SCATTERED 0x2000

// Entity.flagsKind.half[0] bit of an actor: EntityListDraw leaves out its
// distance to the camera, so it is always drawn around it (class BACKGROUND).
#define ACTOR_AT_CAMERA 0x4

// Data block of the camera object g_CameraEntity (0x6C bytes, CameraCreate).
// LevelLogicFrame copies the camera path's pose into it every frame; the
// angles are in 4096ths of a turn. CameraUpdate turns `pivot` (a point
// in the world) and `view` (an offset in the camera's axes) into the
// camera's translation. The offsets, eased by CameraOffsetsUpdate, are [0]
// the side lead, [1] the look up or down and [2] the depth.
typedef struct {
    s32 flags;           /* 0x00 */
    s16 rotX;            /* 0x04 */
    s16 rotY;            /* 0x06 */
    s16 roll;            /* 0x08 */
    s16 pathAngle;       /* 0x0A */
    s32 viewX;           /* 0x0C */
    s32 viewY;           /* 0x10 */
    s32 viewZ;           /* 0x14 */
    s32 pivotX;          /* 0x18 */
    s32 pivotY;          /* 0x1C */
    s32 pivotZ;          /* 0x20 */
    u8 pad24[0x18];      /* 0x24 */
    s32 offsetDelay[3];  /* 0x3C */
    s32 offset[3];       /* 0x48 */
    s32 offsetTarget[3]; /* 0x54 */
    s32 offsetSpeed[3];  /* 0x60 */
} CameraEntityData;

// Bits of CameraEntityData.flags, CameraPose.flags and vars.cameraFlags, which
// LevelLoad and LevelLogicFrame copy from the last to the first.
// CameraOffsetsUpdate gives no side lead with either of NO_X_TRACK (the name of
// path flag 1 in s_PathFlagNames) and NO_LEAD.
#define CAMERA_NO_X_TRACK 0x1
#define CAMERA_NO_PIVOT 0x4 // the pivot stays at the world's origin
#define CAMERA_NO_LEAD 0x8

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
// EntityData.texAnims; ScriptOpSetTexAnim walks them through `next`. `frame`
// and the scroll offsets are 8.8 fixed point, stepped once a frame by
// TexAnimsTick.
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

// TexAnim.flags bit: TexAnimsTick copies the current frame again, and clears
// it.
#define TEX_ANIM_REFRESH 0x1

// SpawnPoint.flags bits. The records of the USA W9.CDD only have SPAWN_ON_PATH;
// the others come from the code or from script op 0x70
// (ScriptOpEditSpawnPoint). Only scripts use SPAWN_INITIALIZED: op 0x70 sets it
// and ScriptOpIfSpawnPointInitialized tests it.
#define SPAWN_ON_PATH 0x1     // at pathIndex, point and step, not at x and z
#define SPAWN_DISABLED 0x2    // SpawnPointsInit leaves it out; nothing sets it
#define SPAWN_INITIALIZED 0x4 // its actor's script has set it up (LUCIE)
#define SPAWN_DYNAMIC 0x8     // from EntityAddSpawnPoint, not the TRIG chunk
#define SPAWN_DONE 0x10       // its entity went with ENTITY_NO_RESPAWN
#define SPAWN_NO_RESTORE 0x20 // SpawnPointsRestore keeps its record
#define SPAWN_ALWAYS 0x40     // active wherever the camera is

// Spawn point of the list g_SpawnPoints, a 0x30 byte record of the TRIG chunk:
// SpawnPointsUpdate creates `entity` from it with ActorCreate(classId,
// variant). `id` depends on the class (a TELEPORT's warp). x, y and z are whole
// units. The point is active while it projects inside the view box, which comes
// from the VCIB record: the screen with `viewMarginX` more on each side, from
// `viewTop` (negative) above it to `viewBottom` below it, from 4096 behind the
// camera to `viewDepth` ahead (below -4096: any distance, as the sum is
// compared unsigned); the actor's own test starts 64 ahead. A SPAWN_DYNAMIC
// point has its saved copy in the next element.
typedef struct SpawnPoint {
    struct SpawnPoint* next; /* 0x00 */
    s32 id;                  /* 0x04 */
    struct Entity* entity;   /* 0x08 */
    u16 classId;             /* 0x0C */
    u16 variant;             /* 0x0E */
    u16 flags;               /* 0x10 */
    s16 pathIndex;           /* 0x12 */
    s16 point;               /* 0x14 */
    s16 step;                /* 0x16 */
    s16 viewMarginX;         /* 0x18 */
    s16 viewTop;             /* 0x1A */
    s16 viewBottom;          /* 0x1C */
    s16 viewDepth;           /* 0x1E */
    s32 x;                   /* 0x20 */
    s32 y;                   /* 0x24 */
    s32 z;                   /* 0x28 */
    u16 rotX;                /* 0x2C */
    u16 rotY;                /* 0x2E */
} SpawnPoint;

// One axis (x, y, z) of EntityProps.velocity. PhysicsVelocityFree and
// PhysicsVelocityPath step `speed` toward `targetSpeed`, clamp it to
// +-`maxSpeed`, add `speedAdd` and leave `speed + moveAdd` in `motion`;
// EntityPropsTick writes the oscillation into `oscOffset`, and
// EntityApplyMotion adds this tick's (`oscApplied`, turned to the path's
// direction on a path) to the position it gives the object.
typedef struct {
    s32 speed;       /* 0x00 */
    s32 targetSpeed; /* 0x04 */
    s32 maxSpeed;    /* 0x08 */
    s32 speedAdd;    /* 0x0C */
    s32 moveAdd;     /* 0x10 */
    s32 motion;      /* 0x14 */
    s32 oscOffset;   /* 0x18 */
    s32 oscApplied;  /* 0x1C */
} VelocityAxis;

// Record PathFindLedge fills through its second argument (ScriptOpIfFacingLedge
// copies it to EntityData + 0x2A0).
typedef struct {
    u16 pathIndex; /* 0x00 */
    s16 point;     /* 0x02 */
    s16 step;      /* 0x04 */
    s16 side;      /* 0x06 */
    s32 y;         /* 0x08 */
} PathLedge;

// The bits by which scripts pick axes: one of `rot` (EntityRotSet), of a move
// (ScriptOpMove, x along the path), of a position (ScriptOpSetPositionImm) or
// of a speed (ScriptOpSetTargetSpeedFromPad), or any of a scale
// (ScriptOpSetAxisScale, ScriptOpSetPartScale) or a wave (NativeOscillate).
#define AXIS_X 0x1
#define AXIS_Y 0x2
#define AXIS_Z 0x4

// One of the three rotation axes at EntityData + 0x24E (x, y, z; selected by
// an AXIS_* bit in EntityRotSet): a 12-bit angle. EntityPropsInit initializes
// them with RotAxisInit; EntityPropsTick passes each to RotAxisStep, which
// reads every member with `lh` but `flags` (`lhu`).
typedef struct {
    u16 flags;    /* 0x00 */
    s16 angle;    /* 0x02 */
    s16 target;   /* 0x04 */
    s16 speed;    /* 0x06 */
    s16 accel;    /* 0x08 */
    s16 maxSpeed; /* 0x0A */
    s16 damping;  /* 0x0C */
} RotAxis;

// RotAxis.flags bit: `target` is a speed RotAxisStep keeps adding to `angle`
// (a spin), not an angle to turn to.
#define ROT_SPIN 0x1

// The other bits, all read by RotAxisStep.
#define ROT_STOP_AT_TARGET 0x2 // stays there; without damping, not past it
#define ROT_CAMERA_ROLL 0x4    // the target is relative to the camera's roll
#define ROT_PENDULUM 0x8       // accel scaled by the sine of the angle left
#define ROT_ACTIVE 0x4000      // without it the axis does not move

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
#define PROPS_CONTACTS                                                         \
    (PROPS_CONTACT_BEHIND | PROPS_CONTACT_AHEAD | PROPS_CONTACT_ABOVE |        \
     PROPS_CONTACT_BELOW)

// EntityProps.flags bits that choose how the entity moves and is placed. The
// two low bits are a number, the turn mode of ScriptOpSetFacing.
#define PROPS_TURN_MODE 0x3
#define PROPS_TURN_AT_ONCE 0x0
#define PROPS_TURN_AT_RATE 0x1      // turnRate a frame
#define PROPS_TURN_SCALED 0x2       // a speed in proportion to the turn
#define PROPS_TURN_EASED 0x3        // the same, set again every frame
#define PROPS_BUILD_MATRIX 0x20     // EntityUpdateTransform builds its matrix
#define PROPS_HITS_GROUND 0x100     // the path's ground stops it
#define PROPS_SLOPE_PITCH 0x200     // pitched by the slope it is on
#define PROPS_PATH_YAW 0x400        // turned by the path's angle
#define PROPS_SURFACE_PHYSICS 0x800 // the surface's accel, friction and hook
#define PROPS_NO_PUSH 0x1000        // solids, hits and the Rig do not move it
#define PROPS_FOLLOW_TARGET 0x4000  // on a path, placed where its target is
#define PROPS_NO_SIDE_PUSH 0x8000   // as a solid, its sides push nothing out

// EntityProps.flags bits set by what happened in the tick. EntityMoveOnPath
// keeps PROPS_LANDED for the first tick on the ground; EntityApplyMotion clears
// the others. A Rig impact is a hit of or by the actor the Rig holds, fast
// enough to do damage.
#define PROPS_RIG_IMPACT 0x10
#define PROPS_LANDED 0x100000
#define PROPS_HIT_FROM_ABOVE 0x4000000 // by a solid falling faster than 0x40000
#define PROPS_RIG_CONTACT 0x40000000 // both the held actor and what it touched
#define PROPS_PLAYER_ON_TOP 0x80000000 // a solid Wex stands on

// EntityProps.flags bits a script sets with a target speed (velocity[n].
// targetSpeed): PhysicsVelocityFree and PhysicsVelocityPath step that axis'
// speed toward it (by accel or decel), and the path physics clears x's and
// z's every tick.
#define PROPS_DRIVE_X 0x08000000
#define PROPS_DRIVE_Y 0x10000000
#define PROPS_DRIVE_Z 0x20000000

// EntityProps.grabFlags bits, from the VCIB record: how the Rig's beam treats
// the entity (Wild 9 Recomp's wild9_beam_color_plugin.c: W9_GRABBED_SWING).
// The beam's point stops at a GRAB_STOPS_BEAM entity. The beam does not grab
// a GRAB_IMMUNE entity and drops a held one that becomes it; Wex hangs from a
// GRAB_SWING one (RigSwingCableUpdate). RigCarrySpring does not move a held
// GRAB_NO_CARRY entity (BIGCRATE in level 4, CRATE in level 7), nor a
// GRAB_CARRY_RED_ONLY one (no record or script found has it) unless the beam is
// red. The red beam pulls a GRAB_NO_RED_BEAM one (HENRY, NITRO, VOLSTAG) as the
// normal beam does, and is drawn with the normal beam's sprite.
#define GRAB_CARRY_RED_ONLY 0x1
#define GRAB_NO_CARRY 0x2
#define GRAB_IMMUNE 0x4
#define GRAB_STOPS_BEAM 0x8
#define GRAB_SWING 0x10
#define GRAB_NO_RED_BEAM 0x20

// The props block at EntityData + 0x190, 0x13C bytes (up to
// EntityData.pathState): ActorCreate passes its address to
// EntityInitFromVcib, which copies the VCIB record into it and has
// EntityPropsInit initialize the rest. `prevFlags` is `flags` as
// EntityPropsTick found it, before this tick's moves and collisions; the
// scripts run before it, so they see the last tick's contacts in `flags` and
// those of the tick before in `prevFlags`. `scale` is the record's (0x100 is
// 1.0); EntityPropsTick eases each `axisScale` toward its `axisScaleTarget` by
// `axisScaleStep` and drives each axis' oscillation
// (`oscPhase` advances by `oscStep`, `oscAmplitude` its size). Bit n of
// `ignoreLists` keeps the collision pass from testing the entity against list
// n of g_EntityLists. `attack` is the damage that script op 0x77
// (ScriptOpDamage) deals to its target when this entity is the source. `anchor`
// (20.12) is where the Rig's beam holds the entity, and the camera follows its
// height above the path's ground (CameraPathUpdate): EntityPropsTick puts it at
// 3/4 of the entity's height and frame point 37 (PointSetAnchor) moves it. Only
// scripts use `unk38`, each class in its own way: GEARGUY and GRUNTH keep the
// last of their random sounds there, so as not to repeat it, and GRUNT_MISSILE
// a flag.
typedef struct {
    s32 flags;                /* 0x000 */
    s32 prevFlags;            /* 0x004 */
    s32 moveSpeed;            /* 0x008 */
    s16 slopeSpeedNeg;        /* 0x00C */
    s16 slopeSpeedPos;        /* 0x00E */
    s32 accel;                /* 0x010 */
    s32 decel;                /* 0x014 */
    s32 accelY;               /* 0x018 */
    s32 decelY;               /* 0x01C */
    s32 jumpSpeed;            /* 0x020 */
    s32 moveSpeedY;           /* 0x024 */
    s16 targetPeriod;         /* 0x028 */
    s16 targetTimer;          /* 0x02A */
    s16 unk2C;                /* 0x02C */
    s16 gravityScale;         /* 0x02E */
    s16 bounce;               /* 0x030 */
    s16 hitPoints;            /* 0x032 */
    s16 attack;               /* 0x034 */
    s16 height;               /* 0x036 */
    s16 unk38;                /* 0x038 */
    u16 grabFlags;            /* 0x03A */
    s16 heldImpactDamage;     /* 0x03C */
    s16 ignoreLists;          /* 0x03E */
    u16 scatterGlowScale;     /* 0x040 */
    s16 hurtTimer;            /* 0x042 */
    u8 state;                 /* 0x044 */
    s8 facing;                /* 0x045 */
    s16 facingAngle;          /* 0x046 */
    s16 width;                /* 0x048 */
    u8 pad4A[0x2];            /* 0x04A */
    VelocityAxis velocity[3]; /* 0x04C */
    s32 fallDistance;         /* 0x0AC */
    s16 facingTarget;         /* 0x0B0 */
    s16 turnRate;             /* 0x0B2 */
    s16 turnSpeed;            /* 0x0B4 */
    s16 clipCurrent;          /* 0x0B6 */
    s16 clipRequest;          /* 0x0B8 */
    s16 clipSlopeNeg;         /* 0x0BA */
    s16 clipSlopePos;         /* 0x0BC */
    RotAxis rot[3];           /* 0x0BE */
    s16 scale;                /* 0x0E8 */
    s16 axisScale[3];         /* 0x0EA */
    s16 axisScaleTarget[3];   /* 0x0F0 */
    s16 axisScaleStep[3];     /* 0x0F6 */
    s16 oscAmplitude[3];      /* 0x0FC */
    s16 oscStep[3];           /* 0x102 */
    s16 oscPhase[3];          /* 0x108 */
    s16 slope;                /* 0x10E */
    PathLedge ledge;          /* 0x110 */
    s32 edgeFlags;            /* 0x11C */
    struct Entity* edgeSolid; /* 0x120 */
    s32 edgeSolidGeneration;  /* 0x124 */
    s32 edgeSide;             /* 0x128 */
    s32 anchor[3];            /* 0x12C */
    u16 shadowWidth;          /* 0x138 */
    u16 shadowLength;         /* 0x13A */
} EntityProps;

// EntityProps.edgeFlags bits, for hanging from the edge of a solid. The solid
// has EDGE_HOLD_* on the sides that can be held (class PTPLAT's script).
// EntitySolidCollide sets the others on the entity that met it, back and front
// along the path: EDGE_NEAR_* standing by that edge and EDGE_AT_* at it.
// ScriptOpIfFacingSolidEdge and Wex's script set EDGE_HANGING, and his script
// clears it.
#define EDGE_HANGING 0x1
#define EDGE_FOUND 0x2 // edgeSolid and edgeSide are this tick's
#define EDGE_HOLD_BACK 0x4
#define EDGE_HOLD_FRONT 0x8
#define EDGE_NEAR_BACK 0x10
#define EDGE_NEAR_FRONT 0x20
#define EDGE_AT_BACK 0x40
#define EDGE_AT_FRONT 0x80

// Variable length list at CameraKey.models (CddChunkHandle relocates
// it from g_CameraModelLists): `count`, then that many indexes into
// g_WorldInstances, the world instances WorldRenderPathModels draws for that
// key.
typedef struct {
    s16 count;    /* 0x00 */
    u16 index[1]; /* 0x02 */
} CameraModelList;

// Camera key of a path point, which CameraPathUpdate interpolates: `view` is
// the offset in the camera's axes and `pivot` is relative to the point.
typedef struct {
    s16 viewX;               /* 0x00 */
    s16 viewY;               /* 0x02 */
    s16 viewZ;               /* 0x04 */
    s16 pivotX;              /* 0x06 */
    s16 pivotY;              /* 0x08 */
    s16 pivotZ;              /* 0x0A */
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
    u8 keyFlags;       /* 0x0F */
    s32 x;             /* 0x10 */
    s32 y;             /* 0x14 */
    s32 z;             /* 0x18 */
    s32 distance;      /* 0x1C */
} PathPoint;

// A value of PathPoint.flags and PathState.pathFlags, which hold numbers, not
// bits (s_PathFlagNames).
#define PATH_FLAG_NO_X_TRACK 1

// PathPoint.keyFlags bit: the camera tweak interpolates the point's key from
// its neighbours'.
#define CAM_KEY_INTERPOLATED 0x1

typedef struct {
    u16 pointCount;        /* 0x00 */
    u16 id;                /* 0x02 */
    PathPoint* points;     /* 0x04 */
    PathLink* links;       /* 0x08 */
    CameraKey* cameraKeys; /* 0x0C */
} PathHeader;

// Block at EntityData + 0x2CC, 0x40 bytes: PathStateCopy copies it,
// PathMove works on a copy, g_FocusPathState points to that of
// the entity the camera follows.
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
    s16 width;          /* 0x3E */
} PathState;

// PathState.flags.half[0] bits; half[1] keeps those of the tick before.
// PathStep sets the first two when the path stops the move. Scripts set the
// others (entity variable 0x61). Wex's hurt script tests PATH_STATE_NO_REHIT
// on the entity that hits him; FGRUNT, GRUNTH, GEARGUY and BIGYELLOWGRUNT set
// it.
#define PATH_STATE_AT_END 0x1
#define PATH_STATE_AT_START 0x2
#define PATH_STATE_KEEP_SLOPE 0x10     // PathPointEval leaves `slope` alone
#define PATH_STATE_NO_CEILING 0x20     // the path's ceiling does not stop it
#define PATH_STATE_SHADOW 0x40         // it casts a shadow
#define PATH_STATE_NOT_TARGETED 0x80   // EntityFindNearestEnemy skips it
#define PATH_STATE_NO_REHIT 0x100      // no knockback during Wex's hurtTimer
#define PATH_STATE_NO_RIG_IMPACT 0x200 // the held actor's hits do nothing to it

// Pose CameraPathUpdate writes, 0x40 bytes (g_CameraPose).
typedef struct {
    s32 flags;     /* 0x00 */
    s32 viewX;     /* 0x04 */
    s32 viewY;     /* 0x08 */
    s32 viewZ;     /* 0x0C */
    s32 pivotX;    /* 0x10 */
    s32 pivotY;    /* 0x14 */
    s32 pivotZ;    /* 0x18 */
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
    u8 id;                     /* 0x05 */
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

// Not a type: the element of EntityData.boxCounts that counts `points`.
#define BOX_POINTS 5

// A point of the entity's animation frame in world space (20.12), 0x10
// bytes: CollisionAddModelBoxes fills EntityData.points from the frame's
// KxpsPoint records, and EntityData.boxCounts[BOX_POINTS] counts them.
typedef struct {
    u8 id;        /* 0x00 */
    u8 pad1[0x3]; /* 0x01 */
    s32 pos[3];   /* 0x04 */
} EntityPoint;

// BeamTrailPoint.flags bits: RigBeamOnHitGrab stops the point that met a
// GRAB_STOPS_BEAM entity, and RigBeamStateUpdate takes every point off the path
// while the beam holds an actor.
#define TRAIL_POINT_STOPPED 0x1 // adds no attack box
#define TRAIL_POINT_FREE 0x2    // moves in world axes, not along the path

// 0x80 byte point of BeamTrail (20.12): the trail is drawn from pos - halfWidth
// to pos + halfWidth. A point starts with a copy of Wex's path state and moves
// along his path: vel is then the speed along it, down and sideways, `lateral`
// the distance it has gone sideways, and widthAlong (positive backwards) and
// widthLateral are halfWidth in the path's axes. For a TRAIL_POINT_FREE point
// vel is in world axes, and widthAlong and widthLateral, unturned, are used as
// halfWidth's x and z.
typedef struct {
    s32 flags;           /* 0x00 */
    s32 pos[3];          /* 0x04 */
    s32 halfWidth[3];    /* 0x10 */
    s32 vel[3];          /* 0x1C */
    u8 pad28[0x8];       /* 0x28 */
    s32 lateral;         /* 0x30 */
    s32 widthAlong;      /* 0x34 */
    u8 pad38[0x4];       /* 0x38 */
    s32 widthLateral;    /* 0x3C */
    PathState pathState; /* 0x40 */
} BeamTrailPoint;

#define BEAM_TRAIL_SIZE 32
#define BEAM_TRAIL_NOT_HELD 0x7FFF

// The Rig beam's trail (EntityData.beamTrail), 0x101C bytes: a ring of points
// from the oldest, points[first], to the newest, points[first + count] (both
// modulo BEAM_TRAIL_SIZE), so `count` is one less than the points it holds (-1
// when empty). BeamTrailStepAndEmit adds one per frame. It is drawn with the
// sheet in sprite slot `spriteSlot` (SHEET_BEAM, SHEET_BEAM_RED or
// SHEET_BEAM_CABLE), which RigBeamStateUpdate picks each frame. `origin` is
// where the beam starts (20.12): RigBeamStateUpdate copies it from the holder's
// frame point POINT_RIG_BEAM.
// RigCarrySpring stores the held actor's speed along its path, its speed down
// and its path angle (heldSpeed, heldSpeedY, heldAngle; BEAM_TRAIL_NOT_HELD for
// none), which BeamTrailStepAndEmit adds to the free points.
typedef struct {
    s8 first;                               /* 0x00 */
    s8 count;                               /* 0x01 */
    s16 spriteSlot;                         /* 0x02 */
    s32 origin[3];                          /* 0x04 */
    s32 heldSpeed;                          /* 0x10 */
    s32 heldSpeedY;                         /* 0x14 */
    s32 heldAngle;                          /* 0x18 */
    BeamTrailPoint points[BEAM_TRAIL_SIZE]; /* 0x1C */
} BeamTrail;

// Receive buffer of one pad port as PadInitDirect fills it (two of 0x24
// bytes, indexed by port in PadRead): `status` is 0 when ok and 0xFF with no
// pad, `type` is PAD_TYPE_* for a pad the game supports, `buttons` byte swapped
// and active low.
typedef struct {
    u8 status;     /* 0x00 */
    u8 type;       /* 0x01 */
    u16 buttons;   /* 0x02 */
    u8 rightX;     /* 0x04 */
    u8 rightY;     /* 0x05 */
    u8 leftX;      /* 0x06 */
    u8 leftY;      /* 0x07 */
    u8 pad8[0x1C]; /* 0x08 */
} PadBuffer;

enum { PAD_TYPE_DIGITAL = 0x41, PAD_TYPE_ANALOG = 0x73 };

// Record of g_PadReplay, indexed by g_PadReplayIndex: the raw buttons and the
// frame, counted from g_PadReplayStartFrame, until which they are held.
// PadStateUpdate writes and replays them.
typedef struct {
    s32 endFrame; /* 0x00 */
    s32 buttons;  /* 0x04 */
} PadReplayEntry;

// g_PadReplayMode. IdleResetTimersTick asks for a replay (PAD_REPLAY_PLAY):
// LevelLoad reads the level's record for PadReplaySetBuffer, and
// PadReplayStart adds PAD_REPLAY_RUNNING once the level runs. PadStateUpdate
// replays pad 0 from the record while PAD_REPLAY_PLAYING and writes the record
// while PAD_REPLAY_RECORDING; no code found sets the 1 that needs.
#define PAD_REPLAY_OFF 0x0
#define PAD_REPLAY_PLAY 0x2
#define PAD_REPLAY_RUNNING 0x4
#define PAD_REPLAY_PLAYING (PAD_REPLAY_PLAY | PAD_REPLAY_RUNNING)
#define PAD_REPLAY_RECORDING (0x1 | PAD_REPLAY_RUNNING)

// State of a pad (g_Pads; PadRead fills one per port): the buttons held in the
// low half and those pressed this frame in the high one, through the player's
// button map and through the default one, and the sticks, centred on 0.
// While pad 0 is recorded or replayed (g_PadReplayMode), its `buttons` go
// through the default map, and in a replay come from the record.
typedef struct {
    s32 buttons;        /* 0x00 */
    s32 defaultButtons; /* 0x04 */
    s16 rightX;         /* 0x08 */
    s16 rightY;         /* 0x0A */
    s16 leftX;          /* 0x0C */
    s16 leftY;          /* 0x0E */
} PadInput;

// Bits of PadInput.buttons and defaultButtons: the button is held, by the names
// it has in the default map (s_ButtonMapDefault in pad.c). In the player's map
// only the face buttons, L1 and R1 can be others.
#define BUTTON_UP 0x1
#define BUTTON_DOWN 0x2
#define BUTTON_LEFT 0x4
#define BUTTON_RIGHT 0x8
#define BUTTON_TRIANGLE 0x10
#define BUTTON_CIRCLE 0x20
#define BUTTON_CROSS 0x40
#define BUTTON_SQUARE 0x80
#define BUTTON_L2 0x100
#define BUTTON_R2 0x200
#define BUTTON_L1 0x400
#define BUTTON_R1 0x800
#define BUTTON_SELECT 0x1000
#define BUTTON_START 0x2000
#define BUTTON_L3 0x4000
#define BUTTON_R3 0x8000
#define BUTTON_DPAD (BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT)

// The same buttons in the high half: it went down this frame.
#define PRESSED_UP 0x10000
#define PRESSED_DOWN 0x20000
#define PRESSED_LEFT 0x40000
#define PRESSED_RIGHT 0x80000
#define PRESSED_TRIANGLE 0x100000
#define PRESSED_CIRCLE 0x200000
#define PRESSED_CROSS 0x400000
#define PRESSED_SQUARE 0x800000
#define PRESSED_L2 0x1000000
#define PRESSED_R2 0x2000000
#define PRESSED_L1 0x4000000
#define PRESSED_R1 0x8000000
#define PRESSED_SELECT 0x10000000
#define PRESSED_START 0x20000000
#define PRESSED_ANY 0xFFFF0000

// Block at EntityData + 0x3B4, 0x1C bytes: PathStateMeasure compares two
// path states and writes `distance`, `heightDiff` and `side`, returning the
// first.
typedef struct {
    struct Entity* entity;      /* 0x00 */
    struct Entity* savedEntity; /* 0x04 */
    s32 generation;             /* 0x08 */
    s32 savedGeneration;        /* 0x0C */
    s32 distance;               /* 0x10 */
    s32 heightDiff;             /* 0x14 */
    s32 side;                   /* 0x18 */
} EntityTarget;

// Data block of the objects ActorCreate builds, 0x404 bytes (EntityPoolInit
// gives each node of the pool one). `generation` tells this use of the block
// from the earlier ones a saved EntityTarget may point to (0 while free);
// `list` is its list in g_EntityLists and `classId` and `variant` the class
// and VCIB record it was created from; `flags` are the ENTITY_* bits below.
// EntityRunScriptThreads runs its three script threads, `mainThread` first
// (ActorCreate starts it at the record's scriptEntry; EntityFireEvent runs the
// event scripts on its registers), then `thread1` and `thread0`, which start
// empty (ScriptOpRestartThread restarts any of them, SCRIPT_THREAD_*), and
// then the list `extraThreads` (EntityAddScriptThread adds to it,
// EntityFreeScriptThread removes). EntityFindNearestInList skips the entities
// of class `ignoreClass` (0xFFFF, none, from ActorCreate; scripts write it as
// entity variable 0x7A). The use of `unk160` depends on the class: its indices
// are the *_VAR_* of script_native.h, ride.h and entity_point.h. LevelLoad
// clears Wex's 12 words.
// EntityAnimTick plays `clip`, one of the class's `clips`: `animTime` is the
// next tick's position in frames (24.8), `animCurTime` the one shown and
// `animSpeed` the step per tick (0x100 is one frame). `animFlags` are the
// ANIM_* of anim.h; bit n of `lockedParts` skips the rotation of part n.
// `boxLists[type]` links `boxCounts[type]` collision boxes;
// `boxCounts[BOX_POINTS]` counts `points`. When a box of the entity meets
// another entity's in the collision pass, `contactBox` is that box and
// `contact` the other entity; a BOX_BODY box is on CollisionTestEntityPair's
// stack, valid only during the event.
typedef struct {
    s32 generation;                    /* 0x000 */
    HalfwordPair flags;                /* 0x004 */
    u8 list;                           /* 0x008 */
    u8 variant;                        /* 0x009 */
    u16 classId;                       /* 0x00A */
    u8 dropCount;                      /* 0x00C */
    u8 padD[0x1];                      /* 0x00D */
    u16 ignoreClass;                   /* 0x00E */
    KxpsClip** clips;                  /* 0x010 */
    KxpsClip* clip;                    /* 0x014 */
    KxpsFrame* animFrame;              /* 0x018 */
    u8 animFlags;                      /* 0x01C */
    u8 clipCount;                      /* 0x01D */
    u8 pad1E[0x2];                     /* 0x01E */
    s32 lockedParts;                   /* 0x020 */
    s32 animTime;                      /* 0x024 */
    s32 animCurTime;                   /* 0x028 */
    s32 animSpeed;                     /* 0x02C */
    ScriptCtx thread0;                 /* 0x030 */
    ScriptCtx thread1;                 /* 0x094 */
    ScriptCtx mainThread;              /* 0x0F8 */
    ScriptCtx* extraThreads;           /* 0x15C */
    s32 unk160[12];                    /* 0x160 */
    EntityProps props;                 /* 0x190 */
    PathState pathState;               /* 0x2CC */
    s8 boxCounts[8];                   /* 0x30C */
    CollisionBox* boxLists[8];         /* 0x314 */
    EntityPoint points[8];             /* 0x334 */
    EntityTarget target;               /* 0x3B4 */
    struct Entity* parent;             /* 0x3D0 */
    struct Entity* held;               /* 0x3D4 */
    struct Entity* contact;            /* 0x3D8 */
    CollisionBox* contactBox;          /* 0x3DC */
    SpawnPoint* spawnPoint;            /* 0x3E0 */
    BeamTrail* beamTrail;              /* 0x3E4 */
    s16 viewMarginX;                   /* 0x3E8 */
    s16 viewTop;                       /* 0x3EA */
    s16 viewBottom;                    /* 0x3EC */
    s16 viewDepth;                     /* 0x3EE */
    TexAnim* texAnims;                 /* 0x3F0 */
    s32 texAnimCount;                  /* 0x3F4 */
    s16 screenX;                       /* 0x3F8 */
    s16 screenY;                       /* 0x3FA */
    s32 screenZ;                       /* 0x3FC */
    void (*pauseDraw)(struct Entity*); /* 0x400 */
} EntityData;

// EntityData.flags.half[0] bits. EntityApplyDamage sets ENTITY_DEAD when an
// entity other than Wex runs out of hit points; the script runner
// (EntityListsRunScripts) then fires ENTITY_EVENT_DEATH on it every frame, and
// EntityFireEvent runs that script once, setting ENTITY_DEATH_FIRED.
// ENTITY_REMOVE asks for the entity to go: the script runner skips its
// scripts and EntityListsDraw frees it. One with ENTITY_HAS_SPAWN_POINT is
// freed by SpawnPointsUpdate instead, after ENTITY_EVENT_REMOVE; with
// ENTITY_NO_RESPAWN its spawn point then creates no other. SpawnPointsUpdate
// does not remove an ENTITY_NO_CULL entity for being out of view. ENTITY_NEW is
// set by ActorCreate and cleared by the script runner the first time it reaches
// the entity. Until then its target is not measured, the handlers of its frame
// points do not run, its scripts add no boxes, and CollisionTestLists skips it
// as the first entity of a pair (see its @bug). ENTITY_HELD marks the actor the
// Rig holds (with PROPS_HELD). EntityListDraw does not draw the parts of an
// ENTITY_HIDDEN actor (script op 0x4A, ScriptOpSetVisible). The scripts of an
// ENTITY_RUN_PAUSED entity run while the game is paused too; only class HELP's
// script sets it, on itself. While the camera follows an ENTITY_NO_X_TRACK
// entity it has CAMERA_NO_X_TRACK. SpawnPointsUpdate does not cull an
// ENTITY_HOLD_CULL entity (BIGYELLOWGRUNT, GEARGUY, GENERATOR) while
// vars.cullHolds is not 0.
#define ENTITY_DEAD 0x1
#define ENTITY_NO_RESPAWN 0x2
#define ENTITY_HIDDEN 0x4
#define ENTITY_DEATH_FIRED 0x8
#define ENTITY_REMOVE 0x10
#define ENTITY_NO_X_TRACK 0x20
#define ENTITY_HELD 0x40
#define ENTITY_HAS_SPAWN_POINT 0x80
#define ENTITY_NO_CULL 0x100
#define ENTITY_NEW 0x200
#define ENTITY_HOLD_CULL 0x400
#define ENTITY_RUN_PAUSED 0x8000

// A block, not a do-while (0), which changes RideEnemyUpdate's code.
#define ENTITY_SET_CLIP(data, n)                                               \
    {                                                                          \
        (data)->props.clipRequest = (n);                                       \
        (data)->props.clipSlopeNeg = (n);                                      \
        (data)->props.clipSlopePos = (n);                                      \
        (data)->animFlags &= ~ANIM_ENDED;                                      \
        (data)->animTime = 0;                                                  \
    }

// One of the three background layers at g_ScriptGlobals.vars.bgLayers that
// BgLayersDraw scrolls and draws by `type`, one of LAYER_*, from the sprite
// sheet g_SpriteTable[sheetIndex]. `flags` are the BG_* bits below. `unkC` and
// `unk10` depend on the type: the wrap width of StripLayerDraw (StripLayerInit
// defaults them to the screen's size), the split row and the dim flag of
// ReflectLayerDraw.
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

// BgLayer.type, 0 for no layer. STRIP_INIT sets the strips up and becomes
// STRIP.
enum {
    LAYER_TILED = 1,
    LAYER_REFLECT = 2,
    LAYER_WARP = 3,
    LAYER_WAVE = 4,
    LAYER_STRIP_INIT = 5,
    LAYER_STRIP = 6
};

// BgLayer.flags bits.
#define BG_FLASH 0x1            // on any layer, flashes the three
#define BG_NO_CAMERA_SCROLL 0x4 // does not scroll with the camera's yaw
#define BG_AUTO_SCROLL 0x8      // scrolls with the frame count and the yaw
#define BG_BOB 0x10
#define BG_PITCH_SCROLL 0x20 // moves in y with the camera's pitch
#define BG_NO_REPEAT_Y 0x40  // TiledLayerDraw does not repeat it in y

// Game state block, 0x578 bytes (g_TextStrings follows it), which the scripts
// read and write as words (op 0x59). Its first 50 words are cleared only at
// boot; the 250 from `levelFlags` on last a level and the 50 from `unk4B0` on a
// life of Wex (script_globals.h). `difficulty` is word 9: the code only tests
// it against DIFFICULTY_EASY, and per Ghidra the options menu's script stores 0
// or 1 (hard) in it.
//
// `lives` counts the one being played, which the HUD does not. `gears` are the
// EXTRA_LIFE pickups the results screen calls gears collected. `rigEnergy` runs
// the Rig's beam, up to `rigEnergyMax` (500 to 1000, where the beam turns red:
// `rigRedBeam`); `rigEnergyPickups` are the pickups HudStatsUpdate has yet to
// add to both.
//
// `continues` are those left. `stage` is the stage of the level select being
// played, or STAGE_NONE: back there its script takes it as won and, if it is
// the last of `stagesUnlocked`, unlocks one more. GameMain fills `resultGears`
// and `resultTorture`, 0 to 99, for the results screen. `levelEnd` ends the
// level: the iris closes and GameMain goes on to `nextLevel`. `levelResult`
// says what comes first: the ride code sets LEVEL_RESULT_CONTINUE with no life
// left, and LevelLoad LEVEL_RESULT_RESULTS for the levels with
// LEVEL_ENTRY_RESULTS.
//
// `irisRequest` asks IrisTransitionTick for IRIS_CLOSE or IRIS_OPEN, and is
// IRIS_NONE once that is done; `irisNotOpen` is set from a close to the end of
// the next opening. `pauseFlags` has PAUSE_MENU while the pause menu is open
// (it also opens when pad 0 is missing or not supported) and PAUSE_REQUESTED
// for the pause asked for through `pauseRequest`, which cross or triangle ends.
// `padStatus` is pad 0's, and `buttonMap` picks its button map (PadRead).
//
// `enemyCount` is how many enemies the level's spawn points hold
// (SpawnPointsInit) and `enemiesKilled` how many the enemies' scripts have
// counted as killed; GameMain makes the results percentage of them.
// `spawnCenter` is an entity around which the spawn points are active, which
// class CRYSTAL's script sets to itself. `gearsInLevel` adds 1 per EXTRA_LIFE
// spawn point of variant 0, 5 per CRATEV and 10 per CRATEX; nothing found reads
// it.
//
// `checkpointReached` is set by the checkpoints' script (class CONTINUE09);
// Wex's script tests it after a respawn, to wait for the checkpoint's
// animation.
//
// Wex's script sets `walking` to 1 while he walks (a crate that lands then is
// silent, unless the Rig holds it), `rigSwinging` while he hangs from the Rig
// and `mountClass` to the class of the creature he rides (HENRY, BEAST).
// `playerCondition`, which the enemies' scripts test, is 0 in normal play, 1
// after a respawn, 2 while he spins in state 0x20, 3 knocked down by a fall or
// a hit, 4 on a GOODBIKE, -1 and -2 as he dies and -3 in the branch of WEX at
// 0x2A80, which he can leave by a ledge. `pokkitFlags` has 0x2 from the class
// POKKIT and 0x1 from Wex's button while that is set. `testDistance` is the
// distance the last ScriptOpIfDropDistance or ScriptOpIfPathEndDistance
// measured.
//
// `liveBombs` counts the grenades (BEAMBOX) thrown and the NITROs the Rig let
// go, until they have blown up. Meanwhile the enemies' scripts run or hide from
// them. `cullHolds` counts the same, for ENTITY_HOLD_CULL.
//
// `footstepSurface` picks the footstep sounds, 3 + 4 * surface on: the FOOTSTEP
// actors' script sets it to the id of their spawn point. A footstep sets
// `footstepTimer` to 2, which Wex's script counts down and those of LUCIE and
// SPLASH test. `chaseSpeedZ` is the z speed of Karn's chase, which only that
// level's scripts (block 120) write.
//
// Only scripts use the rest.
//
// Wex's script sets `landed` for a moment as he lands (2 as he is hurt). After
// a fall of 5000 it also sets `landedHard`, or of 9000 `landedKnockdown`.
// SPLASH sizes its rings by them.
//
// Wex's script sets `jumping` while he jumps, and `debugFlying` while he flies
// with L2 (`debugFly`), when enemies and mounts leave him alone. It sets
// `caughtInGenx`, which stops the GENX, from the time one grinds him up to his
// respawn. `checkpointRespawn` is 1 while he waits, hidden, for the checkpoint
// to bring him back and 2 while it does.
//
// `barrierSide` is the variant of the last BARRIER Wex touched: a SPIKEFLR
// throws him left with 1 and right with 2. `crystalDead` is set once Crystal
// has died (level 10), which kills Wex too. `podmacsBroken` has a bit for each
// PODMAC*: once it has 0x7, DIZZY starts and BEAST can blow it up. `pokkitAmmo`
// starts at 99 and nothing takes any.
//
// `menuScreen` is the screen of the main menu being shown (block 29), 0 for the
// first. `menuFlags` has 0x1 once the card was looked for at boot and 0x2 from
// a new stage to the offer to save it.
//
// `helpCounts` is for the hints of class HELP. Each thing it gives a hint about
// has two bits, and above them one for a hint given or not needed: the beam let
// go too soon (0x3), a death on spikes (0x30), a hit by a GRUNT_MISSILE (0x300)
// and a GEARGUY let go unhurt (0x3000). GOODBIKE sets its 0x10000.
typedef struct {
    s32 unk0;                    /* 0x000 */
    s32 nextLevel;               /* 0x004 */
    s32 continues;               /* 0x008 */
    s32 lives;                   /* 0x00C */
    s32 sfxVolume;               /* 0x010 */
    s32 musicVolume;             /* 0x014 */
    s32 stagesUnlocked;          /* 0x018 */
    s32 helpCounts;              /* 0x01C */
    u8 pad20[0x4];               /* 0x020 */
    s32 difficulty;              /* 0x024 */
    s32 buttonMap;               /* 0x028 */
    s32 vibrationOn;             /* 0x02C */
    s32 irisRequest;             /* 0x030 */
    s32 prevLevel;               /* 0x034 */
    u8 pad38[0x4];               /* 0x038 */
    s32 menuResetTimer;          /* 0x03C */
    s32 idleTimer;               /* 0x040 */
    s32 padStatus;               /* 0x044 */
    s32 levelResult;             /* 0x048 */
    s32 menuFlags;               /* 0x04C */
    s32 stage;                   /* 0x050 */
    s32 resultGears;             /* 0x054 */
    s32 resultTorture;           /* 0x058 */
    s32 irisNotOpen;             /* 0x05C */
    s32 padPresentTimer;         /* 0x060 */
    s32 language;                /* 0x064 */
    u8 pad68[0x60];              /* 0x068 */
    s32 levelFlags;              /* 0x0C8 */
    u8 padCC[0x18];              /* 0x0CC */
    s32 weapon;                  /* 0x0E4 */
    struct Entity* rigHeldActor; /* 0x0E8 */
    s32 rigCableDist;            /* 0x0EC */
    s32 idleDemoOn;              /* 0x0F0 */
    s32 missiles;                /* 0x0F4 */
    s32 grenades;                /* 0x0F8 */
    s32 gearsInLevel;            /* 0x0FC */
    s32 gears;                   /* 0x100 */
    s32 debugFly;                /* 0x104 */
    struct Entity* spawnCenter;  /* 0x108 */
    s32 levelDone;               /* 0x10C */
    s32 levelEnd;                /* 0x110 */
    s32 levelEnding;             /* 0x114 */
    u8 pad118[0x8];              /* 0x118 */
    s32 landed;                  /* 0x120 */
    s32 landedHard;              /* 0x124 */
    s32 landedKnockdown;         /* 0x128 */
    s32 walking;                 /* 0x12C */
    s32 footstepTimer;           /* 0x130 */
    s32 jumping;                 /* 0x134 */
    u8 pad138[0x1A8];            /* 0x138 */
    s32 rigEnergy;               /* 0x2E0 */
    s32 rigEnergyMax;            /* 0x2E4 */
    s32 rigRedBeam;              /* 0x2E8 */
    s32 checkpointRespawn;       /* 0x2EC */
    s32 checkpointReached;       /* 0x2F0 */
    u8 pad2F4[0x4];              /* 0x2F4 */
    s32 liveBombs;               /* 0x2F8 */
    s32 cullHolds;               /* 0x2FC */
    s32 rideConfig;              /* 0x300 */
    s32 pauseRequest;            /* 0x304 */
    s32 pauseFlags;              /* 0x308 */
    s32 missileAmmo;             /* 0x30C */
    s32 homingAmmo;              /* 0x310 */
    s32 caughtInGenx;            /* 0x314 */
    s32 menuScreen;              /* 0x318 */
    s32 testDistance;            /* 0x31C */
    s32 mountClass;              /* 0x320 */
    s32 rigSwinging;             /* 0x324 */
    s32 cameraFlags;             /* 0x328 */
    s32 debugFlags;              /* 0x32C */
    s32 podmacsBroken;           /* 0x330 */
    BgLayer bgLayers[3];         /* 0x334 */
    s32 chaseSpeedZ;             /* 0x3B8 */
    s32 debugFlying;             /* 0x3BC */
    s32 pokkitFlags;             /* 0x3C0 */
    s32 pokkitAmmo;              /* 0x3C4 */
    u8 pad3C8[0x4];              /* 0x3C8 */
    s32 crystalDead;             /* 0x3CC */
    u8 pad3D0[0x4];              /* 0x3D0 */
    s32 playerCondition;         /* 0x3D4 */
    s32 flashAddR;               /* 0x3D8 */
    s32 flashAddG;               /* 0x3DC */
    s32 flashAddB;               /* 0x3E0 */
    s32 flashSubR;               /* 0x3E4 */
    s32 flashSubG;               /* 0x3E8 */
    s32 flashSubB;               /* 0x3EC */
    s32 footstepSurface;         /* 0x3F0 */
    u8 pad3F4[0x4];              /* 0x3F4 */
    s32 enemiesKilled;           /* 0x3F8 */
    s32 enemyCount;              /* 0x3FC */
    u8 pad400[0xB0];             /* 0x400 */
    s32 unk4B0;                  /* 0x4B0 */
    u8 pad4B4[0x2C];             /* 0x4B4 */
    s32 rigSparkTimer;           /* 0x4E0 */
    s32 leverState;              /* 0x4E4 */
    s32 rigEnergyPickups;        /* 0x4E8 */
    s32 barrierSide;             /* 0x4EC */
    u8 pad4F0[0x4];              /* 0x4F0 */
    s32 warpId;                  /* 0x4F4 */
    s32 firedWeapon;             /* 0x4F8 */
    u8 pad4FC[0x7C];             /* 0x4FC */
} ScriptGlobalVars;

// ScriptGlobalVars.levelFlags bits. The script of class STARTUP_CODE sets them
// as a level starts, that of MIDBOSS BOSS_BAR_TOP and NO_LOOK, and GameMain
// LEVEL_FLAG_NO_RESULTS after a recording or replay. No script found sets
// WAVE_GRIDS, SKY or DEFAULT_BUTTONS. With LOOK_BY_DEPTH, Up and Down do not
// move the camera, and with CAMERA_NO_LEAD or CAMERA_NO_X_TRACK its height
// follows its depth offset.
#define LEVEL_FLAG_WAVE_GRIDS 0x1  // WaveGridsUpdateDraw
#define LEVEL_FLAG_CAMERA_SWAY 0x2 // CameraSwayTick
#define LEVEL_FLAG_SKY 0x4         // LevelLoad creates an actor of class SKY1
#define LEVEL_FLAG_NO_LOOK 0x8     // Up and Down do not move the camera
#define LEVEL_FLAG_NO_PAUSE_MENU 0x10
#define LEVEL_FLAG_NO_HUD 0x20
#define LEVEL_FLAG_GREEN_DROPS 0x40 // SpawnGreenDrop
#define LEVEL_FLAG_NO_PAUSE_CODES 0x80
#define LEVEL_FLAG_NO_STEP_QUAKE 0x100 // BEAST's steps do not shake the camera
#define LEVEL_FLAG_RIDE_HUD 0x200      // RideHudDraw
#define LEVEL_FLAG_BOSS_BAR_TOP 0x400  // the boss's bar goes at the top
#define LEVEL_FLAG_LOOK_BY_DEPTH 0x800
#define LEVEL_FLAG_DEFAULT_BUTTONS 0x1000 // ignores vars.buttonMap
#define LEVEL_FLAG_NO_RESULTS 0x2000 // to the main menu, not the results screen
#define LEVEL_FLAG_CAMERA_BOB 0x4000 // CameraBobTick

// ScriptGlobalVars.pauseFlags bits.
#define PAUSE_MENU 0x1
#define PAUSE_REQUESTED 0x2

// ScriptGlobalVars.debugFlags bits; nothing found sets them.
#define DEBUG_ENTITY_BOXES 0x1
#define DEBUG_MODEL_BOXES 0x2
#define DEBUG_PATHS 0x4
#define DEBUG_WIREFRAME 0x8 // over DEBUG_GOURAUD
#define DEBUG_GOURAUD 0x10  // meshes without textures

// g_ScriptGlobals.vars.difficulty on easy (Ghidra's Wild9Difficulty EASY): the
// player, Wex, takes half damage (EntityApplyDamage).
#define DIFFICULTY_EASY 0

// ScriptGlobalVars.language.
enum {
    LANGUAGE_ITALIAN = 0,
    LANGUAGE_SPANISH = 1,
    LANGUAGE_ENGLISH = 2,
    LANGUAGE_GERMAN = 3,
    LANGUAGE_FRENCH = 4
};

// ScriptGlobalVars.levelResult: the screen between a level and `nextLevel`.
enum {
    LEVEL_RESULT_NONE = 0,
    LEVEL_RESULT_CONTINUE = 1, // the continue screen
    LEVEL_RESULT_RESULTS = 2   // the results screen
};

// ScriptGlobalVars.irisRequest. No enum: IRIS_RUNNING does not fit an int.
#define IRIS_NONE 0
#define IRIS_OPEN 1
#define IRIS_CLOSE (-1)
#define IRIS_RUNNING 0x80000000

// ScriptGlobalVars.padStatus.
enum {
    PAD_STATUS_DIGITAL = 0,
    PAD_STATUS_ANALOG = 1,
    PAD_STATUS_UNSUPPORTED = 2,
    PAD_STATUS_MISSING = 3
};

// ScriptGlobalVars.stage: no stage of the level select is being played.
#define STAGE_NONE (-1)

// ScriptOpGlobalVar, ScriptOpIfGlobal and ScriptOpIfGlobalMask index it as
// words. Their bound check (`sltiu 0x15F`) lets index 0x15E through, one word
// past the 0x578 bytes that ScriptGlobalsClearLife and g_TextStrings delimit.
typedef union {
    ScriptGlobalVars vars; /* 0x000 */
    s32 words[0x15E];      /* 0x000 */
} ScriptGlobals;

#endif
