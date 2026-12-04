// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_DECOMP_H
#define WILD9_DECOMP_H

#include "types.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

#ifndef NULL
#define NULL ((void*)0)
#endif

// Screen parameters, set by func_8001ED9C(width, height): `unk0`/`unk2`
// the size, `unk4`/`unk6` its half (the GTE geometry offset), `unkC`/`unkE`
// the last pixel (func_8001C470 clips against them), `unk1C` the projection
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

// True when `addr` is neither in the scratchpad (0x1F800000..0x1F8003FF) nor
// in main RAM (0x80000000..0x80200000). func_80017F00, func_80018D98 and
// func_80018E14 count such pointers in D_80077558 instead of using them.
#define IS_BAD_PTR(addr)                                                       \
    ((addr) <= 0x1F7FFFFFU || (u32)((addr) + 0xE07FFC00) <= 0x607FFBFFU ||     \
     (addr) > 0x80200000U)

// The game's abs() calls are expanded inline (bgez, negu), which -fno-builtin
// would turn into calls. It evaluates `x` once: `x >= 0 ? x : -x` written on a
// difference folds into two subtractions and a branch (func_8003F558).
#define ABS(x) __builtin_abs(x)

// Draw and display environments of one frame: D_8007D2C0 holds two
// (func_8001ED9C fills them with SetDefDrawEnv and SetDefDispEnv),
// func_8001F010 points D_80077948 to the current one and func_800100CC puts
// D_80077978 on the GPU.
typedef struct {
    DRAWENV draw; /* 0x00 */
    DISPENV disp; /* 0x5C */
} D_8007D2C0_Env;

// Turns on the background clear of the current draw environment, in the
// colour D_800774DC..D_800774DE; func_80013774, func_80013CA0,
// func_800143BC and func_800148CC repeat these four stores.
#define SET_BG_COLOR()                                                         \
    D_80077948->draw.isbg = 1;                                                 \
    D_80077948->draw.r0 = D_800774DC;                                          \
    D_80077948->draw.g0 = D_800774DD;                                          \
    D_80077948->draw.b0 = D_800774DE

// Level descriptor, 0xF0 bytes: D_8006F8B4, D_8006F9A4, D_8006FA94 and
// D_8006FB84; D_80077A44 points to the current one.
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

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_8007C100_Entry;

// Header of a level chunk (func_8001FD54): the tag is four ASCII characters
// ("MES2", "FAC2", ...) and `count` the number of records that follow.
typedef struct {
    u32 tag;      /* 0x00 */
    u16 count;    /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
    s32 size;     /* 0x08 */
} func_8001FD54_Chunk;

// VDAT chunk: an image func_8001FD54 loads into VRAM with LoadImage.
typedef struct {
    u16 w;         /* 0x00 */
    u8 pad2[0x2];  /* 0x02 */
    u16 h;         /* 0x04 */
    u8 pad6[0x2];  /* 0x06 */
    u32 pixels[1]; /* 0x08 */
} func_8001FD54_Vdat;

// FAC2 chunk face, 0x20 bytes: a textured triangle. func_8001FD54 moves its
// texture coordinates, CLUT and texture page to where the VDAT image was
// loaded. Bit 0 of `flags` marks a quad (func_8001FD54_Quad).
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
} func_8001FD54_Face;

// FAC2 quad, 0x28 bytes: a face followed by its fourth vertex.
typedef struct {
    func_8001FD54_Face tri; /* 0x00 */
    u8 pad20[0x6];          /* 0x20 */
    u8 u3;                  /* 0x26 */
    u8 v3;                  /* 0x27 */
} func_8001FD54_Quad;

// Mesh of a MES2 chunk. func_8001F9D0 links it into the list D_80077968,
// D_8007ADA0 indexes the meshes of the world, and func_8001FD54 attaches the
// FAC2 and MRG2 chunks that follow it. func_8001AB20 draws it (from
// func_8001A120, and as Entity.data from func_8001B0AC): `unkA` primitives of
// 0x34 bytes, and the two corners func_8001BE00 draws as a box.
typedef struct D_80077968_Node {
    struct D_80077968_Node* next; /* 0x00 */
    u8* unk4;                     /* 0x04 */
    u16 unk8;                     /* 0x08 */
    u16 unkA;                     /* 0x0A */
    u8 padC[0x2];                 /* 0x0C */
    u16 unkE;                     /* 0x0E */
    func_8001FD54_Face* faces;    /* 0x10 */
    u8 pad14[0x4];                /* 0x14 */
    u8* mrg;                      /* 0x18 */
    SVECTOR unk1C;                /* 0x1C */
    SVECTOR unk24;                /* 0x24 */
} D_80077968_Node;

// INST chunk record, 0x24 bytes: an instance of the world mesh
// D_8007ADA0[mesh] (func_8001FD54, func_8002096C, func_8001A120). Laid out
// as a MATRIX with `mesh` in its padding: func_8001A120 rotates the columns
// of `unk0` and adds `unk14` to the translation.
typedef struct {
    s16 unk0[3][3]; /* 0x00 */
    s16 mesh;       /* 0x12 */
    s32 unk14[3];   /* 0x14 */
    s32 unk20;      /* 0x20 */
} func_8001FD54_Inst;

// Halfword func_80024D94 also reads by bytes: it takes the sign from bit 7 of
// `byte[1]` (`lbu 0x1`, `srl 7`) and the low 15 bits from `half`.
typedef union {
    s16 half;   /* 0x0 */
    u8 byte[2]; /* 0x0 */
} func_80024D94_Half;

// Third argument of func_80025304, 0x10 bytes: `unk0` and `unk1` are copied
// into the record it adds; `unk4..unk8` and `unkA..unkE` are subtracted from
// and added to the position to give the two corners.
typedef struct {
    u8 unk0;                 /* 0x00 */
    u8 unk1;                 /* 0x01 */
    u8 unk2;                 /* 0x02 */
    u8 unk3;                 /* 0x03 */
    func_80024D94_Half unk4; /* 0x04 */
    func_80024D94_Half unk6; /* 0x06 */
    func_80024D94_Half unk8; /* 0x08 */
    s16 unkA;                /* 0x0A */
    s16 unkC;                /* 0x0C */
    s16 unkE;                /* 0x0E */
} func_80025304_Arg;

// Spot record of a func_8001FD54_KxpsEntry, 0xC bytes: func_80024FD0 copies
// `unk0` to EntityData.unk334[i].unk0 and rotates `unk2` into its `unk4`.
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 pad1[0x1]; /* 0x01 */
    s16 unk2[3];  /* 0x02 */
    u8 pad8[0x4]; /* 0x08 */
} func_80024FD0_Spot;

// 16 byte key of one part in an animation frame (func_8002461C): the matrix
// builders func_80024328 and func_80024398 read `unk1` as a compressed 3x3
// rotation (`lb 0x1..0x9`), func_8002455C and func_80024578 `unkA` as a
// translation (`lh 0xA..0xE`); bit 0 of `unk0` sets bit 1 of the part's
// `unkC`.
typedef struct {
    u8 unk0;     /* 0x00 */
    s8 unk1[9];  /* 0x01 */
    s16 unkA[3]; /* 0x0A */
} func_8002461C_Key;

// First word of a func_8001FD54_KxpsEntry: `byte[0]` selects how
// func_8002461C blends the keys of the neighbouring frames (bits 1, 4, 8,
// 0x10), `byte[2]` counts the boxes and `byte[3]` the spots; func_80024FD0
// tests both counts at once through `word` (`lw`, `& 0xFFFF0000`).
typedef union {
    u32 word;   /* 0x0 */
    u8 byte[4]; /* 0x0 */
} func_8001FD54_KxpsHead;

// KXPS chunk entry, one animation frame: func_8001FD54 turns its three
// offsets into pointers; `unk4` holds the keys of the object's parts, one per
// child (func_8002461C), `unk8` and `unkC` the boxes and spots func_80024FD0
// adds. EntityData.unk18 points to the current one.
typedef struct {
    func_8001FD54_KxpsHead unk0; /* 0x00 */
    func_8002461C_Key* unk4;     /* 0x04 */
    func_80025304_Arg* unk8;     /* 0x08 */
    func_80024FD0_Spot* unkC;    /* 0x0C */
} func_8001FD54_KxpsEntry;

// KXPS chunk record, one animation: `count` frames follow the header.
// EntityData.unk10 is the object type's table of them, `unk14` the current.
typedef struct {
    u16 unk0;                           /* 0x00 */
    u16 count;                          /* 0x02 */
    func_8001FD54_KxpsEntry entries[1]; /* 0x04 */
} func_8001FD54_Kxps;

// CLNK chunk record, 8 bytes: flags, then the animation (`unk2`) and the
// frame (`unk4`) func_80017C84 links to.
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 pad1;      /* 0x01 */
    u16 unk2;     /* 0x02 */
    u16 unk4;     /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
} func_8001FD54_Clnk;

// 0x48 byte record of the table at +0x98 of func_80028B98's level data, one
// per object type; func_80028B98 copies its first members into the
// EntityData it builds and points the three ScriptCtx `unk54` to it.
typedef struct {
    u16 unk0;      /* 0x00 */
    u16 unk2;      /* 0x02 */
    u16 unk4;      /* 0x04 */
    u16 unk6;      /* 0x06 */
    u16 unk8;      /* 0x08 */
    u8 unkA;       /* 0x0A */
    u8 padB[0x1];  /* 0x0B */
    u16 unkC;      /* 0x0C */
    u16 unkE;      /* 0x0E */
    u16 unk10;     /* 0x10 */
    u8 unk12;      /* 0x12 */
    u8 pad13[0x1]; /* 0x13 */
    s16 unk14;     /* 0x14 */
    s16 unk16;     /* 0x16 */
    s16 unk18;     /* 0x18 */
    s16 unk1A;     /* 0x1A */
    s16 unk1C;     /* 0x1C */
    s16 unk1E;     /* 0x1E */
    s16 unk20;     /* 0x20 */
    s16 unk22;     /* 0x22 */
    s16 unk24;     /* 0x24 */
    s16 unk26;     /* 0x26 */
    s16 unk28;     /* 0x28 */
    s16 unk2A;     /* 0x2A */
    s16 unk2C;     /* 0x2C */
    s16 unk2E;     /* 0x2E */
    s16 unk30;     /* 0x30 */
    s16 unk32;     /* 0x32 */
    s16 unk34;     /* 0x34 */
    s16 unk36;     /* 0x36 */
    s16 unk38;     /* 0x38 */
    u16 unk3A;     /* 0x3A */
    u16 unk3C;     /* 0x3C */
    u16 unk3E;     /* 0x3E */
    u16 unk40;     /* 0x40 */
    u16 unk42;     /* 0x42 */
    u16 unk44;     /* 0x44 */
    u16 unk46;     /* 0x46 */
} func_80028B98_Rec;

// ENT2 chunk header (func_80028934): `unk2` is the object type's slot in
// D_8007CDD8 (below 0xF0) and `unk0` its count of meshes (at most 0x20).
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 pad1[0x1]; /* 0x01 */
    u16 unk2;     /* 0x02 */
} func_80028934_Data;

// Object type of an ENT2 chunk, 0xA4 bytes: func_80028934 allocates it in
// D_8007CDD8 at the index in `unk0`. func_8001FD54 attaches the chunks that
// follow it; func_80028B28 returns its `vcib` records (0x48 bytes each).
typedef struct {
    s32 unk0;                         /* 0x00 */
    s32 unk4;                         /* 0x04 */
    D_80077968_Node* meshes[0x20];    /* 0x08 */
    func_8001FD54_Kxps** kxps;        /* 0x88 */
    s32 kxpsCount;                    /* 0x8C */
    u8* vca;                          /* 0x90 */
    s32 vcibCount;                    /* 0x94 */
    func_80028B98_Rec* vcib;          /* 0x98 */
    struct func_8003ABF4_Node* unk9C; /* 0x9C */
    s32 unkA0;                        /* 0xA0 */
} D_8007CDD8_Ent;

// 12-byte entry of D_8007C2D8, a VRAM area: bit 1 of `flags` marks it used
// (func_800211E0 allocates it), bit 0 keeps it across func_80021120.
typedef struct {
    s32 flags; /* 0x00 */
    RECT unk4; /* 0x04 */
} D_8007C2D8_Entry;

// Billboard sprite drawn by func_80026B20: a frame of a texture sheet.
typedef struct func_80026B20_Frame {
    u8 u0;     /* 0x00 */
    u8 v0;     /* 0x01 */
    u16 clut;  /* 0x02 */
    u8 u1;     /* 0x04 */
    u8 v1;     /* 0x05 */
    u16 tpage; /* 0x06 */
    s16 x0;    /* 0x08 */
    s16 y0;    /* 0x0A */
    s16 x1;    /* 0x0C */
    s16 y1;    /* 0x0E */
    s32 flags; /* 0x10 */
    u16 unk14; /* 0x14 */
    u16 unk16; /* 0x16 */
    u16 unk18; /* 0x18 */
    u16 unk1A; /* 0x1A */
} func_80026B20_Frame;

// Sprite sheet registered in D_8007C8C0 at the slot in `unk0`
// (func_800262F8); `unk4` frames follow at `frames`.
typedef struct func_80026B20_Sheet {
    s32 unk0;                      /* 0x00 */
    s32 unk4;                      /* 0x04 */
    RECT unk8;                     /* 0x08 */
    u16 unk10;                     /* 0x10 */
    u16 unk12;                     /* 0x12 */
    func_80026B20_Frame frames[1]; /* 0x14 */
} func_80026B20_Sheet;

// 8-byte entry of D_8007C8C0 (0xA0 entries): a sprite sheet func_800262F8
// registers and the counter func_80026340 advances up to the sheet's `unk4`.
typedef struct {
    func_80026B20_Sheet* obj; /* 0x0 */
    s32 count;                /* 0x4 */
} D_8007C8C0_Entry;

// 0x14 byte entry of D_8007B8C8 (50 of them, D_800777CC in use): a string
// func_80025E3C copies into the D_800778F0 buffer (`unk0` points to it) and
// func_80025CE8 draws one character at a time with func_800259E0 (which puts
// `x`, `y` in the POLY_GT4 corners). `unkC` (below 9) selects an entry of
// D_8006E448, `unk10` a slot of D_8007C8C0.
typedef struct {
    u8* unk0;  /* 0x00 */
    s32 x;     /* 0x04 */
    s32 y;     /* 0x08 */
    u32 unkC;  /* 0x0C */
    s32 unk10; /* 0x10 */
} D_8007B8C8_Entry;

// 0x10 byte entry of D_8006E448 (9 of them, D_8006E4C8 is the last): the four
// vertex colours func_800259E0 copies into the rgb0..rgb3 words of a
// POLY_GT4 (`lw 0x0..0xC`, `sw 0x4/0x10/0x1C/0x28`).
typedef struct {
    u32 rgb[4]; /* 0x00 */
} D_8006E448_Entry;

// Word at D_80077B14_Node + 0x50. func_800306DC stores in it, depending on its
// spawn mode, the Entity it was given, an angle or a descriptor pointer;
// func_800301FC passes it on as an angle, func_8003023C as a descriptor.
typedef union {
    void* ptr; /* 0x00 */
    s32 val;   /* 0x00 */
} D_80077B14_Arg;

// Colour word of a D_800278E0_Sprite (+0x08); func_80026B20 stores `word`
// over the primitive's rgb and code (setRGBC0).
typedef union {
    struct {
        u8 r;    /* 0x00 */
        u8 g;    /* 0x01 */
        u8 b;    /* 0x02 */
        s8 unk3; /* 0x03 */
    } c;
    s32 word; /* 0x00 */
} D_80077B14_Rgb;

// Colour block of a D_80077B14_Node (+0x0C..+0x13). func_8002733C copies
// `color` to the sprite (lw 0xC, sw 0x8) and each frame adds step[i] to
// rgb[i], clamped to 0..255, walking both arrays with one pointer each;
// func_80030118 tests r, g and b at once (lw 0xC, and 0xFFFFFF). The word
// view keeps the union 4-aligned, so it spans 8 bytes and holds the node's
// u16 at +0x12 (`unk6`) too.
typedef union {
    struct {
        u8 r;       /* 0x00 */
        u8 g;       /* 0x01 */
        u8 b;       /* 0x02 */
        s8 step[3]; /* 0x03 */
        u16 unk6;   /* 0x06 */
    } c;
    u8 rgb[3];            /* 0x00 */
    D_80077B14_Rgb color; /* 0x00 */
} D_80077B14_Color;

// Sprite drawn by func_80026B20 (func_800278E0 binds it to a sheet). Particle
// nodes own one at D_80077B14_Node.sprite; func_8002733C copies the node's
// colour word into `unk8`.
typedef struct {
    s16 unk0;                   /* 0x00 */
    s16 unk2;                   /* 0x02 */
    s16 unk4;                   /* 0x04 */
    s16 unk6;                   /* 0x06 */
    D_80077B14_Rgb unk8;        /* 0x08 */
    u8 unkC;                    /* 0x0C */
    u8 unkD;                    /* 0x0D */
    u8 padE[0x2];               /* 0x0E */
    s32 unk10;                  /* 0x10 */
    u8 pad14[0x4];              /* 0x14 */
    func_80026B20_Sheet* unk18; /* 0x18 */
} D_800278E0_Sprite;

// 0x54-byte node of the pool D_80077B14 (built by func_80027944). Nodes move
// between the active list (head D_800779A0) and the free list (head
// D_80077980, linked through `next` only). func_80027AD8 and func_80027B64
// hand them out.
typedef struct D_80077B14_Node {
    struct D_80077B14_Node* prev;           /* 0x00 */
    struct D_80077B14_Node* next;           /* 0x04 */
    u16 index;                              /* 0x08 */
    u8 unkA;                                /* 0x0A */
    u8 unkB;                                /* 0x0B */
    D_80077B14_Color unkC;                  /* 0x0C */
    s32 unk14;                              /* 0x14 */
    s32 unk18;                              /* 0x18 */
    s32 unk1C;                              /* 0x1C */
    s32 unk20;                              /* 0x20 */
    s32 unk24;                              /* 0x24 */
    s32 unk28;                              /* 0x28 */
    s32 unk2C;                              /* 0x2C */
    s32 unk30;                              /* 0x30 */
    s32 unk34;                              /* 0x34 */
    s16 unk38;                              /* 0x38 */
    s16 unk3A;                              /* 0x3A */
    s16 unk3C;                              /* 0x3C */
    s16 unk3E;                              /* 0x3E */
    s16 unk40;                              /* 0x40 */
    s16 unk42;                              /* 0x42 */
    s32 unk44;                              /* 0x44 */
    D_800278E0_Sprite* sprite;              /* 0x48 */
    void (*unk4C)(struct D_80077B14_Node*); /* 0x4C */
    D_80077B14_Arg unk50;                   /* 0x50 */
} D_80077B14_Node;

// 0x114-byte record of D_8007BD18 (two of them: func_8003C1E4 and
// func_8003C9FC step 0x114 twice; func_800451E8 indexes it by
// EntityData.unk160). `unkC4[unk20]` is a ring of particle nodes whose
// offsets from D_8007BF40 sit in `unk24`.
typedef struct {
    s32 unk0;                   /* 0x00 */
    s32 unk4;                   /* 0x04 */
    s32 unk8;                   /* 0x08 */
    u8 padC[0x4];               /* 0x0C */
    s32 unk10;                  /* 0x10 */
    s32 unk14;                  /* 0x14 */
    s32 unk18;                  /* 0x18 */
    s32 unk1C;                  /* 0x1C */
    s32 unk20;                  /* 0x20 */
    s16 unk24[20][4];           /* 0x24 */
    D_80077B14_Node* unkC4[20]; /* 0xC4 */
} D_8007BD18_Slot;

// 0x14-byte entry of D_8006A308, indexed by obj+0x305 in func_80017580.
typedef struct D_8006A308_Entry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void (*unk10)(void*);
} D_8006A308_Entry;

// LINE_F3 packet as func_80010254 fills it: code 0x48, five words after the
// tag and the 0x55555555 terminator in `pad`. The colour and each xy pair are
// written as whole words.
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
    u32 xy0; /* 0x08 */
    u32 xy1; /* 0x0C */
    u32 xy2; /* 0x10 */
    u32 pad; /* 0x14 */
} func_80010254_Line;

// Screen point as the GTE stores it (`swc2 $14`): copied as one word,
// tested as two halves by func_8001C470.
typedef union {
    u32 word; /* 0x00 */
    struct {
        s16 x; /* 0x00 */
        s16 y; /* 0x02 */
    } v;
} func_8001C470_Xy;

// LINE_F2 packet as func_8001C4E8 fills it: code 0x40, both xy pairs copied
// as words.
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
    func_8001C470_Xy xy[2]; /* 0x08 */
} func_8001C4E8_Line;

// LINE_F4 packet as func_8001C40C fills it: code 0x4C, four xy pairs copied
// as words and the 0x55555555 terminator in `pad`.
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
    func_8001C470_Xy xy[4]; /* 0x08 */
    u32 pad;                /* 0x18 */
} func_8001C40C_Line;

struct Entity;

// Script interpreter state, 0x64 bytes (func_8004AF38 allocates and links
// it). func_8003BDAC runs the bytecode at `pc`, one D_8006E8C8 handler per
// opcode, while `unk58` counts frames to wait. The stream handlers address
// the words at `unk8` with an index read from the bytecode.
typedef struct ScriptCtx {
    struct ScriptCtx* next;   /* 0x00 */
    struct ScriptCtx* prev;   /* 0x04 */
    s32 unk8[15];             /* 0x08 */
    struct Entity* unk44;     /* 0x44 */
    u8* pc;                   /* 0x48 */
    u8* unk4C;                /* 0x4C */
    s32 unk50;                /* 0x50 */
    func_80028B98_Rec* unk54; /* 0x54 */
    s16 unk58;                /* 0x58 */
    s16 unk5A;                /* 0x5A */
    u8* unk5C;                /* 0x5C */
    u8* unk60;                /* 0x60 */
} ScriptCtx;

// Opcode of the script interpreter (D_8006E8C8, 0xBC entries): the handler
// func_8003BDAC calls with the stream past the opcode byte (it returns 0 to
// stop), and the size func_8003BF84 adds to skip the whole instruction.
typedef struct {
    s32 (*handler)(ScriptCtx*); /* 0x00 */
    s8 size;                    /* 0x04 */
    u8 pad5[0x3];               /* 0x05 */
} D_8006E8C8_Op;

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
// func_80019718_State + 0x8 (func_8002B8CC).
typedef union {
    u32 word;    /* 0x0 */
    u16 half[2]; /* 0x0 */
} HalfwordPair;

// Game object, 0x50 bytes (func_8001BC28 allocates it, func_8001BBE0 clears
// it). Objects sit in the 15 lists of D_80081218, linked through `next`.
// `data` points to a block whose layout depends on the kind of object:
// EntityData for those built by func_80028B98, D_800779AC_Data for the
// camera. func_80021520 builds the camera's matrix at `unk18`.
typedef struct Entity {
    struct Entity* prev;           /* 0x00 */
    struct Entity* next;           /* 0x04 */
    struct Entity* unk8;           /* 0x08 */
    HalfwordPair unkC;             /* 0x0C */
    void* data;                    /* 0x10 */
    struct D_80077B14_Node* unk14; /* 0x14 */
    MATRIX unk18;                  /* 0x18 */
    HalfwordPair unk38;            /* 0x38 */
    s16 unk3C;                     /* 0x3C */
    s16 unk3E;                     /* 0x3E */
    s16 unk40;                     /* 0x40 */
    s16 unk42;                     /* 0x42 */
    s32 unk44;                     /* 0x44 */
    s32 unk48;                     /* 0x48 */
    s32 unk4C;                     /* 0x4C */
} Entity;

// Data block of the camera object D_800779AC (0x6C bytes, func_8002142C).
typedef struct {
    s32 unk0;       /* 0x00 */
    s16 unk4;       /* 0x04 */
    s16 unk6;       /* 0x06 */
    s16 unk8;       /* 0x08 */
    s16 unkA;       /* 0x0A */
    s32 unkC;       /* 0x0C */
    s32 unk10;      /* 0x10 */
    s32 unk14;      /* 0x14 */
    s32 unk18;      /* 0x18 */
    s32 unk1C;      /* 0x1C */
    s32 unk20;      /* 0x20 */
    u8 pad24[0x18]; /* 0x24 */
    s32 unk3C[3];   /* 0x3C */
    s32 unk48[3];   /* 0x48 */
    s32 unk54[3];   /* 0x54 */
    s32 unk60[3];   /* 0x60 */
} D_800779AC_Data;

// ATX2 chunk record, 0x18 bytes: func_80020A8C moves its four points by the
// chunk's VRAM position; func_80020BA4 passes some of them to SetDrawMove.
typedef struct {
    u8 pad0[0x2]; /* 0x00 */
    u16 unk2;     /* 0x02 */
    u16 unk4;     /* 0x04 */
    u16 unk6;     /* 0x06 */
    u16 unk8;     /* 0x08 */
    u16 unkA;     /* 0x0A */
    u16 unkC;     /* 0x0C */
    u16 unkE;     /* 0x0E */
    u16 unk10;    /* 0x10 */
    u16 unk12;    /* 0x12 */
    u16 unk14;    /* 0x14 */
    u16 unk16;    /* 0x16 */
} D_80077BD8_Frame;

// ATX2 chunk, linked into the list D_80077BD8 by func_80020A8C.
typedef struct D_80077BD8_Atx {
    struct D_80077BD8_Atx* next; /* 0x00 */
    u8 unk4;                     /* 0x04 */
    u8 unk5;                     /* 0x05 */
    s16 unk6;                    /* 0x06 */
    s16 unk8;                    /* 0x08 */
    u16 unkA;                    /* 0x0A */
    s16 unkC;                    /* 0x0C */
    s16 unkE;                    /* 0x0E */
    s16 unk10;                   /* 0x10 */
    s16 unk12;                   /* 0x12 */
    D_80077BD8_Frame unk14[1];   /* 0x14 */
} D_80077BD8_Atx;

// Spawn point of the list D_8007768C, 0x30 bytes: func_8004B558 walks them
// as an array (stride 0x30) after the TRIG chunk header. `unkC` and `unkE`
// are the type and subtype passed to func_80028B98, and `unk8` the object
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
// first (func_8001FD54).
typedef struct {
    s32 unk0;               /* 0x00 */
    D_8007768C_Node* unk4;  /* 0x04 */
    u8 pad8[0x8];           /* 0x08 */
    D_8007768C_Node* unk10; /* 0x10 */
    u8 pad14[0x4];          /* 0x14 */
} D_8007768C_List;

// Block at EntityData + 0x190, passed on its own to func_80033908.
// One axis of the motion block at func_80033908_Obj + 0x4C (x, y, z):
// func_80017580 moves `unk14` by `unk10` and `unkC` within `unk8`, and adds
// `unk1C` when it places the object.
typedef struct {
    s32 unk0;  /* 0x00 */
    s32 unk4;  /* 0x04 */
    s32 unk8;  /* 0x08 */
    s32 unkC;  /* 0x0C */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 unk18; /* 0x18 */
    s32 unk1C; /* 0x1C */
} func_80033908_Axis;

// Record func_8001938C fills through its second argument (func_800351D4
// copies it to EntityData + 0x2A0).
typedef struct {
    u16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s32 unk8; /* 0x08 */
} func_8001938C_Out;

// One of the three 0xE byte blocks at EntityData + 0x24E (x, y, z; selected
// by the masks 1, 2 and 4 in func_80033C3C). func_80016AC8 initializes them
// with func_80016A9C; func_80016F64 passes each to func_80016D84, which reads
// every member with `lh` but `unk0` (`lhu`).
typedef struct {
    u16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
} func_80016A9C_Rec;

// Block at EntityData + 0x190, 0x13C bytes (up to EntityData.unk2CC):
// func_80028B98 passes its address to func_80016AC8, which initializes it up
// to offset 0x13A.
typedef struct {
    s32 unk0;                    /* 0x000 */
    s32 unk4;                    /* 0x004 */
    s32 unk8;                    /* 0x008 */
    s16 unkC;                    /* 0x00C */
    s16 unkE;                    /* 0x00E */
    s32 unk10;                   /* 0x010 */
    s32 unk14;                   /* 0x014 */
    s32 unk18;                   /* 0x018 */
    s32 unk1C;                   /* 0x01C */
    s32 unk20;                   /* 0x020 */
    s32 unk24;                   /* 0x024 */
    s16 unk28;                   /* 0x028 */
    s16 unk2A;                   /* 0x02A */
    s16 unk2C;                   /* 0x02C */
    s16 unk2E;                   /* 0x02E */
    s16 unk30;                   /* 0x030 */
    s16 unk32;                   /* 0x032 */
    s16 unk34;                   /* 0x034 */
    s16 unk36;                   /* 0x036 */
    s16 unk38;                   /* 0x038 */
    u16 unk3A;                   /* 0x03A */
    s16 unk3C;                   /* 0x03C */
    s16 unk3E;                   /* 0x03E */
    u16 unk40;                   /* 0x040 */
    s16 unk42;                   /* 0x042 */
    u8 unk44;                    /* 0x044 */
    s8 unk45;                    /* 0x045 */
    s16 unk46;                   /* 0x046 */
    s16 unk48;                   /* 0x048 */
    u8 pad4A[0x2];               /* 0x04A */
    func_80033908_Axis unk4C[3]; /* 0x04C */
    s32 unkAC;                   /* 0x0AC */
    s16 unkB0;                   /* 0x0B0 */
    s16 unkB2;                   /* 0x0B2 */
    s16 unkB4;                   /* 0x0B4 */
    s16 unkB6;                   /* 0x0B6 */
    s16 unkB8;                   /* 0x0B8 */
    s16 unkBA;                   /* 0x0BA */
    s16 unkBC;                   /* 0x0BC */
    func_80016A9C_Rec unkBE[3];  /* 0x0BE */
    s16 unkE8;                   /* 0x0E8 */
    s16 unkEA[3];                /* 0x0EA */
    s16 unkF0[3];                /* 0x0F0 */
    s16 unkF6[3];                /* 0x0F6 */
    s16 unkFC[3];                /* 0x0FC */
    s16 unk102[3];               /* 0x102 */
    s16 unk108[3];               /* 0x108 */
    s16 unk10E;                  /* 0x10E */
    func_8001938C_Out unk110;    /* 0x110 */
    s32 unk11C;                  /* 0x11C */
    struct Entity* unk120;       /* 0x120 */
    s32 unk124;                  /* 0x124 */
    s32 unk128;                  /* 0x128 */
    s32 unk12C;                  /* 0x12C */
    s32 unk130;                  /* 0x130 */
    s32 unk134;                  /* 0x134 */
    u16 unk138;                  /* 0x138 */
    u16 unk13A;                  /* 0x13A */
} func_80033908_Obj;

// Variable length list at func_80019718_Key.unk14 (func_8001FD54 relocates
// it from D_8007775C): `count`, then that many indexes into D_80077960, the
// world instances func_8001A120 draws for that key.
typedef struct {
    s16 count;    /* 0x00 */
    u16 index[1]; /* 0x02 */
} func_80019718_KeyList;

// Animation tables read by func_80019718.
typedef struct {
    s16 unk0;                     /* 0x00 */
    s16 unk2;                     /* 0x02 */
    s16 unk4;                     /* 0x04 */
    s16 unk6;                     /* 0x06 */
    s16 unk8;                     /* 0x08 */
    s16 unkA;                     /* 0x0A */
    s16 unkC;                     /* 0x0C */
    s16 unkE;                     /* 0x0E */
    s16 unk10;                    /* 0x10 */
    s16 unk12;                    /* 0x12 */
    func_80019718_KeyList* unk14; /* 0x14 */
} func_80019718_Key;

typedef struct {
    u8 unk0;    /* 0x00 */
    u8 unk1;    /* 0x01 */
    u8 unk2[2]; /* 0x02 */
    u16 unk4;   /* 0x04 */
    u16 unk6;   /* 0x06 */
    s16 unk8;   /* 0x08 */
    s16 unkA;   /* 0x0A */
    s16 unkC;   /* 0x0C */
    u8 unkE;    /* 0x0E */
    u8 unkF;    /* 0x0F */
    s32 unk10;  /* 0x10 */
    s32 unk14;  /* 0x14 */
    s32 unk18;  /* 0x18 */
    s32 unk1C;  /* 0x1C */
} func_80019718_Frame;

typedef struct {
    u16 unk0;                  /* 0x00 */
    u16 unk2;                  /* 0x02 */
    func_80019718_Frame* unk4; /* 0x04 */
    func_8001FD54_Clnk* unk8;  /* 0x08 */
    func_80019718_Key* unkC;   /* 0x0C */
} func_80019718_Anim;

// Block at EntityData + 0x2CC, 0x40 bytes: func_80018A28 copies it,
// func_80017F00 works on a copy, D_8007748C points to the player's.
typedef struct {
    func_80019718_Anim* unk0; /* 0x00 */
    func_80019718_Anim* unk4; /* 0x04 */
    HalfwordPair unk8;        /* 0x08 */
    s16 unkC;                 /* 0x0C */
    s16 unkE;                 /* 0x0E */
    s16 unk10;                /* 0x10 */
    u8 pad12[0x2];            /* 0x12 */
    s32 unk14;                /* 0x14 */
    s32 unk18;                /* 0x18 */
    s32 unk1C;                /* 0x1C */
    s32 unk20;                /* 0x20 */
    s32 unk24;                /* 0x24 */
    s32 unk28;                /* 0x28 */
    s32 unk2C;                /* 0x2C */
    s32 unk30;                /* 0x30 */
    s16 unk34;                /* 0x34 */
    s16 unk36;                /* 0x36 */
    u8 pad38[0x1];            /* 0x38 */
    u8 unk39;                 /* 0x39 */
    u8 unk3A[2];              /* 0x3A */
    s16 unk3C;                /* 0x3C */
    s16 unk3E;                /* 0x3E */
} func_80019718_State;

// Pose func_80019718 writes, 0x40 bytes (D_8007F6B0).
typedef struct {
    s32 unk0;      /* 0x00 */
    s32 unk4;      /* 0x04 */
    s32 unk8;      /* 0x08 */
    s32 unkC;      /* 0x0C */
    s32 unk10;     /* 0x10 */
    s32 unk14;     /* 0x14 */
    s32 unk18;     /* 0x18 */
    s16 unk1C;     /* 0x1C */
    s16 unk1E;     /* 0x1E */
    u16 unk20;     /* 0x20 */
    u8 pad22[0x2]; /* 0x22 */
    s32 unk24;     /* 0x24 */
    s32 unk28;     /* 0x28 */
    s32 unk2C;     /* 0x2C */
    s32 unk30;     /* 0x30 */
    s32 unk34;     /* 0x34 */
    s32 unk38;     /* 0x38 */
    s32 unk3C;     /* 0x3C */
} func_80019718_Out;

// Axis aligned box: func_80029E54 tests two for overlap, and the users of
// func_80027E24_Box take (min + max) / 2 as its centre.
typedef struct {
    s32 min[3]; /* 0x00 */
    s32 max[3]; /* 0x0C */
} func_80029E54_Aabb;

// Collision box at EntityData + 0x3DC (func_80027E24). The boxes of
// EntityData.unk314[i] are linked through `next` (func_8002DAD4).
typedef struct func_80027E24_Box {
    struct func_80027E24_Box* next; /* 0x00 */
    u8 unk4;                        /* 0x04 */
    u8 unk5;                        /* 0x05 */
    u8 unk6;                        /* 0x06 */
    u8 unk7;                        /* 0x07 */
    func_80029E54_Aabb unk8;        /* 0x08 */
} func_80027E24_Box;

// 0x10 byte entry of EntityData + 0x334, counted by EntityData.unk30C[5]
// (func_80043764).
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 pad1[0x3]; /* 0x01 */
    s32 unk4[3];  /* 0x04 */
} func_80043764_Spot;

// 0x80 byte point of func_8004C8F0_Obj. func_8004C4DC copies the player's
// animation state into `unk40` (func_80018A28) and steps it (func_80017F00).
typedef struct {
    s32 unk0;                  /* 0x00 */
    s32 unk4[3];               /* 0x04 */
    s32 unk10[3];              /* 0x10 */
    s32 unk1C[3];              /* 0x1C */
    u8 pad28[0x8];             /* 0x28 */
    s32 unk30;                 /* 0x30 */
    s32 unk34;                 /* 0x34 */
    u8 pad38[0x4];             /* 0x38 */
    s32 unk3C;                 /* 0x3C */
    func_80019718_State unk40; /* 0x40 */
} func_8004C8F0_Point;

// Trail drawn by func_8004C8F0, 0x101C bytes (func_8004C464 allocates it at
// EntityData + 0x3E4): a ring of 32 points starting at `unk0`.
typedef struct {
    s8 unk0;                       /* 0x00 */
    s8 unk1;                       /* 0x01 */
    s16 unk2;                      /* 0x02 */
    s32 unk4[3];                   /* 0x04 */
    s32 unk10;                     /* 0x10 */
    s32 unk14;                     /* 0x14 */
    s32 unk18;                     /* 0x18 */
    func_8004C8F0_Point unk1C[32]; /* 0x1C */
} func_8004C8F0_Obj;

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
// the frame (`unk0`, D_8007755C - D_800779DC) and the raw buttons (`unk4`)
// each time they change, and replays them.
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

// Heap block header, 0x14 bytes in front of the memory func_8001E7BC and
// func_8001E920 return. Blocks are linked in address order from D_80075F0C
// through `prev`/`next` and in the lists of D_8007D1B0 through `unk8`/`unkC`;
// func_8001E340 checks both pairs.
typedef struct D_80075F0C_Block {
    struct D_80075F0C_Block* prev; /* 0x00 */
    struct D_80075F0C_Block* next; /* 0x04 */
    struct D_80075F0C_Block* unk8; /* 0x08 */
    struct D_80075F0C_Block* unkC; /* 0x0C */
    s32 unk10;                     /* 0x10 */
} D_80075F0C_Block;

// D_8007B1B8, written by func_8001F0D4, func_8001F100 and func_8001F12C.
// func_8001F2D0 draws `unk2` as the half size of a textured quad (`unk8`,
// one per frame) centred on the screen and the four bars around it
// (`unk58`). The global is declared without a size: the ROM addresses it
// with lui/addiu.
typedef struct {
    u8 unk0;             /* 0x00 */
    u8 unk1;             /* 0x01 */
    s16 unk2;            /* 0x02 */
    s16 unk4;            /* 0x04 */
    s16 unk6;            /* 0x06 */
    POLY_FT4 unk8[2];    /* 0x08 */
    POLY_F4 unk58[2][4]; /* 0x58 */
} D_8007B1B8_Type;

// Block at EntityData + 0x3B4, 0x1C bytes: func_80018B7C compares two
// animation states and writes `unk10`..`unk18`, returning `unk10`.
typedef struct {
    struct Entity* unk0; /* 0x00 */
    struct Entity* unk4; /* 0x04 */
    s32 unk8;            /* 0x08 */
    s32 unkC;            /* 0x0C */
    s32 unk10;           /* 0x10 */
    s32 unk14;           /* 0x14 */
    s32 unk18;           /* 0x18 */
} func_80018B7C_Out;

// One parameter of a func_800306DC emitter. When its bit is set in the
// descriptor's random mask the value is base + func_8001F7EC(range + 1) *
// step, otherwise base.
typedef struct {
    s32 base;  /* 0x0 */
    s32 range; /* 0x4 */
    s32 step;  /* 0x8 */
} func_800306DC_Param;

// Particle emitter descriptor read by func_800306DC, 0x198 bytes
// (D_8006E594; func_8003023C passes one from a node). `params[i]` is used
// when bit i of `unk18C` is set (bit 25 covers params 25 to 27, bit 30
// params 28 to 30) and randomised by bit i of `unk190`. params[31] is the
// number of particles. func_800317A0 reads and writes the parameters as one
// array of words (`u.words[i * 3 + field]`).
typedef struct {
    union {
        func_800306DC_Param params[32]; /* 0x000 */
        s32 words[32 * 3];              /* 0x000 */
    } u;                                /* 0x000 */
    u32 unk180;                         /* 0x180 */
    s16 unk184;                         /* 0x184 */
    s8 unk186;                          /* 0x186 */
    s8 unk187;                          /* 0x187 */
    s8 unk188;                          /* 0x188 */
    u8 unk189;                          /* 0x189 */
    u8 pad18A[0x2];                     /* 0x18A */
    s32 unk18C;                         /* 0x18C */
    s32 unk190;                         /* 0x190 */
    s32 unk194;                         /* 0x194 */
} func_800306DC_Desc;

// Last element of the primitive buffer func_80032120 allocates after its
// POLY_FT4 frame pieces: a dark quad and the semi-transparent mode it uses.
typedef struct {
    POLY_F4 poly;  /* 0x00 */
    DR_TPAGE mode; /* 0x18 */
} func_80032120_Shade;

// List at EntityData.unk3F0 (count at unk3F4), copied from the object's
// template by func_80028B98; func_8003ABF4 walks it through `next`.
typedef struct func_8003ABF4_Node {
    struct func_8003ABF4_Node* next; /* 0x0 */
    u8 unk4;                         /* 0x4 */
    u8 pad5[0x3];                    /* 0x5 */
    s16 unk8;                        /* 0x8 */
    s16 unkA;                        /* 0xA */
    s16 unkC;                        /* 0xC */
    s16 unkE;                        /* 0xE */
    s16 unk10;                       /* 0x10 */
    s16 unk12;                       /* 0x12 */
} func_8003ABF4_Node;

// First argument of func_80018F0C (no caller in the ROM): a position in
// 20.12 fixed point at `unk20`/`unk28` and an angle at `unk34`.
typedef struct {
    u8 pad0[0x20]; /* 0x00 */
    s32 unk20;     /* 0x20 */
    u8 pad24[0x4]; /* 0x24 */
    s32 unk28;     /* 0x28 */
    u8 pad2C[0x8]; /* 0x2C */
    u16 unk34;     /* 0x34 */
} func_80018F0C_Obj;

// Data block of the objects func_80028B98 builds, 0x404 bytes or more.
// func_8004B070 runs its three scripts and then the list at `unk15C`
// (func_8004AF38 adds to it, func_8004AFA8 removes).
typedef struct {
    s32 unk0;                          /* 0x000 */
    HalfwordPair unk4;                 /* 0x004 */
    u8 unk8;                           /* 0x008 */
    u8 unk9;                           /* 0x009 */
    u16 unkA;                          /* 0x00A */
    u8 unkC;                           /* 0x00C */
    u8 padD[0x1];                      /* 0x00D */
    u16 unkE;                          /* 0x00E */
    func_8001FD54_Kxps** unk10;        /* 0x010 */
    func_8001FD54_Kxps* unk14;         /* 0x014 */
    func_8001FD54_KxpsEntry* unk18;    /* 0x018 */
    u8 unk1C;                          /* 0x01C */
    u8 unk1D;                          /* 0x01D */
    u8 pad1E[0x2];                     /* 0x01E */
    s32 unk20;                         /* 0x020 */
    s32 unk24;                         /* 0x024 */
    s32 unk28;                         /* 0x028 */
    s32 unk2C;                         /* 0x02C */
    ScriptCtx unk30;                   /* 0x030 */
    ScriptCtx unk94;                   /* 0x094 */
    ScriptCtx unkF8;                   /* 0x0F8 */
    ScriptCtx* unk15C;                 /* 0x15C */
    s32 unk160;                        /* 0x160 */
    s32 unk164;                        /* 0x164 */
    s32 unk168;                        /* 0x168 */
    s32 unk16C;                        /* 0x16C */
    s32 unk170;                        /* 0x170 */
    s32 unk174;                        /* 0x174 */
    u8 pad178[0x8];                    /* 0x178 */
    s32 unk180;                        /* 0x180 */
    u8 pad184[0xC];                    /* 0x184 */
    func_80033908_Obj unk190;          /* 0x190 */
    func_80019718_State unk2CC;        /* 0x2CC */
    s8 unk30C[8];                      /* 0x30C */
    func_80027E24_Box* unk314[8];      /* 0x314 */
    func_80043764_Spot unk334[8];      /* 0x334 */
    func_80018B7C_Out unk3B4;          /* 0x3B4 */
    struct Entity* unk3D0;             /* 0x3D0 */
    struct Entity* unk3D4;             /* 0x3D4 */
    struct Entity* unk3D8;             /* 0x3D8 */
    func_80027E24_Box* unk3DC;         /* 0x3DC */
    D_8007768C_Node* unk3E0;           /* 0x3E0 */
    func_8004C8F0_Obj* unk3E4;         /* 0x3E4 */
    s16 unk3E8;                        /* 0x3E8 */
    s16 unk3EA;                        /* 0x3EA */
    s16 unk3EC;                        /* 0x3EC */
    s16 unk3EE;                        /* 0x3EE */
    struct func_8003ABF4_Node* unk3F0; /* 0x3F0 */
    s32 unk3F4;                        /* 0x3F4 */
    s16 unk3F8;                        /* 0x3F8 */
    s16 unk3FA;                        /* 0x3FA */
    s32 unk3FC;                        /* 0x3FC */
    void (*unk400)(struct Entity*);    /* 0x400 */
} EntityData;

// Sets the three EntityData.unk190.unkB8..unkBC to `n` and resets unk24 and
// bit 7 of unk1C; the same five stores appear in 9 functions. A block, not a
// do-while (0), which changes func_80043764's code.
#define ENTITY_SET_UNKB8(data, n)                                              \
    {                                                                          \
        (data)->unk190.unkB8 = (n);                                            \
        (data)->unk190.unkBA = (n);                                            \
        (data)->unk190.unkBC = (n);                                            \
        (data)->unk1C &= 0x7F;                                                 \
        (data)->unk24 = 0;                                                     \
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

// 8 byte entry of D_8006E524 (six of them), indexed by EntityData.unk160:
// `unk0` is the type func_80028F50 spawns, `unk2` the index of a word of
// D_8007B350 (func_8002CFAC, func_8002D0A4).
typedef struct {
    u8 unk0;  /* 0x00 */
    u8 unk1;  /* 0x01 */
    u16 unk2; /* 0x02 */
    s32 unk4; /* 0x04 */
} D_8006E524_Entry;

// One of the three 0x2C byte records at D_8007B350 + 0x334 that
// func_80014CF0 walks (indexes 0..2, the same index as D_80069DEC).
typedef struct {
    s32 unk0;      /* 0x00 */
    s32 unk4;      /* 0x04 */
    s32 unk8;      /* 0x08 */
    s32 unkC;      /* 0x0C */
    s32 unk10;     /* 0x10 */
    s32 unk14;     /* 0x14 */
    s32 unk18;     /* 0x18 */
    s32 unk1C;     /* 0x1C */
    s32 unk20;     /* 0x20 */
    s32 unk24;     /* 0x24 */
    u8 pad28[0x4]; /* 0x28 */
} D_8007B350_Slot;

// Per slot state of func_80013224, one entry per D_8007B350_Slot.
typedef struct {
    s16 unk0; /* 0x00 */
    s8 unk2;  /* 0x02 */
    s8 unk3;  /* 0x03 */
} D_80069DEC_Entry;

// Screen sized quad and texture page func_80015DC8 allocates (0x20 bytes).
typedef struct {
    POLY_F4 poly;   /* 0x00 */
    DR_TPAGE tpage; /* 0x18 */
} func_80015DC8_Prim;

// One of the 12 points func_8002EF38 fills (two rings of 6): an SVECTOR, which
// func_8002F384 replaces in place by its projection (GTE SXY and SZ words).
typedef union {
    SVECTOR v; /* 0x00 */
    struct {
        s32 sxy; /* 0x00 */
        s32 sz;  /* 0x04 */
    } screen;    /* 0x00 */
} func_8002EF38_Point;

// Gouraud quad and its draw mode, 0x2C bytes, that func_8002F624 fills and
// links in the ordering table.
typedef struct {
    POLY_G4 poly;   /* 0x00 */
    DR_TPAGE tpage; /* 0x24 */
} func_8002F624_Prim;

// Look of the quads func_8002F624 draws: the texture page of the draw mode
// command (semi-transparency rate) and the four vertex colours.
typedef struct {
    u16 tpage;    /* 0x00 */
    u8 pad2[0x2]; /* 0x02 */
    u32 rgb[4];   /* 0x04 */
} func_8002F624_Style;

// Sprite and texture page func_800150B0 allocates (0x1C bytes) and links in
// the ordering table.
typedef struct {
    SPRT sprt;      /* 0x00 */
    DR_TPAGE tpage; /* 0x14 */
} func_800150B0_Prim;

// Six 0xE byte records func_80013624 fills from the sprite sheet of a
// D_8007B350_Slot and func_80013328 reads.
typedef struct {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
} D_8007BCC0_Entry;

// One of the 45 0x1C byte records of D_80069E1C, one per level, indexed by
// D_8007B350.vars.unk4 (func_80015224) or its copy `unk34` (func_8001576C).
// `unk0` lists the W9.CDD entries func_8001576C loads with func_8001FB98 (0
// none; 0x17 and -2 pick one by D_8007B350.vars.unk64), and func_80015224
// loads entry `unkC[D_8007B350.vars.unk64]`. `unk18` is a set of flags.
typedef struct {
    s16 unk0[6]; /* 0x00 */
    s16 unkC[6]; /* 0x0C */
    s32 unk18;   /* 0x18 */
} D_80069E1C_Entry;

// Game state block, 0x578 bytes (D_8007B8C8 follows it). func_800550DC clears
// its first 50 words (up to `unkC8`), func_80055100 the 250 words from `unkC8`
// on and func_80055138 the 50 words from `unk4B0` on.
typedef struct {
    s32 unk0;                  /* 0x000 */
    s32 unk4;                  /* 0x004 */
    s32 unk8;                  /* 0x008 */
    s32 unkC;                  /* 0x00C */
    s32 unk10;                 /* 0x010 */
    s32 unk14;                 /* 0x014 */
    s32 unk18;                 /* 0x018 */
    u8 pad1C[0x8];             /* 0x01C */
    s32 unk24;                 /* 0x024 */
    s32 unk28;                 /* 0x028 */
    s32 unk2C;                 /* 0x02C */
    s32 unk30;                 /* 0x030 */
    s32 unk34;                 /* 0x034 */
    u8 pad38[0x4];             /* 0x038 */
    s32 unk3C;                 /* 0x03C */
    s32 unk40;                 /* 0x040 */
    s32 unk44;                 /* 0x044 */
    s32 unk48;                 /* 0x048 */
    u8 pad4C[0x4];             /* 0x04C */
    s32 unk50;                 /* 0x050 */
    s32 unk54;                 /* 0x054 */
    s32 unk58;                 /* 0x058 */
    s32 unk5C;                 /* 0x05C */
    s32 unk60;                 /* 0x060 */
    s32 unk64;                 /* 0x064 */
    u8 pad68[0x60];            /* 0x068 */
    s32 unkC8;                 /* 0x0C8 */
    u8 padCC[0x18];            /* 0x0CC */
    s32 unkE4;                 /* 0x0E4 */
    struct Entity* unkE8;      /* 0x0E8 */
    s32 unkEC;                 /* 0x0EC */
    s32 unkF0;                 /* 0x0F0 */
    s32 unkF4;                 /* 0x0F4 */
    s32 unkF8;                 /* 0x0F8 */
    s32 unkFC;                 /* 0x0FC */
    s32 unk100;                /* 0x100 */
    s32 unk104;                /* 0x104 */
    struct Entity* unk108;     /* 0x108 */
    s32 unk10C;                /* 0x10C */
    s32 unk110;                /* 0x110 */
    s32 unk114;                /* 0x114 */
    u8 pad118[0x14];           /* 0x118 */
    s32 unk12C;                /* 0x12C */
    s32 unk130;                /* 0x130 */
    u8 pad134[0x1AC];          /* 0x134 */
    s32 unk2E0;                /* 0x2E0 */
    s32 unk2E4;                /* 0x2E4 */
    s32 unk2E8;                /* 0x2E8 */
    u8 pad2EC[0x4];            /* 0x2EC */
    s32 unk2F0;                /* 0x2F0 */
    u8 pad2F4[0x4];            /* 0x2F4 */
    s32 unk2F8;                /* 0x2F8 */
    s32 unk2FC;                /* 0x2FC */
    s32 unk300;                /* 0x300 */
    s32 unk304;                /* 0x304 */
    s32 unk308;                /* 0x308 */
    s32 unk30C;                /* 0x30C */
    s32 unk310;                /* 0x310 */
    u8 pad314[0x8];            /* 0x314 */
    s32 unk31C;                /* 0x31C */
    s32 unk320;                /* 0x320 */
    s32 unk324;                /* 0x324 */
    s32 unk328;                /* 0x328 */
    s32 unk32C;                /* 0x32C */
    u8 pad330[0x4];            /* 0x330 */
    D_8007B350_Slot unk334[3]; /* 0x334 */
    s32 unk3B8;                /* 0x3B8 */
    u8 pad3BC[0x4];            /* 0x3BC */
    s32 unk3C0;                /* 0x3C0 */
    u8 pad3C4[0x10];           /* 0x3C4 */
    s32 unk3D4;                /* 0x3D4 */
    s32 unk3D8;                /* 0x3D8 */
    s32 unk3DC;                /* 0x3DC */
    s32 unk3E0;                /* 0x3E0 */
    s32 unk3E4;                /* 0x3E4 */
    s32 unk3E8;                /* 0x3E8 */
    s32 unk3EC;                /* 0x3EC */
    s32 unk3F0;                /* 0x3F0 */
    u8 pad3F4[0x4];            /* 0x3F4 */
    s32 unk3F8;                /* 0x3F8 */
    s32 unk3FC;                /* 0x3FC */
    u8 pad400[0xB0];           /* 0x400 */
    s32 unk4B0;                /* 0x4B0 */
    u8 pad4B4[0x2C];           /* 0x4B4 */
    s32 unk4E0;                /* 0x4E0 */
    s32 unk4E4;                /* 0x4E4 */
    s32 unk4E8;                /* 0x4E8 */
    u8 pad4EC[0x8];            /* 0x4EC */
    s32 unk4F4;                /* 0x4F4 */
    s32 unk4F8;                /* 0x4F8 */
    u8 pad4FC[0x7C];           /* 0x4FC */
} D_8007B350_Type;

// func_80037E70 and func_80037F9C index it as words. Their bound check
// (`sltiu 0x15F`) lets index 0x15E through, one word past the 0x578 bytes
// that func_80055138 and D_8007B8C8 delimit.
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
// `unk8` is the slot of D_8007C8C0 it reads.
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

// Voice slot of D_80078090, one per SPU voice: func_80050024 passes `volL`
// and `volR` to SpuSetVoiceVolume.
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

// Gauge stepped by func_800539C0 (D_8007BF50, D_8007C218, D_8007F618; 0x18
// bytes apart in the map): `unk4` (8.8 fixed point) chases `unk8` with the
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
// decimal digit triples filled by func_800538C8 and drawn by func_8005231C
// and func_80053F80; `unk54` steps by 0x100 toward `unk58`.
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
// D_8007C8C0 sheet frame and the texture page it needs, both linked into
// D_800779A4[0][1].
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

// approach and clampAbs are the bodies of func_80017C20 and func_80017C5C,
// which func_800172A4 and func_80017580 inline for each motion axis.
// approach moves `value` toward `target` by `step` without passing it.
static inline s32 approach(s32 value, s32 target, s32 step) {
    s32 next = value;

    if (value < target) {
        next = value + step;
        if (target < next) {
            next = target;
        }
    } else if (target < value) {
        next = value - step;
        if (next < target) {
            next = target;
        }
    }
    return next;
}

static inline s32 clampAbs(s32 value, s32 limit) {
    s32 clamped = value;

    if (limit < value) {
        clamped = limit;
    } else if (value < -limit) {
        clamped = -limit;
    }
    return clamped;
}

#endif
