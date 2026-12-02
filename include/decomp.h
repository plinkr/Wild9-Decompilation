// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_DECOMP_H
#define WILD9_DECOMP_H

#include "types.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

#ifndef NULL
#define NULL ((void*)0)
#endif

// Draw and display environments of one frame: D_8007D2C0 holds two
// (func_8001ED9C fills them with SetDefDrawEnv and SetDefDispEnv),
// func_8001F010 points D_80077948 to the current one and func_800100CC puts
// D_80077978 on the GPU.
typedef struct {
    DRAWENV draw; /* 0x00 */
    DISPENV disp; /* 0x5C */
} D_8007D2C0_Env;

// Level descriptor, 0xF0 bytes: D_8006F8B4, D_8006F9A4, D_8006FA94 and
// D_8006FB84; D_80077A44 points to the current one.
typedef struct {
    u8 unk0;         /* 0x00 */
    u8 pad1[0x3];    /* 0x01 */
    u8 unk4;         /* 0x04 */
    u8 pad5[0x3];    /* 0x05 */
    u8 unk8;         /* 0x08 */
    u8 pad9[0x7];    /* 0x09 */
    s32 unk10;       /* 0x10 */
    u8 pad14[0x4];   /* 0x14 */
    s32 unk18;       /* 0x18 */
    s32 unk1C;       /* 0x1C */
    s32 unk20;       /* 0x20 */
    s32 count;       /* 0x24 */
    u8 pad28[0x4];   /* 0x28 */
    s32 unk2C;       /* 0x2C */
    s32 unk30;       /* 0x30 */
    u8 pad34[0x8];   /* 0x34 */
    s32 unk3C;       /* 0x3C */
    s32 unk40;       /* 0x40 */
    s32 unk44;       /* 0x44 */
    s32 unk48;       /* 0x48 */
    s32 unk4C;       /* 0x4C */
    s32 unk50;       /* 0x50 */
    u8 pad54[0xC];   /* 0x54 */
    s32 unk60[3][3]; /* 0x60 */
    s32 unk84;       /* 0x84 */
    u8 pad88[0x4];   /* 0x88 */
    u16* unk8C;      /* 0x8C */
    s32 unk90;       /* 0x90 */
    u8 pad94[0x5C];  /* 0x94 */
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
    u32 tag;   /* 0x00 */
    u16 count; /* 0x04 */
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
// FAC2 and MRG2 chunks that follow it.
typedef struct D_80077968_Node {
    struct D_80077968_Node* next; /* 0x00 */
    u8* unk4;                     /* 0x04 */
    u8 pad8[0x2];                 /* 0x08 */
    u16 unkA;                     /* 0x0A */
    u8 padC[0x2];                 /* 0x0C */
    u16 unkE;                     /* 0x0E */
    func_8001FD54_Face* faces;    /* 0x10 */
    u8 pad14[0x4];                /* 0x14 */
    u8* mrg;                      /* 0x18 */
} D_80077968_Node;

// INST chunk record, 0x24 bytes: an instance of the world mesh
// D_8007ADA0[mesh] (func_8001FD54, func_8002096C, func_8001A120).
typedef struct {
    u8 pad0[0x12];  /* 0x00 */
    s16 mesh;       /* 0x12 */
    u8 pad14[0x10]; /* 0x14 */
} func_8001FD54_Inst;

// KXPS chunk entry; func_8001FD54 turns its three offsets into pointers.
typedef struct {
    s32 unk0; /* 0x00 */
    u8* unk4; /* 0x04 */
    u8* unk8; /* 0x08 */
    u8* unkC; /* 0x0C */
} func_8001FD54_KxpsEntry;

typedef struct {
    u16 unk0;                           /* 0x00 */
    u16 count;                          /* 0x02 */
    func_8001FD54_KxpsEntry entries[1]; /* 0x04 */
} func_8001FD54_Kxps;

// CLNK chunk record, 8 bytes.
typedef struct {
    u8 unk0[0x8]; /* 0x00 */
} func_8001FD54_Clnk;

// Object type of an ENT2 chunk, 0xA4 bytes: func_80028934 allocates it in
// D_8007CDD8 at the index in `unk0`. func_8001FD54 attaches the chunks that
// follow it; func_80028B28 returns its `vcib` records (0x48 bytes each).
typedef struct {
    s32 unk0;                      /* 0x00 */
    s32 unk4;                      /* 0x04 */
    D_80077968_Node* meshes[0x20]; /* 0x08 */
    func_8001FD54_Kxps** kxps;     /* 0x88 */
    s32 kxpsCount;                 /* 0x8C */
    u8* vca;                       /* 0x90 */
    s32 vcibCount;                 /* 0x94 */
    u8* vcib;                      /* 0x98 */
    u8* unk9C;                     /* 0x9C */
    s32 unkA0;                     /* 0xA0 */
} D_8007CDD8_Ent;

// 12-byte entry of D_8007C2D8; bit 0 and bit 1 of `flags` are tested by
// func_80021120 and func_800211E0.
typedef struct {
    s32 flags;
    s16 unk4[4];
} D_8007C2D8_Entry;

// Billboard sprite drawn by func_80026B20: a frame of a texture sheet.
typedef struct func_80026B20_Frame {
    u8 u0;       /* 0x00 */
    u8 v0;       /* 0x01 */
    u16 clut;    /* 0x02 */
    u8 u1;       /* 0x04 */
    u8 v1;       /* 0x05 */
    u16 tpage;   /* 0x06 */
    u16 x0;      /* 0x08 */
    u16 y0;      /* 0x0A */
    u16 x1;      /* 0x0C */
    u16 y1;      /* 0x0E */
    s32 flags;   /* 0x10 */
    u8 pad14[8]; /* 0x14 */
} func_80026B20_Frame;

// Sprite sheet registered in D_8007C8C0 at the slot in `unk0`
// (func_800262F8); `unk4` frames follow at `frames`.
typedef struct func_80026B20_Sheet {
    s32 unk0;                      /* 0x00 */
    s32 unk4;                      /* 0x04 */
    RECT unk8;                     /* 0x08 */
    u8 pad10[0x4];                 /* 0x10 */
    func_80026B20_Frame frames[1]; /* 0x14 */
} func_80026B20_Sheet;

// 8-byte entry of D_8007C8C0 (0xA0 entries): a registered object and its
// counter (see func_800262F8 / func_80026340 in the playground).
typedef struct {
    func_80026B20_Sheet* obj; /* 0x0 */
    s32 count;                /* 0x4 */
} D_8007C8C0_Entry;

// Word at D_80077B14_Node + 0x50. func_800306DC stores in it, depending on its
// spawn mode, the Entity it was given, an angle or a descriptor pointer;
// func_800301FC passes it on as an angle, func_8003023C as a descriptor.
typedef union {
    void* ptr; /* 0x00 */
    s32 val;   /* 0x00 */
} D_80077B14_Arg;

// Colour of a D_80077B14_Node (+0x0C). func_8002733C copies `word` to the
// sprite's rgb word (lw 0xC, sw 0x8) and each frame adds the signed bytes at
// node +0x0F..+0x11 to r, g and b, clamped to 0..255; func_80030118 tests r,
// g and b at once (lw 0xC, and 0xFFFFFF). `unk3` is the first of those
// three signed bytes.
typedef union {
    struct {
        u8 r;    /* 0x00 */
        u8 g;    /* 0x01 */
        u8 b;    /* 0x02 */
        s8 unk3; /* 0x03 */
    } c;
    s32 word; /* 0x00 */
} D_80077B14_Rgb;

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
    D_80077B14_Rgb unkC;                    /* 0x0C */
    s8 unk10;                               /* 0x10 */
    s8 unk11;                               /* 0x11 */
    u16 unk12;                              /* 0x12 */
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

struct Entity;

// 0x48 byte record of the table at +0x98 of func_80028B98's level data, one
// per object type; func_80028B98 copies its first members into the
// EntityData it builds and points the three ScriptCtx `unk54` to it.
typedef struct {
    u8 pad0[0x2];   /* 0x00 */
    u16 unk2;       /* 0x02 */
    u16 unk4;       /* 0x04 */
    u16 unk6;       /* 0x06 */
    u16 unk8;       /* 0x08 */
    u8 unkA;        /* 0x0A */
    u8 padB[0x7];   /* 0x0B */
    u8 unk12;       /* 0x12 */
    u8 pad13[0x1F]; /* 0x13 */
    s16 unk32;      /* 0x32 */
    u8 pad34[0x14]; /* 0x34 */
} func_80028B98_Rec;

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

// Game object, 0x50 bytes (func_8001BC28 allocates it, func_8001BBE0 clears
// it). Objects sit in the 15 lists of D_80081218, linked through `next`.
// `data` points to a block whose layout depends on the kind of object:
// EntityData for those built by func_80028B98, D_800779AC_Data for the
// camera. func_80021520 builds the camera's matrix at `unk18`.
typedef struct Entity {
    s32 unk0;                      /* 0x00 */
    struct Entity* next;           /* 0x04 */
    struct Entity* unk8;           /* 0x08 */
    u16 unkC;                      /* 0x0C */
    u16 unkE;                      /* 0x0E */
    void* data;                    /* 0x10 */
    struct D_80077B14_Node* unk14; /* 0x14 */
    MATRIX unk18;                  /* 0x18 */
    s16 unk38;                     /* 0x38 */
    s16 unk3A;                     /* 0x3A */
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
    u8 pad24[0x24]; /* 0x24 */
    s32 unk48;      /* 0x48 */
    s32 unk4C;      /* 0x4C */
    s32 unk50;      /* 0x50 */
    u8 pad54[0x18]; /* 0x54 */
} D_800779AC_Data;

// Spawn point of the list D_8007768C, 0x42 bytes or more (func_8004BB54).
// `unkC` and `unkE` are the type and subtype passed to func_80028B98, and
// `unk8` the object spawned from it.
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
    u8 pad30[0x10];               /* 0x30 */
    u16 unk40;                    /* 0x40 */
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
    s32 unk0;      /* 0x00 */
    s32 unk4;      /* 0x04 */
    s32 unk8;      /* 0x08 */
    s32 unkC;      /* 0x0C */
    s32 unk10;     /* 0x10 */
    s32 unk14;     /* 0x14 */
    u8 pad18[0x4]; /* 0x18 */
    s32 unk1C;     /* 0x1C */
} func_80033908_Axis;

typedef struct {
    s32 unk0;                    /* 0x00 */
    s32 unk4;                    /* 0x04 */
    s32 unk8;                    /* 0x08 */
    s16 unkC;                    /* 0x0C */
    s16 unkE;                    /* 0x0E */
    s32 unk10;                   /* 0x10 */
    s32 unk14;                   /* 0x14 */
    s32 unk18;                   /* 0x18 */
    s32 unk1C;                   /* 0x1C */
    s32 unk20;                   /* 0x20 */
    s32 unk24;                   /* 0x24 */
    u16 unk28;                   /* 0x28 */
    s16 unk2A;                   /* 0x2A */
    s16 unk2C;                   /* 0x2C */
    s16 unk2E;                   /* 0x2E */
    s16 unk30;                   /* 0x30 */
    s16 unk32;                   /* 0x32 */
    s16 unk34;                   /* 0x34 */
    s16 unk36;                   /* 0x36 */
    s16 unk38;                   /* 0x38 */
    u16 unk3A;                   /* 0x3A */
    s16 unk3C;                   /* 0x3C */
    u8 pad3E[0x2];               /* 0x3E */
    s16 unk40;                   /* 0x40 */
    u8 pad42[0x2];               /* 0x42 */
    u8 unk44;                    /* 0x44 */
    s8 unk45;                    /* 0x45 */
    s16 unk46;                   /* 0x46 */
    s16 unk48;                   /* 0x48 */
    u8 pad4A[0x2];               /* 0x4A */
    func_80033908_Axis unk4C[3]; /* 0x4C */
    s32 unkAC;                   /* 0xAC */
} func_80033908_Obj;

// Animation tables read by func_80019718.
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
    u8* unk14; /* 0x14 */
} func_80019718_Key;

typedef struct {
    u8 unk0;      /* 0x00 */
    u8 unk1;      /* 0x01 */
    u8 unk2;      /* 0x02 */
    u8 unk3;      /* 0x03 */
    u16 unk4;     /* 0x04 */
    u16 unk6;     /* 0x06 */
    s16 unk8;     /* 0x08 */
    u8 padA[0x5]; /* 0x0A */
    u8 unkF;      /* 0x0F */
    s32 unk10;    /* 0x10 */
    s32 unk14;    /* 0x14 */
    s32 unk18;    /* 0x18 */
    s32 unk1C;    /* 0x1C */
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
    // func_8002B8CC tests both halves with one word load.
    union {
        s32 word;
        u16 half[2];
    } unk8;        /* 0x08 */
    s16 unkC;      /* 0x0C */
    s16 unkE;      /* 0x0E */
    s16 unk10;     /* 0x10 */
    u8 pad12[0x2]; /* 0x12 */
    s32 unk14;     /* 0x14 */
    s32 unk18;     /* 0x18 */
    s32 unk1C;     /* 0x1C */
    s32 unk20;     /* 0x20 */
    s32 unk24;     /* 0x24 */
    s32 unk28;     /* 0x28 */
    s32 unk2C;     /* 0x2C */
    s32 unk30;     /* 0x30 */
    s16 unk34;     /* 0x34 */
    s16 unk36;     /* 0x36 */
    u8 pad38[0x1]; /* 0x38 */
    u8 unk39;      /* 0x39 */
    u8 unk3A[2];   /* 0x3A */
    s16 unk3C;     /* 0x3C */
    u8 pad3E[0x2]; /* 0x3E */
} func_80019718_State;

// Pose func_80019718 writes, 0x40 bytes (D_8007F6B0).
typedef struct {
    s32 unk0;       /* 0x00 */
    s32 unk4;       /* 0x04 */
    s32 unk8;       /* 0x08 */
    s32 unkC;       /* 0x0C */
    s32 unk10;      /* 0x10 */
    s32 unk14;      /* 0x14 */
    s32 unk18;      /* 0x18 */
    s16 unk1C;      /* 0x1C */
    s16 unk1E;      /* 0x1E */
    u16 unk20;      /* 0x20 */
    u8 pad22[0x1A]; /* 0x22 */
    s32 unk3C;      /* 0x3C */
} func_80019718_Out;

// Record func_8001938C fills through its second argument (func_800351D4
// copies it to EntityData + 0x2A0).
typedef struct {
    u16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s32 unk8; /* 0x08 */
} func_8001938C_Out;

// Collision box at EntityData + 0x3DC (func_80027E24). The boxes of
// EntityData.unk314[i] are linked through `next` (func_8002DAD4).
typedef struct func_80027E24_Box {
    struct func_80027E24_Box* next; /* 0x00 */
    u8 unk4;                        /* 0x04 */
    u8 unk5;                        /* 0x05 */
    u8 pad6[0x2];                   /* 0x06 */
    s32 unk8[3];                    /* 0x08 */
    s32 unk14[3];                   /* 0x14 */
} func_80027E24_Box;

// 0x10 byte entry of EntityData + 0x334, counted by EntityData.unk30C[5]
// (func_80043764).
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 pad1[0x3]; /* 0x01 */
    s32 unk4[3];  /* 0x04 */
} func_80043764_Spot;

// 0x80 byte point of func_8004C8F0_Obj.
typedef struct {
    s32 unk0;       /* 0x00 */
    s32 unk4[3];    /* 0x04 */
    s32 unk10[3];   /* 0x10 */
    s32 unk1C[3];   /* 0x1C */
    u8 pad28[0x58]; /* 0x28 */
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

// 16 byte pad state of D_8007C788 (func_8001DF7C fills one per port).
typedef struct {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
    s16 unkE; /* 0x0E */
} D_8007C788_Pad;

// Three 0xE byte records func_80016AC8 initializes with func_80016A9C.
typedef struct {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 unkA; /* 0x0A */
    s16 unkC; /* 0x0C */
} func_80016A9C_Rec;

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
// The global is declared without a size: as a complete 8 byte object -G8
// would put it in small data, and the ROM addresses it with lui/addiu.
typedef struct {
    u8 unk0;  /* 0x00 */
    u8 unk1;  /* 0x01 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
} D_8007B1B8_Type;

// Block at EntityData + 0x3B4, 0x1C bytes: func_80018B7C compares two
// animation states and writes `unk10`..`unk18`, returning `unk10`.
typedef struct {
    struct Entity* unk0; /* 0x00 */
    s32 unk4;            /* 0x04 */
    s32 unk8;            /* 0x08 */
    s32 unkC;            /* 0x0C */
    s32 unk10;           /* 0x10 */
    s32 unk14;           /* 0x14 */
    s32 unk18;           /* 0x18 */
} func_80018B7C_Out;

// Data block of the objects func_80028B98 builds, 0x404 bytes or more.
// func_8004B070 runs its three scripts and then the list at `unk15C`
// (func_8004AF38 adds to it, func_8004AFA8 removes).
typedef struct {
    s32 unk0;                       /* 0x000 */
    u16 unk4;                       /* 0x004 */
    u8 pad6[0x2];                   /* 0x006 */
    u8 unk8;                        /* 0x008 */
    u8 pad9;                        /* 0x009 */
    u16 unkA;                       /* 0x00A */
    u8 unkC;                        /* 0x00C */
    u8 padD[0x7];                   /* 0x00D */
    u16* unk14;                     /* 0x014 */
    u8 pad18[0x4];                  /* 0x018 */
    u8 unk1C;                       /* 0x01C */
    u8 pad1D[0x3];                  /* 0x01D */
    s32 unk20;                      /* 0x020 */
    s32 unk24;                      /* 0x024 */
    s32 unk28;                      /* 0x028 */
    s32 unk2C;                      /* 0x02C */
    ScriptCtx unk30;                /* 0x030 */
    ScriptCtx unk94;                /* 0x094 */
    ScriptCtx unkF8;                /* 0x0F8 */
    ScriptCtx* unk15C;              /* 0x15C */
    s32 unk160;                     /* 0x160 */
    s32 unk164;                     /* 0x164 */
    s32 unk168;                     /* 0x168 */
    s32 unk16C;                     /* 0x16C */
    s32 unk170;                     /* 0x170 */
    s32 unk174;                     /* 0x174 */
    u8 pad178[0x8];                 /* 0x178 */
    s32 unk180;                     /* 0x180 */
    u8 pad184[0xC];                 /* 0x184 */
    func_80033908_Obj unk190;       /* 0x190 */
    s16 unk240;                     /* 0x240 */
    s16 unk242;                     /* 0x242 */
    s16 unk244;                     /* 0x244 */
    s16 unk246;                     /* 0x246 */
    s16 unk248;                     /* 0x248 */
    s16 unk24A;                     /* 0x24A */
    s16 unk24C;                     /* 0x24C */
    u16 unk24E;                     /* 0x24E */
    s16 unk250;                     /* 0x250 */
    u16 unk252;                     /* 0x252 */
    u16 unk254;                     /* 0x254 */
    s16 unk256;                     /* 0x256 */
    s16 unk258;                     /* 0x258 */
    s16 unk25A;                     /* 0x25A */
    u16 unk25C;                     /* 0x25C */
    s16 unk25E;                     /* 0x25E */
    u16 unk260;                     /* 0x260 */
    u8 pad262[0x8];                 /* 0x262 */
    u16 unk26A;                     /* 0x26A */
    s16 unk26C;                     /* 0x26C */
    s16 unk26E;                     /* 0x26E */
    s16 unk270;                     /* 0x270 */
    s16 unk272;                     /* 0x272 */
    s16 unk274;                     /* 0x274 */
    s16 unk276;                     /* 0x276 */
    s16 unk278;                     /* 0x278 */
    s16 unk27A[3];                  /* 0x27A */
    s16 unk280[3];                  /* 0x280 */
    s16 unk286[3];                  /* 0x286 */
    u8 pad28C[0x12];                /* 0x28C */
    s16 unk29E;                     /* 0x29E */
    func_8001938C_Out unk2A0;       /* 0x2A0 */
    s32 unk2AC;                     /* 0x2AC */
    struct Entity* unk2B0;          /* 0x2B0 */
    s32 unk2B4;                     /* 0x2B4 */
    s32 unk2B8;                     /* 0x2B8 */
    s32 unk2BC;                     /* 0x2BC */
    s32 unk2C0;                     /* 0x2C0 */
    s32 unk2C4;                     /* 0x2C4 */
    u8 pad2C8[0x4];                 /* 0x2C8 */
    func_80019718_State unk2CC;     /* 0x2CC */
    s8 unk30C[8];                   /* 0x30C */
    func_80027E24_Box* unk314[8];   /* 0x314 */
    func_80043764_Spot unk334[8];   /* 0x334 */
    func_80018B7C_Out unk3B4;       /* 0x3B4 */
    struct Entity* unk3D0;          /* 0x3D0 */
    struct Entity* unk3D4;          /* 0x3D4 */
    struct Entity* unk3D8;          /* 0x3D8 */
    func_80027E24_Box* unk3DC;      /* 0x3DC */
    D_8007768C_Node* unk3E0;        /* 0x3E0 */
    func_8004C8F0_Obj* unk3E4;      /* 0x3E4 */
    s16 unk3E8;                     /* 0x3E8 */
    s16 unk3EA;                     /* 0x3EA */
    s16 unk3EC;                     /* 0x3EC */
    s16 unk3EE;                     /* 0x3EE */
    u8 pad3F0[0x8];                 /* 0x3F0 */
    s16 unk3F8;                     /* 0x3F8 */
    u8 pad3FA[0x6];                 /* 0x3FA */
    void (*unk400)(struct Entity*); /* 0x400 */
} EntityData;

// Third argument of func_80025304, 0x10 bytes: `unk0` and `unk1` are copied
// into the record it adds; `unk4..unk8` and `unkA..unkE` are subtracted from
// and added to the position to give the two corners.
typedef struct {
    u8 unk0;      /* 0x00 */
    u8 unk1;      /* 0x01 */
    u8 pad2[0x2]; /* 0x02 */
    s16 unk4;     /* 0x04 */
    s16 unk6;     /* 0x06 */
    s16 unk8;     /* 0x08 */
    s16 unkA;     /* 0x0A */
    s16 unkC;     /* 0x0C */
    s16 unkE;     /* 0x0E */
} func_80025304_Arg;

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
    u8 pad34[0x4];     /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C */
    u8 pad40[0x4];     /* 0x40 */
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
    u8 unk0;      /* 0x00 */
    u8 unk1;      /* 0x01 */
    u16 unk2;     /* 0x02 */
    u8 pad4[0x4]; /* 0x04 */
} D_8006E524_Entry;

// Game state block, 0x57C bytes. func_800550DC clears its first 50 words (up
// to `unkC8`), func_80055100 the 250 words from `unkC8` on and func_80055138
// the 50 words from `unk4B0` on; the script handlers func_80037E70 and
// func_80037F9C index it as 0x15F words.
typedef struct {
    s32 unk0;              /* 0x000 */
    s32 unk4;              /* 0x004 */
    s32 unk8;              /* 0x008 */
    s32 unkC;              /* 0x00C */
    s32 unk10;             /* 0x010 */
    s32 unk14;             /* 0x014 */
    s32 unk18;             /* 0x018 */
    u8 pad1C[0x8];         /* 0x01C */
    s32 unk24;             /* 0x024 */
    u8 pad28[0x4];         /* 0x028 */
    s32 unk2C;             /* 0x02C */
    s32 unk30;             /* 0x030 */
    s32 unk34;             /* 0x034 */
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
    s32 unk64;             /* 0x064 */
    u8 pad68[0x60];        /* 0x068 */
    s32 unkC8;             /* 0x0C8 */
    u8 padCC[0x1C];        /* 0x0CC */
    struct Entity* unkE8;  /* 0x0E8 */
    s32 unkEC;             /* 0x0EC */
    s32 unkF0;             /* 0x0F0 */
    s32 unkF4;             /* 0x0F4 */
    s32 unkF8;             /* 0x0F8 */
    u8 padFC[0x4];         /* 0x0FC */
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
    s32 unk2E8;            /* 0x2E8 */
    u8 pad2EC[0x4];        /* 0x2EC */
    s32 unk2F0;            /* 0x2F0 */
    u8 pad2F4[0x4];        /* 0x2F4 */
    s32 unk2F8;            /* 0x2F8 */
    s32 unk2FC;            /* 0x2FC */
    s32 unk300;            /* 0x300 */
    s32 unk304;            /* 0x304 */
    s32 unk308;            /* 0x308 */
    u8 pad30C[0x10];       /* 0x30C */
    s32 unk31C;            /* 0x31C */
    u8 pad320[0x4];        /* 0x320 */
    s32 unk324;            /* 0x324 */
    u8 pad328[0x4];        /* 0x328 */
    s32 unk32C;            /* 0x32C */
    u8 pad330[0x20];       /* 0x330 */
    s32 unk350;            /* 0x350 */
    s32 unk354;            /* 0x354 */
    u8 pad358[0x60];       /* 0x358 */
    s32 unk3B8;            /* 0x3B8 */
    u8 pad3BC[0x24];       /* 0x3BC */
    s32 unk3E0;            /* 0x3E0 */
    u8 pad3E4[0xC];        /* 0x3E4 */
    s32 unk3F0;            /* 0x3F0 */
    u8 pad3F4[0x4];        /* 0x3F4 */
    s32 unk3F8;            /* 0x3F8 */
    s32 unk3FC;            /* 0x3FC */
    u8 pad400[0xB0];       /* 0x400 */
    s32 unk4B0;            /* 0x4B0 */
    u8 pad4B4[0x2C];       /* 0x4B4 */
    s32 unk4E0;            /* 0x4E0 */
    u8 pad4E4[0x10];       /* 0x4E4 */
    s32 unk4F4;            /* 0x4F4 */
    s32 unk4F8;            /* 0x4F8 */
    u8 pad4FC[0x80];       /* 0x4FC */
} D_8007B350_Type;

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
    u16 unk0;       /* 0x00 */
    u16 unk2;       /* 0x02 */
    u32 unk4;       /* 0x04 */
    u16 unk8;       /* 0x08 */
    u16 unkA;       /* 0x0A */
    u16 unkC;       /* 0x0C */
    u16 unkE;       /* 0x0E */
    u16 unk10;      /* 0x10 */
    u16 unk12;      /* 0x12 */
    u16 unk14;      /* 0x14 */
    u8 unk16;       /* 0x16 */
    u8 unk17;       /* 0x17 */
    u16 unk18;      /* 0x18 */
    u16 unk1A;      /* 0x1A */
    u8 pad1C[0x14]; /* 0x1C */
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

#endif
