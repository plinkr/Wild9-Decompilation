// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_DECOMP_H
#define WILD9_DECOMP_H

#include "types.h"

#ifndef NULL
#define NULL ((void*)0)
#endif

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

typedef struct {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
    u32 w5;
    u32 w6;
    u32 w7;
    u32 w8;
    u32 w9;
    u32 w10;
    u32 w11;
    u32 w12;
    u32 w13;
    u32 w14;
    u32 w15;
} W9Copy64;

typedef struct {
    u16 unk0;     /* 0x00 */
    u16 unk2;     /* 0x02 */
    u16 unk4;     /* 0x04 */
    u16 unk6;     /* 0x06 */
    u16 unk8;     /* 0x08 */
    u16 unkA;     /* 0x0A */
    u16 unkC;     /* 0x0C */
    u16 unkE;     /* 0x0E */
    u16 unk10;    /* 0x10 */
    u16 unk12;    /* 0x12 */
    u16 unk14[2]; /* 0x14 */
    u16 unk18;    /* 0x18 */
    u16 unk1A;    /* 0x1A */
    u16 unk1C;    /* 0x1C */
    u16 unk1E;    /* 0x1E */
    u16 unk20;    /* 0x20 */
    u16 unk22;    /* 0x22 */
    u16 unk24;    /* 0x24 */
    u16 unk26;    /* 0x26 */
    u16 unk28;    /* 0x28 */
    u16 unk2A;    /* 0x2A */
} UnkStruct;

typedef struct Global {
    u8 pad[0x28];
    u32 unk28;
} Global;

typedef struct {
    u8 pad[0x114];
} D_8007B350_Type;

typedef struct {
    u8 unk00[0x24];
    s32 count;
    u8 unk28[0x18];
    s32 unk40;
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

// Node of the list built by func_8001F9D0; only the link is known so far.
typedef struct D_80077968_Node {
    struct D_80077968_Node* next;
} D_80077968_Node;

// 12-byte entry of D_8007C2D8; bit 0 and bit 1 of `flags` are tested by
// func_80021120 and func_800211E0.
typedef struct {
    s32 flags;
    s16 unk4[4];
} D_8007C2D8_Entry;

// 8-byte entry of D_8007C8C0 (0xA0 entries): a registered object and its
// counter (see func_800262F8 / func_80026340 in the playground).
typedef struct {
    void* obj;
    s32 count;
} D_8007C8C0_Entry;

// Sprite-like object filled by func_800278E0 (only the fields it writes).
typedef struct {
    s16 unk0;     /* 0x00 */
    s16 unk2;     /* 0x02 */
    s16 unk4;     /* 0x04 */
    u8 pad6[0x2]; /* 0x06 */
    u8 unk8;      /* 0x08 */
    u8 unk9;      /* 0x09 */
    u8 unkA;      /* 0x0A */
    u8 padB;      /* 0x0B */
    u8 unkC;      /* 0x0C */
    u8 unkD;      /* 0x0D */
    u8 padE[0xA]; /* 0x0E */
    void* obj;    /* 0x18 */
} D_800278E0_Sprite;

// 0x54-byte node of the pool D_80077B14 (built by func_80027944). Nodes move
// between the active list (head D_800779A0) and the free list (head
// D_80077980, linked through `next` only).
typedef struct D_80077B14_Node {
    struct D_80077B14_Node* prev; /* 0x00 */
    struct D_80077B14_Node* next; /* 0x04 */
    u16 index;                    /* 0x08 */
    u8 unkA;                      /* 0x0A */
    u8 unkB;                      /* 0x0B */
    u8 padC[0x6];                 /* 0x0C */
    s16 unk12;                    /* 0x12 */
    u8 pad14[0x34];               /* 0x14 */
    D_800278E0_Sprite* sprite;    /* 0x48 */
    u8 pad4C[0x8];                /* 0x4C */
} D_80077B14_Node;

// 0x14-byte entry of D_8006A308, indexed by obj+0x305 in func_80017580.
typedef struct D_8006A308_Entry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void (*unk10)(void*);
} D_8006A308_Entry;

// Billboard sprite drawn by func_80026B20: a frame of a texture sheet.
typedef struct func_80026B20_Frame {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    s32 flags;
    u8 pad14[8];
} func_80026B20_Frame;

typedef struct func_80026B20_Sheet {
    u8 pad0[0x14];
    func_80026B20_Frame frames[1];
} func_80026B20_Sheet;

typedef struct func_80026B20_Obj {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s32 rgb;
    u8 flags;
    u8 frame;
    u8 padE[2];
    s32 sxy;
    u8 pad14[4];
    func_80026B20_Sheet* sheet;
} func_80026B20_Obj;

// The POLY_FT4 primitive func_80026B20 fills.
typedef struct func_80026B20_Prim {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s32 xy0;
    u8 u0;
    u8 v0;
    u16 clut;
    s32 xy1;
    u8 u1;
    u8 v1;
    u16 tpage;
    s32 xy2;
    u8 u2;
    u8 v2;
    u16 pad1;
    s32 xy3;
    u8 u3;
    u8 v3;
    u16 pad2;
} func_80026B20_Prim;

#endif
