// SPDX-License-Identifier: AGPL-3.0-or-later
// The script module (func_80032788 to func_8003BF84): see script.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "main.h"
#include "path.h"
#include "world.h"
#include "music.h"
#include "frame.h"
#include "rng.h"
#include "cdd.h"
#include "camera.h"
#include "collision_box.h"
#include "text.h"
#include "sprite.h"
#include "particle.h"
#include "solid.h"
#include "actor.h"
#include "entity_event.h"
#include "script_native.h"
#include "script.h"

Entity* D_80077664 = NULL;
s32 D_80077668 = 0;
s32 D_8007766C = 0;
s8 D_80077670 = 0;
static s32 D_80077674 = 0;
static char* D_80077678 = "bu00:BASLUS-00425";
static s32 D_8007767C = 0;
static char* D_80077688 = "bu00:";

static Entity* D_80077718;
Entity* D_80077760;
s32 D_800777A8;
s32 D_800777D4;
u8* g_ScriptPc;
s32 D_800778A8;
s32 D_80077974;
u16 D_800779E0;
u16 D_800779E8;
u16 D_80077A34;

static ScriptOpcode D_8006E8C8[] = {
    {func_80032788, 6},  // 0x00
    {func_80032C30, 1},  // 0x01
    {func_80032C38, 4},  // 0x02
    {func_80032DB8, 3},  // 0x03
    {func_80032E20, 5},  // 0x04
    {func_80033270, 7},  // 0x05
    {func_80033534, 2},  // 0x06
    {func_800335F0, 5},  // 0x07
    {func_80033710, 5},  // 0x08
    {func_80033814, 3},  // 0x09
    {func_8003384C, 5},  // 0x0A
    {func_80033898, 3},  // 0x0B
    {func_800338D0, 3},  // 0x0C
    {func_8003395C, 3},  // 0x0D
    {func_80033CBC, 4},  // 0x0E
    {func_80033D08, 3},  // 0x0F
    {func_80033DDC, 4},  // 0x10
    {func_80033E28, 3},  // 0x11
    {func_80033EF4, 4},  // 0x12
    {func_80033F40, 3},  // 0x13
    {func_8003400C, 4},  // 0x14
    {func_80034058, 3},  // 0x15
    {func_80032AC8, 1},  // 0x16
    {func_80032AF4, 4},  // 0x17
    {func_800340A8, 5},  // 0x18
    {func_80034128, 1},  // 0x19
    {func_80034180, 3},  // 0x1A
    {func_800341B4, 3},  // 0x1B
    {func_8003420C, 1},  // 0x1C
    {func_80034234, 2},  // 0x1D
    {func_80034264, 2},  // 0x1E
    {func_80034294, 3},  // 0x1F
    {func_800342C8, 3},  // 0x20
    {func_800342FC, 3},  // 0x21
    {func_80034334, 5},  // 0x22
    {func_800343CC, 3},  // 0x23
    {func_80034400, 3},  // 0x24
    {func_80034434, 3},  // 0x25
    {func_8003482C, 3},  // 0x26
    {func_8003496C, 5},  // 0x27
    {func_80034AA0, 6},  // 0x28
    {func_80034BE8, 3},  // 0x29
    {func_80034DA8, 4},  // 0x2A
    {func_80034DFC, 4},  // 0x2B
    {func_80034F7C, 2},  // 0x2C
    {func_8003510C, 2},  // 0x2D
    {func_80035188, 2},  // 0x2E
    {func_800351D4, 1},  // 0x2F
    {func_800352E8, 3},  // 0x30
    {func_8003549C, 6},  // 0x31
    {func_80035648, 4},  // 0x32
    {func_800358AC, 2},  // 0x33
    {func_800359BC, 3},  // 0x34
    {func_800359F4, 3},  // 0x35
    {func_80035B4C, 3},  // 0x36
    {func_80035B84, 3},  // 0x37
    {func_80033004, 5},  // 0x38
    {func_80033A44, 3},  // 0x39
    {func_80035A44, 3},  // 0x3A
    {func_80035130, 5},  // 0x3B
    {func_80035924, 2},  // 0x3C
    {func_80035BBC, 3},  // 0x3D
    {func_80035E08, 3},  // 0x3E
    {func_80035E78, 3},  // 0x3F
    {func_80034468, 5},  // 0x40
    {func_800363A0, 3},  // 0x41
    {func_80035C88, 3},  // 0x42
    {func_80036638, 4},  // 0x43
    {func_80036784, 4},  // 0x44
    {func_800367FC, 3},  // 0x45
    {func_8003689C, 4},  // 0x46
    {func_80034578, 6},  // 0x47
    {func_800358D0, 3},  // 0x48
    {func_800369E4, 3},  // 0x49
    {func_80036B50, 2},  // 0x4A
    {func_80036E88, 4},  // 0x4B
    {func_80036F20, 7},  // 0x4C
    {func_80036FBC, 4},  // 0x4D
    {func_80037048, 7},  // 0x4E
    {func_800370E4, 4},  // 0x4F
    {func_80037170, 8},  // 0x50
    {func_80037228, 5},  // 0x51
    {func_800372D0, 8},  // 0x52
    {func_80037488, 8},  // 0x53
    {func_80037784, 2},  // 0x54
    {func_80033B44, 4},  // 0x55
    {func_80037A08, 13}, // 0x56
    {func_80037BC4, 2},  // 0x57
    {func_80037C24, 3},  // 0x58
    {func_80037CD0, 8},  // 0x59
    {func_80038138, 4},  // 0x5A
    {func_80038748, 3},  // 0x5B
    {func_80038790, 6},  // 0x5C
    {func_800387EC, 3},  // 0x5D
    {func_8003883C, 6},  // 0x5E
    {func_800388A0, 3},  // 0x5F
    {func_800388F0, 6},  // 0x60
    {func_80038954, 3},  // 0x61
    {func_800389A4, 6},  // 0x62
    {func_80038A08, 3},  // 0x63
    {func_80038A58, 6},  // 0x64
    {func_80038ABC, 3},  // 0x65
    {func_80038B0C, 6},  // 0x66
    {func_80038B70, 2},  // 0x67
    {func_80038BA8, 2},  // 0x68
    {func_80038BE0, 3},  // 0x69
    {func_80038C50, 6},  // 0x6A
    {func_800391B4, 4},  // 0x6B
    {func_80039284, 7},  // 0x6C
    {func_80039364, 3},  // 0x6D
    {func_80038254, 4},  // 0x6E
    {func_800393B8, 4},  // 0x6F
    {func_8003947C, 4},  // 0x70
    {func_80033A9C, 3},  // 0x71
    {func_8003966C, 6},  // 0x72
    {func_800397B4, 3},  // 0x73
    {func_8003469C, 5},  // 0x74
    {func_80039944, 9},  // 0x75
    {func_80039AB4, 4},  // 0x76
    {func_80039B80, 3},  // 0x77
    {func_80039C48, 1},  // 0x78
    {func_80039CB4, 3},  // 0x79
    {func_80039EEC, 17}, // 0x7A
    {func_8003A0DC, 17}, // 0x7B
    {func_8003A3F8, 17}, // 0x7C
    {func_80034788, 3},  // 0x7D
    {func_800339A0, 2},  // 0x7E
    {func_800339E8, 2},  // 0x7F
    {func_80035A98, 2},  // 0x80
    {func_80035AF0, 2},  // 0x81
    {func_8003A610, 3},  // 0x82
    {func_8003A5F8, 2},  // 0x83
    {func_80037E70, 8},  // 0x84
    {func_8003A638, 3},  // 0x85
    {func_8003A670, 2},  // 0x86
    {func_8003783C, 6},  // 0x87
    {func_800362B8, 3},  // 0x88
    {func_80036200, 2},  // 0x89
    {func_80038CD4, 3},  // 0x8A
    {func_80038D2C, 6},  // 0x8B
    {func_80038D94, 3},  // 0x8C
    {func_80038E10, 6},  // 0x8D
    {func_80038E9C, 3},  // 0x8E
    {func_80038F18, 6},  // 0x8F
    {func_80039038, 3},  // 0x90
    {func_80039088, 6},  // 0x91
    {func_80038FA4, 3},  // 0x92
    {func_80038FF4, 6},  // 0x93
    {func_800390CC, 3},  // 0x94
    {func_8003A6F0, 1},  // 0x95
    {func_8003A8FC, 1},  // 0x96
    {func_8003A998, 2},  // 0x97
    {func_80035E40, 3},  // 0x98
    {func_8003AA80, 1},  // 0x99
    {func_8003AAD4, 2},  // 0x9A
    {func_8003ABA8, 1},  // 0x9B
    {func_8003ABC8, 1},  // 0x9C
    {func_80032840, 6},  // 0x9D
    {func_8003ABF4, 5},  // 0x9E
    {func_8003AD4C, 3},  // 0x9F
    {func_8003AE34, 3},  // 0xA0
    {func_8003912C, 4},  // 0xA1
    {func_8003346C, 2},  // 0xA2
    {func_80032DEC, 2},  // 0xA3
    {func_80032A68, 1},  // 0xA4
    {func_80036040, 0},  // 0xA5
    {func_80037630, 7},  // 0xA6
    {func_80037F9C, 8},  // 0xA7
    {func_800328F8, 6},  // 0xA8
    {func_8003AF18, 0},  // 0xA9
    {func_8003B014, 3},  // 0xAA
    {func_8003B268, 1},  // 0xAB
    {func_800329B0, 6},  // 0xAC
    {func_80033AEC, 1},  // 0xAD
    {func_8003611C, 2},  // 0xAE
    {func_8003B2D0, 6},  // 0xAF
    {func_80039718, 3},  // 0xB0
    {func_8003B47C, 2},  // 0xB1
    {func_8003B4B0, 4},  // 0xB2
    {func_8003B5A4, 2},  // 0xB3
    {func_8003B634, 3},  // 0xB4
    {func_8003B9B4, 2},  // 0xB5
    {func_8003B9E8, 2},  // 0xB6
    {func_8003BA74, 4},  // 0xB7
    {func_8003BBA0, 6},  // 0xB8
    {func_800331D4, 2},  // 0xB9
    {func_8003BCAC, 4},  // 0xBA
    {func_8003BD5C, 2},  // 0xBB
};

static u16 D_8006EEA8[] = {0x10, 0x12, 0x2, 0x0};

static D_8006EEB0_Field D_8006EEB0[] = {
    {0x190, 4}, // 0x00
    {0x1CA, 2}, // 0x01
    {0x198, 4}, // 0x02
    {0x198, 4}, // 0x03
    {0x19C, 2}, // 0x04
    {0x19E, 2}, // 0x05
    {0x1A0, 4}, // 0x06
    {0x1A4, 4}, // 0x07
    {0x1A8, 4}, // 0x08
    {0x1AC, 4}, // 0x09
    {0x1B0, 4}, // 0x0A
    {0x1B4, 4}, // 0x0B
    {0x1B8, 2}, // 0x0C
    {0x1BA, 2}, // 0x0D
    {0x1BC, 2}, // 0x0E
    {0x1BE, 2}, // 0x0F
    {0x1C0, 2}, // 0x10
    {0x1C2, 2}, // 0x11
    {0x1C4, 2}, // 0x12
    {0x1C6, 2}, // 0x13
    {0x1C8, 2}, // 0x14
    {0x1D2, 2}, // 0x15
    {0x1D4, 1}, // 0x16
    {0x1D5, 1}, // 0x17
    {0x1D6, 2}, // 0x18
    {0x1DC, 4}, // 0x19
    {0x1FC, 4}, // 0x1A
    {0x21C, 4}, // 0x1B
    {0x1E0, 4}, // 0x1C
    {0x200, 4}, // 0x1D
    {0x220, 4}, // 0x1E
    {0x23C, 4}, // 0x1F
    {0x242, 2}, // 0x20
    {0x246, 2}, // 0x21
    {0x248, 2}, // 0x22
    {0x24A, 2}, // 0x23
    {0x24C, 2}, // 0x24
    {0x256, 2}, // 0x25
    {0x264, 2}, // 0x26
    {0x272, 2}, // 0x27
    {0x258, 2}, // 0x28
    {0x266, 2}, // 0x29
    {0x274, 2}, // 0x2A
    {0x25A, 2}, // 0x2B
    {0x268, 2}, // 0x2C
    {0x276, 2}, // 0x2D
    {0x254, 2}, // 0x2E
    {0x262, 2}, // 0x2F
    {0x270, 2}, // 0x30
    {0x252, 2}, // 0x31
    {0x260, 2}, // 0x32
    {0x26E, 2}, // 0x33
    {0x24E, 2}, // 0x34
    {0x25C, 2}, // 0x35
    {0x26A, 2}, // 0x36
    {0x250, 2}, // 0x37
    {0x25E, 2}, // 0x38
    {0x26C, 2}, // 0x39
    {0x27A, 2}, // 0x3A
    {0x27C, 2}, // 0x3B
    {0x27E, 2}, // 0x3C
    {0x280, 2}, // 0x3D
    {0x282, 2}, // 0x3E
    {0x284, 2}, // 0x3F
    {0x286, 2}, // 0x40
    {0x288, 2}, // 0x41
    {0x28A, 2}, // 0x42
    {0x160, 4}, // 0x43
    {0x164, 4}, // 0x44
    {0x168, 4}, // 0x45
    {0x16C, 4}, // 0x46
    {0x170, 4}, // 0x47
    {0x174, 4}, // 0x48
    {0x178, 4}, // 0x49
    {0x17C, 4}, // 0x4A
    {0x180, 4}, // 0x4B
    {0x184, 4}, // 0x4C
    {0x188, 4}, // 0x4D
    {0x18C, 4}, // 0x4E
    {0x2F0, 4}, // 0x4F
    {0x28C, 2}, // 0x50
    {0x28E, 2}, // 0x51
    {0x290, 2}, // 0x52
    {0x298, 2}, // 0x53
    {0x29A, 2}, // 0x54
    {0x29C, 2}, // 0x55
    {0x292, 2}, // 0x56
    {0x294, 2}, // 0x57
    {0x296, 2}, // 0x58
    {0x1F4, 4}, // 0x59
    {0x214, 4}, // 0x5A
    {0x234, 4}, // 0x5B
    {0x302, 2}, // 0x5C
    {0x300, 2}, // 0x5D
    {0x8, 1},   // 0x5E
    {0x9, 1},   // 0x5F
    {0xA, 2},   // 0x60
    {0x2D4, 2}, // 0x61
    {0x2C8, 2}, // 0x62
    {0x2CA, 2}, // 0x63
    {0x194, 4}, // 0x64
    {0x4, 2},   // 0x65
    {0x0, 4},   // 0x66
    {0x1E4, 4}, // 0x67
    {0x204, 4}, // 0x68
    {0x224, 4}, // 0x69
    {0x1E8, 4}, // 0x6A
    {0x208, 4}, // 0x6B
    {0x228, 4}, // 0x6C
    {0x1EC, 4}, // 0x6D
    {0x20C, 4}, // 0x6E
    {0x22C, 4}, // 0x6F
    {0x1F0, 4}, // 0x70
    {0x210, 4}, // 0x71
    {0x230, 4}, // 0x72
    {0x2EC, 4}, // 0x73
    {0x2F4, 4}, // 0x74
    {0x240, 2}, // 0x75
    {0x244, 2}, // 0x76
    {0x1CC, 2}, // 0x77
    {0x2E4, 4}, // 0x78
    {0xC, 1},   // 0x79
    {0xE, 2},   // 0x7A
    {0x2FC, 4}, // 0x7B
    {0x3C4, 4}, // 0x7C
    {0x2D6, 2}, // 0x7D
    {0x2AC, 4}, // 0x7E
    {0x2F8, 4}, // 0x7F
    {0x2D8, 2}, // 0x80
};

static D_8006F0B4_Save D_8006F0B4 = {0x61616161, 0, 1, {0}, 0x7A7A7A7A};

// Reads the next byte of the script stream into `dst`. The byte stays a u8
// until it is used, which leaves the ROM's second `andi 0xFF` at the use.
#define SCRIPT_READ8(dst) ((dst) = *g_ScriptPc, g_ScriptPc++)

// The stream readers are inline, not static: the handlers have them expanded,
// and GCC emits their out of line copies, which the natives call, after the
// last function of the file, in the order script.h declares them.
// func_8003BE8C widens the byte on return, so its `andi 0xFF` comes right
// after the read instead of at the use (SCRIPT_READ8). func_8003BF08 widens a
// signed byte: a u8 that receives it keeps the ROM's `lb` then `andi 0xFF`.
// func_8003BEA8 widens a u16 the same way; the mask folds away, but the copy
// it leaves is the second register func_80036040 holds its offset in.
inline s32 func_8003BE8C(void) {
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    return value;
}

inline s32 func_8003BEA8(void) {
    u8* cursor = g_ScriptPc;
    u16 value = cursor[0] | (cursor[1] << 8);

    g_ScriptPc = cursor + 2;
    return value;
}

inline u32 func_8003BECC(void) {
    u8* cursor = g_ScriptPc;
    u32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    g_ScriptPc = cursor + 4;
    return value;
}

inline s32 func_8003BF08(void) {
    s32 value = (s8)*g_ScriptPc;
    g_ScriptPc++;
    return value;
}

inline s32 func_8003BF24(void) {
    s32 lo = g_ScriptPc[0];
    s32 hi = (s8)g_ScriptPc[1];

    g_ScriptPc += 2;
    return lo | (hi << 8);
}

inline s32 func_8003BF48(void) {
    u8* cursor = g_ScriptPc;
    s32 value =
        cursor[0] | (cursor[1] << 8) | (cursor[2] << 16) | (cursor[3] << 24);

    g_ScriptPc = cursor + 4;
    return value;
}

// Skips the instruction at g_ScriptPc.
inline void func_8003BF84(void) {
    if (*g_ScriptPc >= 0xBC) {
        g_ErrorCount++;
        return;
    }
    g_ScriptPc += D_8006E8C8[*g_ScriptPc].size;
}

s32 func_80032788(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = func_8003BF08();
    list = func_8003BF24();
    classId = func_8003BF24();
    data = ctx->unk44->data;
    //! @bug Both tests need `>=`: list 15 reads the word after g_EntityLists.
    //! Class 240 passes too, but is only compared and never matches.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindNearest(ctx->unk44, list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 func_80032840(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = func_8003BF08();
    list = func_8003BF24();
    classId = func_8003BF24();
    data = ctx->unk44->data;
    //! @bug Both tests need `>=`, as in func_80032788, and `list` has no lower
    //! bound: EntityListFindClass indexes g_EntityLists with a negative one.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityListFindClass(list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 func_800328F8(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    s32 variant;
    s32 list;
    s32 classId;
    Entity* other;

    variant = func_8003BF08();
    list = func_8003BF24();
    classId = func_8003BF24();
    ent = ctx->unk44;
    data = ent->data;
    //! @bug Both tests need `>=`, as in func_80032788, and a `list` below -1
    //! (-1 is every list) indexes below g_EntityLists in EntityFindNearest3d.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindNearest3d(list, classId, variant, ent);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 func_800329B0(ScriptCtx* ctx) {
    s32 variant;
    s32 list;
    s32 classId;
    EntityData* data;
    Entity* other;

    variant = func_8003BF08();
    list = func_8003BF24();
    classId = func_8003BF24();
    data = ctx->unk44->data;
    //! @bug Both tests need `>=`, as in func_80032788, and a `list` below -1
    //! (-1 is every list) indexes below g_EntityLists in EntityFindRandom.
    if (list > ENTITY_LIST_COUNT || classId > ACTOR_CLASS_COUNT) {
        return 0;
    }
    other = EntityFindRandom(list, classId, variant);
    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 func_80032A68(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    Entity* other = EntityFindNearestEnemy(ctx->unk44);

    data->target.entity = other;
    if (other != NULL) {
        EntityData* otherData = other->data;

        data->target.generation = otherData->generation;
        data->props.targetTimer = data->props.targetPeriod;
        PathStateMeasure(
            &data->pathState, &otherData->pathState, &data->target);
    }
    return 1;
}

s32 func_80032AC8(ScriptCtx* ctx) {
    EntityTargetUpdate(ctx->unk44->data);
    return 1;
}

s32 func_80032AF4(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s8 result = 0;

    op = func_8003BF08();
    value = func_8003BF24() << 12;
    data = ctx->unk44->data;
    switch (op) {
    case 4:
        if (data->target.distance < value) {
            result = 1;
        }
        break;

    case 5:
        if (data->target.distance <= value) {
            result = 1;
        }
        break;

    case 6:
        if (data->target.distance > value) {
            result = 1;
        }
        break;

    case 7:
        if (data->target.distance >= value) {
            result = 1;
        }
        break;

    default:
        return 1;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80032C30(ScriptCtx* ctx) { return 1; }

s32 func_80032C38(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 dist;
    s8 result;

    op = func_8003BF08();
    value = func_8003BF24() << 12;
    data = ctx->unk44->data;
    if (data->props.flags & 0x80000) {
        dist = 0;
    } else {
        dist = data->pathState.groundY - data->pathState.y;
    }
    result = 0;
    switch (op) {
    case 0:
        if (!(data->props.flags & 0xC0000)) {
            result = 1;
        }
        break;

    case 1:
        if (data->props.flags & 0xC0000) {
            result = 1;
        }
        break;

    case 4:
        if (dist < value) {
            result = 1;
        }
        break;

    case 5:
        if (dist <= value) {
            result = 1;
        }
        break;

    case 6:
        if (dist > value) {
            result = 1;
        }
        break;

    case 7:
        if (dist >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80032DB8(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->animSpeed = value;
    return 1;
}

s32 func_80032DEC(ScriptCtx* ctx) {
    u8 index;
    EntityData* target;

    SCRIPT_READ8(index);
    target = ctx->unk44->data;
    target->animSpeed = ctx->unk8[index];
    return 1;
}

s32 func_80032E20(ScriptCtx* ctx) {
    u8 kind;
    s32 flags;
    u8 op;
    s32 value;
    EntityData* data;
    s32 result;
    s8 found;
    s32 mode;

    SCRIPT_READ8(kind);
    flags = func_8003BE8C();
    op = flags & 0x7F;
    value = func_8003BF24() << 12;
    data = ctx->unk44->data;
    mode = flags & 0x80;
    if (kind == 0x18) {
        if (data->props.unk45 == -1) {
            result = func_80018FC4(&data->pathState, mode | 1);
        } else {
            result = func_80018FC4(&data->pathState, mode | 2);
        }
    } else if (kind == 0x19) {
        if (data->props.unk45 == -1) {
            result = func_80018FC4(&data->pathState, mode | 2);
        } else {
            result = func_80018FC4(&data->pathState, mode | 1);
        }
    } else {
        result = func_80018FC4(&data->pathState, mode | 3);
    }
    found = 0;
    switch (op) {
    case 4:
        if (result < value) {
            found = 1;
        }
        break;

    case 5:
        if (result <= value) {
            found = 1;
        }
        break;

    case 6:
        if (result > value) {
            found = 1;
        }
        break;

    case 7:
        if (result >= value) {
            found = 1;
        }
        break;
    }
    D_8007B350.vars.unk31C = result;
    if (!found) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80033004(ScriptCtx* ctx) {
    u8 kind;
    u8 op;
    s32 value;
    EntityData* data;
    s32 result;
    s8 found;

    SCRIPT_READ8(kind);
    op = func_8003BE8C();
    value = func_8003BF24() << 12;
    data = ctx->unk44->data;
    if (kind == 0x18) {
        if (data->props.unk45 == -1) {
            result = func_800192A0(&data->pathState, 0);
        } else {
            result = func_800192A0(&data->pathState, 1);
        }
    } else if (kind == 0x19) {
        if (data->props.unk45 == -1) {
            result = func_800192A0(&data->pathState, 1);
        } else {
            result = func_800192A0(&data->pathState, 0);
        }
    } else {
        result = func_800192A0(&data->pathState, 2);
    }
    found = 0;
    switch (op) {
    case 4:
        if (result < value) {
            found = 1;
        }
        break;

    case 5:
        if (result <= value) {
            found = 1;
        }
        break;

    case 6:
        if (result > value) {
            found = 1;
        }
        break;

    case 7:
        if (result >= value) {
            found = 1;
        }
        break;
    }
    D_8007B350.vars.unk31C = result;
    if (!found) {
        func_8003BF84();
    }
    return 1;
}

s32 func_800331D4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BF08();
    EntityData* data;
    EntityData* otherData;
    Entity* other;

    data = ent->data;
    other = ScriptSelectEntity(ent, which);
    if (ent->unkC.half[1] != 5 || other == NULL ||
        other->unkC.half[1] != ent->unkC.half[1]) {
        return 1;
    }
    otherData = other->data;
    data->animFlags = otherData->animFlags;
    data->animTime = otherData->animCurTime;
    data->animSpeed = otherData->animSpeed;
    return 1;
}

s32 func_80033270(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    s32 x;
    s32 y;
    s32 z;
    u16 index;
    u16 indirect;
    u16 slot;
    Particle* node;

    if (ent->unkC.half[1] != 4) {
        x = func_8003BEA8();
        y = func_8003BEA8();
        z = func_8003BEA8();
        if (x & 0x4000) {
            x = ctx->unk8[x & 0x3FFF];
        }
        if (y & 0x4000) {
            y = ctx->unk8[y & 0x3FFF];
        }
        if (z & 0x4000) {
            z = ctx->unk8[z & 0x3FFF];
        }
        if (data->props.unkB8 == data->props.unkB6) {
            if (data->props.unkB6 != x) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (data->props.unkBA == data->props.unkB6) {
            if (data->props.unkB6 != y) {
                data->animTime = 0;
                data->animCurTime = 0;
            }
        } else if (
            data->props.unkBC == data->props.unkB6 && data->props.unkBC != z) {
            data->animTime = 0;
            data->animCurTime = 0;
        }
        data->props.unkB8 = x;
        data->props.unkBA = y;
        data->props.unkBC = z;
        data->animSpeed = 0x100;
        data->animFlags &= 0x7F;
    } else {
        index = func_8003BEA8();
        indirect = func_8003BEA8();
        slot = func_8003BEA8();
        if (indirect != 0) {
            index = ctx->unk8[slot];
        }
        node = ent->sprite;
        if (node != NULL) {
            SpriteInit(node->sprite, index);
            node->flags |= PARTICLE_LOOP;
            node->sprite->scale = data->props.scale;
        }
    }
    return 1;
}

s32 func_8003346C(ScriptCtx* ctx) {
    u8 arg = func_8003BE8C();
    Entity* ent = ctx->unk44;
    EntityData* data;
    Particle* node;

    switch (ent->unkC.half[1]) {
    case 5:
        data = ent->data;
        if (arg & 0x80) {
            ctx->unk8[arg & 0x7F] = data->animTime >> 8;
        } else {
            ctx->unk8[arg & 0x7F] = data->clip->frameCount;
        }
        break;

    case 4:
        node = ent->sprite;
        if (node != NULL) {
            if (arg & 0x80) {
                ctx->unk8[arg & 0x7F] = node->sprite->framePos >> 8;
            } else {
                ctx->unk8[arg & 0x7F] = node->sprite->sheet->frameCount;
            }
        }
        break;
    }
    return 1;
}

s32 func_80033534(ScriptCtx* ctx) {
    s32 index = func_8003BE8C();
    EntityData* data = ctx->unk44->data;
    s32 value;

    if (data->props.flags & 0x40000) {
        if (data->props.unk45 == -1) {
            value = -data->pathState.slope & 0xFFF;
        } else {
            value = data->pathState.slope & 0xFFF;
        }
    } else {
        value = 0;
    }
    ctx->unk8[index] = value;
    return 1;
}

s32 func_800335B0(Entity* ent, s32 arg1, s32 arg2) {
    EntityData* data;

    data = ent->data;
    if ((data->pathState.pathIndex == arg1) &&
        ((arg2 < 0) || (data->pathState.point == arg2))) {
        return 1;
    }
    return 0;
}

s32 func_800335F0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 mode;
    s32 anim;
    s16 frame;
    s8 result = 0;

    SCRIPT_READ8(mode);
    anim = func_8003BE8C();
    frame = func_8003BEA8();
    switch (mode) {
    case 0:
        if (func_800335B0(ent, anim, frame)) {
            result = 1;
        }
        break;

    case 1:
        if (!func_800335B0(ent, anim, frame)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80033710(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 op;
    s8 result;

    op = *g_ScriptPc;
    g_ScriptPc += 4;
    result = 0;
    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation == data->target.generation) {
            switch (op) {
            case 0x10:
                if (data->pathState.pathIndex == other->pathState.pathIndex) {
                    result = 1;
                }
                break;

            case 0x11:
                if (data->pathState.pathIndex != other->pathState.pathIndex) {
                    result = 1;
                }
                break;
            }
        }
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80033814(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk8 = value << 12;
    return 1;
}

s32 func_8003384C(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;

    target->props.unkC = func_8003BF24();
    target->props.unkE = func_8003BF24();
    return 1;
}

s32 func_80033898(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk10 = value << 12;
    return 1;
}

s32 func_800338D0(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk14 = value << 12;
    return 1;
}

void func_80033908(EntityProps* arg0, s32 arg1) {
    s32 value = (arg0->unk8 * arg1) >> 8;

    if ((arg0->flags & 0x80) && (arg0->unk45 != 1)) {
        arg0->velocity[0].targetSpeed = -value;
    } else {
        arg0->velocity[0].targetSpeed = value;
    }
    arg0->flags |= 0x08000000;
}

s32 func_8003395C(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    func_80033908(&target->props, value);
    return 1;
}

s32 func_800339A0(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;
    EntityData* target;

    g_ScriptPc++;
    target = ctx->unk44->data;
    func_80033908(&target->props, ctx->unk8[index]);
    return 1;
}

s32 func_800339E8(ScriptCtx* ctx) {
    u8 index;
    EntityData* target;

    SCRIPT_READ8(index);
    target = ctx->unk44->data;
    func_80033908(&target->props, ctx->unk8[index]);
    target->props.velocity[0].speed = target->props.velocity[0].targetSpeed;
    return 1;
}

s32 func_80033A44(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    func_80033908(&target->props, value);
    target->props.velocity[0].speed = target->props.velocity[0].targetSpeed;
    return 1;
}

s32 func_80033A9C(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;

    product = data->props.unk8 * func_8003BF24();
    data->props.flags |= 0x20000000;
    data->props.velocity[2].targetSpeed = product >> 8;
    return 1;
}

s32 func_80033AEC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->unk8[func_8003BE8C()];
    value = data->props.unk8 * value >> 8;
    data->props.flags |= 0x20000000;
    data->props.velocity[2].targetSpeed = value;
    return 1;
}

s32 func_80033B44(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 op = func_8003BE8C();
    s32 value = func_8003BF24();
    EntityData* data = ent->data;

    if (op & 0x80) {
        value = ctx->unk8[value];
    } else {
        value <<= 12;
    }
    switch (op & 0xF) {
    case 1:
        PathMove(&data->pathState, value, data->props.width);
        break;

    case 2:
        data->pathState.y += value;
        ent->matrix.t[1] += value;
        break;

    case 4:
        data->pathState.z += value;
        break;
    }
    return 1;
}

void func_80033C3C(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case 1:
        axis = &data->props.rot[0];
        break;
    case 2:
        axis = &data->props.rot[1];
        break;
    case 4:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->target = value;
    axis->angle = value;
    axis->flags &= ~1;
}

s32 func_80033CBC(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = func_8003BF24();
    func_80033C3C(ctx->unk44, which, value);
    return 1;
}

s32 func_80033D08(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    func_80033C3C(ctx->unk44, which, ctx->unk8[index]);
    return 1;
}

void func_80033D58(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case 1:
        axis = &data->props.rot[0];
        break;
    case 2:
        axis = &data->props.rot[1];
        break;
    case 4:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->target += value;
    axis->angle += value;
}

s32 func_80033DDC(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = func_8003BF24();
    func_80033D58(ctx->unk44, which, value);
    return 1;
}

s32 func_80033E28(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    func_80033D58(ctx->unk44, which, ctx->unk8[index]);
    return 1;
}

void func_80033E78(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case 1:
        axis = &data->props.rot[0];
        break;
    case 2:
        axis = &data->props.rot[1];
        break;
    case 4:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->flags |= 1;
    axis->target = value;
}

s32 func_80033EF4(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = func_8003BF24();
    func_80033E78(ctx->unk44, which, value);
    return 1;
}

s32 func_80033F40(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    func_80033E78(ctx->unk44, which, ctx->unk8[index]);
    return 1;
}

void func_80033F90(Entity* ent, u8 which, s16 value) {
    EntityData* data = ent->data;
    RotAxis* axis;

    switch (which) {
    case 1:
        axis = &data->props.rot[0];
        break;
    case 2:
        axis = &data->props.rot[1];
        break;
    case 4:
        axis = &data->props.rot[2];
        break;
    default:
        g_ErrorCount++;
        return;
    }
    axis->flags &= ~1;
    axis->target = value;
}

s32 func_8003400C(ScriptCtx* ctx) {
    u8 which;
    s32 value;

    SCRIPT_READ8(which);
    value = func_8003BF24();
    func_80033F90(ctx->unk44, which, value);
    return 1;
}

s32 func_80034058(ScriptCtx* ctx) {
    u8 which;
    u8 index;

    SCRIPT_READ8(which);
    SCRIPT_READ8(index);
    func_80033F90(ctx->unk44, which, ctx->unk8[index]);
    return 1;
}

// Starts a loop at the next instruction: func_80034128 jumps back to it
// while the count lasts (a base plus a random part).
s32 func_800340A8(ScriptCtx* ctx) {
    s16 count = func_8003BEA8();
    u16 range = func_8003BEA8();

    if (range != 0) {
        count += RngBelow(range);
    }
    ctx->unk5A = count;
    ctx->unk5C = g_ScriptPc;
    return 1;
}

s32 func_80034128(ScriptCtx* ctx) {
    if (ctx->unk5C == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    if (--ctx->unk5A != 0) {
        g_ScriptPc = ctx->unk5C;
    } else {
        ctx->unk5C = NULL;
    }
    return 1;
}

s32 func_80034180(ScriptCtx* ctx) {
    s32 lo = g_ScriptPc[0];
    s32 hi = g_ScriptPc[1];

    g_ScriptPc += 2;
    g_ScriptPc = ctx->unk4C + (lo | (hi << 8));
    return 1;
}

// Calls the subroutine at an offset from `unk4C`; `unk60` keeps the return
// address, so calls do not nest.
s32 func_800341B4(ScriptCtx* ctx) {
    u16 offset;

    if (ctx->unk60 != NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    offset = func_8003BEA8();
    ctx->unk60 = g_ScriptPc;
    g_ScriptPc = ctx->unk4C + offset;
    return 1;
}

s32 func_8003420C(ScriptCtx* ctx) {
    u8* saved = ctx->unk60;

    if (saved == NULL) {
        g_ScriptPc = NULL;
        return 0;
    }
    g_ScriptPc = saved;
    ctx->unk60 = NULL;
    return 1;
}

// Saves the return address of a subroutine call in a slot.
s32 func_80034234(ScriptCtx* ctx) {
    s32 index = func_8003BF08();

    ctx->unk8[index] = (s32)ctx->unk60;
    ctx->unk60 = NULL;
    return 1;
}

s32 func_80034264(ScriptCtx* ctx) {
    s32 index = func_8003BF08();

    ctx->unk60 = (u8*)ctx->unk8[index];
    return 1;
}

s32 func_80034294(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.gravityScale = value;
    return 1;
}

s32 func_800342C8(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk2C = value;
    return 1;
}

s32 func_800342FC(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk20 = value << 12;
    return 1;
}

s32 func_80034334(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    s32 max = func_8003BF24();
    EntityData* data = ctx->unk44->data;

    if (max != value) {
        value = RngRange(value, max);
    }
    value *= data->props.unk20 >> 8;
    if (value < data->props.velocity[1].speed) {
        data->props.velocity[1].speed = value;
    }
    return 1;
}

s32 func_800343CC(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk30 = value;
    return 1;
}

s32 func_80034400(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.hitPoints = value;
    return 1;
}

s32 func_80034434(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.attack = value;
    return 1;
}

s32 func_80034468(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s16 value;
    s16 inverse;
    s16 factor;
    s32 x;
    s32 y;
    s32 z;

    factor = func_8003BF24();
    value = (factor * data->props.scale) >> 8;
    inverse = 0x10000 / value;
    factor = func_8003BF24();
    x = ((inverse - data->props.axisScale[0]) * factor) >> 12;
    y = ((value - data->props.axisScale[1]) * factor) >> 12;
    z = ((inverse - data->props.axisScale[2]) * factor) >> 12;
    if (x < 0) {
        x = -x;
    }
    if (y < 0) {
        y = -y;
    }
    if (z < 0) {
        z = -z;
    }
    data->props.axisScaleStep[0] = x;
    data->props.axisScaleTarget[0] = inverse;
    data->props.axisScaleTarget[1] = value;
    data->props.axisScaleTarget[2] = inverse;
    data->props.axisScaleStep[1] = y;
    data->props.axisScaleStep[2] = z;
    return 1;
}

s32 func_80034578(ScriptCtx* ctx) {
    EntityData* data;
    u8 mask;
    s16 value;
    s16 factor;
    s16 prev[3];
    s16 delta;
    s32 i;

    mask = func_8003BE8C();
    data = ctx->unk44->data;
    value = (func_8003BF24() * data->props.scale) >> 8;
    factor = func_8003BF24();
    if (factor != 0) {
        prev[0] = data->props.axisScale[0];
        prev[1] = data->props.axisScale[1];
        prev[2] = data->props.axisScale[2];
    } else {
        prev[0] = value;
        prev[1] = value;
        prev[2] = value;
    }
    for (i = 0; i < 3; i++) {
        if ((mask >> i) & 1) {
            delta = ((value - data->props.axisScale[i]) * factor) >> 12;
            if (delta < 0) {
                delta = -delta;
            }
            data->props.axisScaleStep[i] = delta;
            data->props.axisScaleTarget[i] = value;
            data->props.axisScale[i] = prev[i];
        }
    }
    return 1;
}

s32 func_8003469C(ScriptCtx* ctx) {
    u8 count;
    u8 flags;
    u16 value;
    Entity* ent;
    Entity* node;

    count = func_8003BE8C();
    flags = func_8003BE8C();
    value = func_8003BEA8();
    ent = ctx->unk44;
    if (flags & 0x80) {
        value = ctx->unk8[value];
        flags &= 0x7F;
    }
    node = ent->parts;
    while (count-- != 0) {
        if (node == NULL) {
            break;
        }
        node = node->next;
    }
    if (node == NULL) {
        g_ErrorCount++;
        return 1;
    }
    if (flags & 1) {
        node->unk38.half[0] = value;
    }
    if (flags & 2) {
        node->unk38.half[1] = value;
    }
    if (flags & 4) {
        node->unk3C = value;
    }
    return 1;
}

s32 func_80034788(ScriptCtx* ctx) {
    Entity* node = ctx->unk44->parts;
    u8 count;
    u8 mode;

    count = func_8003BE8C();
    mode = func_8003BE8C();
    while (count-- != 0) {
        if (node == NULL) {
            return 1;
        }
        node = node->next;
    }
    if (node == NULL) {
        return 1;
    }
    switch (mode) {
    case 0:
        node->unkC.half[0] |= PART_HIDE;
        break;

    case 1:
        node->unkC.half[0] &= ~PART_HIDE;
        break;
    }
    return 1;
}

s32 func_8003482C(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk38 = value;
    return 1;
}

s32 func_80034860(ScriptCtx* ctx) {
    VECTOR delta;
    EntityData* data = ctx->unk44->data;
    s32 value;

    delta.vx = (data->pathState.x - g_CameraPosition[0]) >> 12;
    delta.vy = (data->pathState.y - g_CameraPosition[1]) >> 12;
    delta.vz = (data->pathState.z - g_CameraPosition[2]) >> 12;
    value = ApproxDist3d(&delta) - 4000;
    if (value < 0) {
        value = 0;
    }
    if (value > 0x4000) {
        value = 0x4000;
    }
    value = 0x3FFF - (value * 0x3FFF >> 14);
    if (value > 0x3FFF) {
        value = 0x3FFF;
    }
    if (value < 0) {
        value = 0;
    }
    return value;
}

s32 func_80034920(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value = ((data->unk3F8 - D_80081258.unk4) >> 2) + 0x40;

    if (value < 0x20) {
        value = 0x20;
    }
    if (value >= 0x60) {
        value = 0x5F;
    }
    return value;
}

s32 func_8003496C(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 slot;
    s32 value;
    s32 param;
    s32 result;
    s32 mode;

    id = func_8003BEA8();
    flags = func_8003BE8C();
    slot = func_8003BE8C();
    if (flags & 0x80) {
        value = 0x3FFF;
        param = 0x40;
    } else {
        value = func_80034860(ctx);
        param = func_80034920(ctx);
    }
    if (slot != 0x80) {
        value = (value * ctx->unk8[slot]) >> 16;
    }
    mode = 1;
    if (flags & 0x20) {
        mode = 0;
    }
    if (value <= 0 && !(flags & 0x40)) {
        value = 1;
    }
    if (flags & 0x10) {
        id = ctx->unk8[id];
    }
    if (value != 0) {
        result = func_8004F5F4(id, value, param, mode);
    } else {
        result = -1;
    }
    if (!(flags & 0x40)) {
        ctx->unk8[flags & 0xF] = result;
    }
    return 1;
}

s32 func_80034AA0(ScriptCtx* ctx) {
    s32 id;
    s32 flags;
    s32 slot;
    s32 value;
    s32 param;
    s32 param2;

    id = func_8003BEA8();
    flags = func_8003BF08();
    slot = func_8003BE8C();
    param2 = func_8003BE8C();
    if (flags & 0x80) {
        value = 0x3FFF;
        param = 0x40;
    } else {
        value = func_80034860(ctx);
        param = func_80034920(ctx);
    }
    if (slot != 0x80) {
        value = (value * ctx->unk8[slot]) >> 16;
    }
    if (param2 == 0x80) {
        param2 = 0x7F;
    } else {
        param2 = (ctx->unk8[param2] >> 9) - 1;
    }
    if (value <= 0) {
        value = 1;
    }
    if (flags & 0x10) {
        id = ctx->unk8[id];
    }
    func_80050024(ctx->unk8[flags & 0xF], id, value, param, param2);
    return 1;
}

s32 func_80034BE8(ScriptCtx* ctx) {
    s8 op;
    s8 slot;
    EntityData* data;
    s8 value;
    s32 angle;
    s32 diff;

    angle = 0;
    op = func_8003BF08();
    slot = func_8003BF08();
    data = ctx->unk44->data;
    value = op;
    switch (op) {
    case 2:
        value = data->target.side;
        break;

    case 3:
        value = -data->target.side;
        break;

    case 4:
        value = -data->props.unk45;
        break;

    case 5:
        angle = ctx->unk8[slot];
        break;
    }
    data->props.unk45 = value;
    if (value != 5) {
        if (value == -1) {
            angle = -0x800;
        }
    }
    if (data->props.unkB0 == angle) {
        return 1;
    }
    data->props.unkB0 = angle;
    switch (data->props.flags & 3) {
    case 0:
        data->props.unkB4 = 0;
        data->props.unk46 = data->props.unkB0;
        break;

    case 1:
        diff = (data->props.unk46 - data->props.unkB0) & 0xFFF;
        if (diff == 0) {
            data->props.unkB4 = 0;
        } else if (diff > 0x800) {
            data->props.unkB4 = data->props.unkB2;
        } else {
            data->props.unkB4 = -data->props.unkB2;
        }
        break;

    case 2:
        diff = data->props.unkB0 - data->props.unk46;
        if (diff > 0x800) {
            diff -= 0x1000;
        } else if (diff < -0x800) {
            diff += 0x1000;
        }
        data->props.unkB4 = (diff * data->props.unkB2) >> 12;
        break;
    }
    return 1;
}

s32 func_80034DA8(ScriptCtx* ctx) {
    s32 mode = func_8003BF08();
    s32 value;
    EntityData* data;

    value = func_8003BF24();
    data = ctx->unk44->data;
    data->props.unkB2 = value;
    data->props.flags = (data->props.flags & ~3) | mode;
    return 1;
}

s32 func_80034DFC(ScriptCtx* ctx) {
    u8 op;
    s32 value;
    EntityData* data;
    s32 cur;
    s32 result;

    op = func_8003BF08();
    value = func_8003BF24();
    data = ctx->unk44->data;
    cur = data->animTime >> 8;
    result = 0;
    switch (op) {
    case 2:
        if (cur == value) {
            result = 1;
        }
        break;

    case 3:
        if (cur != value) {
            result = 1;
        }
        break;

    case 4:
        if (cur < value) {
            result = 1;
        }
        break;

    case 5:
        if (cur <= value) {
            result = 1;
        }
        break;

    case 6:
        if (cur > value) {
            result = 1;
        }
        break;

    case 7:
        if (cur >= value) {
            result = 1;
        }
        break;

    case 8:
        if (data->animFlags & 0x80) {
            result = 1;
        }
        break;

    case 9:
        if (!(data->animFlags & 0x80)) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80034F7C(ScriptCtx* ctx) {
    u8 op;
    EntityData* data;
    EntityData* other;
    s8 result;

    SCRIPT_READ8(op);
    data = ctx->unk44->data;
    result = 0;
    switch (op) {
    case 0x12:
        if (data->props.unk45 == -1) {
            result = 1;
        }
        break;

    case 0x13:
        if (data->props.unk45 == 1) {
            result = 1;
        }
        break;

    case 0x14:
        if (data->props.unk45 == data->target.side) {
            result = 1;
        }
        break;

    case 0x15:
        if (data->props.unk45 != data->target.side) {
            result = 1;
        }
        break;

    case 0x1E:
        if (data->target.entity != NULL) {
            other = data->target.entity->data;
            if (other->generation == data->target.generation) {
                if ((other->props.unk45 == -1 && data->target.side == 1) ||
                    (other->props.unk45 == 1 && data->target.side == -1)) {
                    result = 1;
                }
            }
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_8003510C(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;

    target->animFlags = func_8003BF08();
    return 1;
}

s32 func_80035130(ScriptCtx* ctx) {
    s32 a = func_8003BF24();
    s32 b = func_8003BF24();

    D_80077760 = ActorCreateAtParent(ctx->unk44, a, b);
    return 1;
}

s32 func_80035188(ScriptCtx* ctx) {
    s8 mode;
    EntityData* data;

    SCRIPT_READ8(mode);
    data = ctx->unk44->data;
    data->flags.half[0] |= D_8006EEA8[mode];
    return mode == 2;
}

s32 func_800351D4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    func_8001938C_Out out;
    s8 found = 0;

    data->props.unk110.unk0 = 0xFFFF;
    if (func_8001938C(data, &out)) {
        if (out.unk6 == -1) {
            if (data->props.unk45 == -1) {
                found = 1;
            }
        } else if (data->props.unk45 == 1) {
            found = 1;
        }
        if (found) {
            data->props.unk110 = out;
        }
    }
    if (!found) {
        func_8003BF84();
    }
    return 1;
}

s32 func_800352E8(ScriptCtx* ctx) {
    s32 mode;
    s32 value;
    EntityData* data;
    s32 delta;

    mode = func_8003BE8C();
    value = func_8003BE8C();
    value = ctx->unk8[value];
    data = ctx->unk44->data;
    if (data->pathState.paths == 0 || data->props.unk110.unk0 == 0xFFFF) {
        return 1;
    }
    PathPlace(&data->pathState, data->props.unk110.unk0,
              data->props.unk110.unk2, data->props.unk110.unk4);
    if (mode == 1) {
        value = 10 - value;
    }
    if (value < 0) {
        data->pathState.y =
            data->props.unk110.unk8 + (data->pathState.height << 12);
    } else {
        data->pathState.y = data->props.unk110.unk8 +
                            ((data->pathState.height * value / 10) << 12);
    }
    delta = 0;
    if (data->props.unk110.unk6 == -1) {
        if (value >= 0 && value <= 5) {
            delta = (-(data->props.width << 12) * (5 - value)) / 5;
        }
    } else if (value >= 0 && value <= 5) {
        delta = ((data->props.width << 12) * (5 - value)) / 5;
    }
    if (delta != 0) {
        PathMove(&data->pathState, delta, data->props.width);
    }
    data->props.velocity[0].speed = 0;
    data->props.velocity[1].speed = 0;
    data->props.velocity[2].speed = 0;
    data->props.velocity[0].targetSpeed = 0;
    data->props.velocity[1].targetSpeed = 0;
    data->props.velocity[2].targetSpeed = 0;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.unkAC = 0;
    return 1;
}

s32 func_8003549C(ScriptCtx* ctx) {
    s16 result = 0;
    s32 port = func_8003BE8C();
    s32 mask = func_8003BF48();
    EntityData* data;

    if ((mask & 0xC) == 0xC) {
        data = ctx->unk44->data;
        if (data->props.unk45 == -1) {
            mask &= ~4;
        } else {
            mask &= ~8;
        }
    }
    if (port & 4) {
        if (!(port & 2)) {
            if (D_8007C788[port & 1].unk4 & mask) {
                result = 1;
            }
        } else {
            if (!(D_8007C788[port & 1].unk4 & mask)) {
                result = 1;
            }
        }
    } else {
        if (!(port & 2)) {
            if (D_8007C788[port & 1].unk0 & mask) {
                result = 1;
            }
        } else {
            if (!(D_8007C788[port & 1].unk0 & mask)) {
                result = 1;
            }
        }
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

// Tests the object's target (EntityData.target) against the operand and
// skips the next instruction when the test fails; op 0 holds when there is no
// valid target.
s32 func_80035648(ScriptCtx* ctx) {
    u8 op = func_8003BE8C();
    s32 value = func_8003BF24();
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    s32 result = 0;

    if (data->target.entity != NULL &&
        (other = data->target.entity->data)->generation ==
            data->target.generation) {
        switch (op) {
        case 0:
            if (data->target.entity == NULL) {
                result = 1;
            }
            break;
        case 1:
            if (data->target.entity != NULL) {
                result = 1;
            }
            break;
        case 10:
            if (data->target.side == -1) {
                result = 1;
            }
            break;
        case 11:
            if (data->target.side == 1) {
                result = 1;
            }
            break;
        case 24:
            if (data->props.unk45 == data->target.side) {
                result = 1;
            }
            break;
        case 25:
            if (data->props.unk45 != data->target.side) {
                result = 1;
            }
            break;
        case 12:
            if ((data->target.heightDiff >> 12) < value) {
                result = 1;
            }
            break;
        case 13:
            if ((data->target.heightDiff >> 12) > value) {
                result = 1;
            }
            break;
        case 14:
            if (other->list == value) {
                result = 1;
            }
            break;
        case 22:
            if (other->list != value) {
                result = 1;
            }
            break;
        case 15:
            if (other->classId == value) {
                result = 1;
            }
            break;
        case 23:
            if (other->classId != value) {
                result = 1;
            }
            break;
        case 27:
            if (other->variant == value) {
                result = 1;
            }
            break;
        case 28:
            if (other->variant != value) {
                result = 1;
            }
            break;
        }
    } else if (op == 0) {
        result = 1;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_800358AC(ScriptCtx* ctx) {
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    ctx->unk58 = value;
    return 0;
}

// Waits a random number of frames, between the two bytes that follow.
s32 func_800358D0(ScriptCtx* ctx) {
    u8 min;
    u8 max;

    SCRIPT_READ8(min);
    SCRIPT_READ8(max);
    ctx->unk58 = RngRange(min, max + 1);
    return 0;
}

s32 func_80035924(ScriptCtx* ctx) {
    s32 kind = func_8003BE8C();
    EntityData* data = ctx->unk44->data;

    switch (kind) {
    case 8:
        if (data->animFlags & 0x80) {
            data->animFlags &= 0x7F;
            return 1;
        }
        break;
    case 0x1D:
        if (data->props.unkB4 == 0) {
            return 1;
        }
        break;
    default:
        ctx->unk58 = 1;
        return 1;
    }
    // Not yet: wait a frame and run this instruction again.
    ctx->unk58 = 1;
    g_ScriptPc -= 2;
    return 0;
}

s32 func_800359BC(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk24 = value << 12;
    return 1;
}

s32 func_800359F4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;

    product = data->props.unk24 * func_8003BF24();
    data->props.flags |= 0x10000000;
    data->props.velocity[1].targetSpeed = product >> 8;
    return 1;
}

s32 func_80035A44(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 product;
    s32 value;

    product = data->props.unk24 * func_8003BF24();
    data->props.flags |= 0x10000000;
    value = product >> 8;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}

s32 func_80035A98(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->unk8[func_8003BE8C()];
    value = data->props.unk24 * value >> 8;
    data->props.flags |= 0x10000000;
    data->props.velocity[1].targetSpeed = value;
    return 1;
}

s32 func_80035AF0(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 value;

    // Operand and result share value: dying twice, it gets the ROM's $v1.
    value = ctx->unk8[func_8003BE8C()];
    value = data->props.unk24 * value >> 8;
    data->props.flags |= 0x10000000;
    data->props.velocity[1].targetSpeed = value;
    data->props.velocity[1].speed = value;
    return 1;
}

s32 func_80035B4C(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk18 = value << 12;
    return 1;
}

s32 func_80035B84(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    EntityData* target = ctx->unk44->data;

    target->props.unk1C = value << 12;
    return 1;
}

s32 func_80035BBC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    u8 expect = func_8003BE8C();
    s32 value = func_8003BE8C();
    s32 found = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (value == data->pathState.pathFlags[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80035C88(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 expect;
    s32 value;
    s32 found;
    s32 i;

    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation != data->target.generation) {
            func_8003BF84();
            return 1;
        }
    } else {
        func_8003BF84();
        return 1;
    }
    expect = func_8003BE8C();
    value = func_8003BE8C();
    found = 0;
    for (i = 0; i < 2; i++) {
        if (value == other->pathState.pathFlags[i]) {
            found = 1;
            break;
        }
    }
    if (found != expect) {
        func_8003BF84();
    }
    return 1;
}

// Runs the s_ScriptNatives command whose index follows in the stream.
s32 func_80035E08(ScriptCtx* ctx) {
    ScriptNativeDispatch(ctx, func_8003BEA8());
    return 1;
}

// Runs the D_8006FC94 command whose index follows in the stream.
s32 func_80035E40(ScriptCtx* ctx) {
    func_8004AE80(ctx, func_8003BEA8());
    return 1;
}

// Random branch: takes the first of `count` entries whose chance is at least a
// roll in 0..0x7F and jumps the stream to its offset (with bit 0x80 of the
// count, calls it like func_800341B4). With no entries, one chance byte decides
// whether the next command is skipped.
s32 func_80035E78(ScriptCtx* ctx) {
    u32 chance[16];
    u16 offset[16];
    u32 roll = RngNext() & 0x7F;
    u8 count = func_8003BE8C();
    u8 call;
    s32 i;

    if (count == 0) {
        chance[0] = func_8003BE8C();
        if (chance[0] < roll) {
            func_8003BF84();
        }
        return 1;
    }
    call = count & 0x80;
    count &= 0x7F;
    for (i = 0; i < count; i++) {
        chance[i] = func_8003BE8C();
        offset[i] = func_8003BEA8();
    }
    for (i = 0; i < count; i++) {
        if (chance[i] >= roll) {
            if (!call) {
                g_ScriptPc = ctx->unk4C + offset[i];
                break;
            }
            if (ctx->unk60 != NULL) {
                g_ScriptPc = NULL;
                return 0;
            }
            ctx->unk60 = g_ScriptPc;
            g_ScriptPc = ctx->unk4C + offset[i];
            break;
        }
    }
    return 1;
}

static inline s32 clampIndex(s32 index, s32 count) {
    if (index < 0 || index >= count) {
        index = count - 1;
    }
    return index;
}

// Jump table: `count` offsets from `unk4C` follow, and `unk8[mode & 0x7F]`
// picks one (the last when out of range). Bit 7 of `mode` makes it a call,
// as func_800341B4: `unk60` keeps the address after the table.
s32 func_80036040(ScriptCtx* ctx) {
    u8 count;
    s32 mode;
    s32 index;
    s32 offset;

    count = func_8003BE8C();
    mode = func_8003BE8C();
    index = clampIndex(ctx->unk8[mode & 0x7F], count);
    g_ScriptPc += index * 2;
    offset = func_8003BEA8();
    g_ScriptPc += (count - ++index) * 2;
    if (!(mode & 0x80)) {
        g_ScriptPc = ctx->unk4C + offset;
    } else {
        if (ctx->unk60 != NULL) {
            g_ScriptPc = NULL;
            return 0;
        }
        ctx->unk60 = g_ScriptPc;
        g_ScriptPc = ctx->unk4C + offset;
    }
    return 1;
}

s32 func_8003611C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 which = func_8003BE8C();
    s16 result = 0;

    ent = ScriptSelectEntity(ent, which & 0x7F);
    if (ent != NULL) {
        result = ent->unkC.half[1] == 4;
    }
    if (which & 0x80) {
        result = !result;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80036200(ScriptCtx* ctx) {
    s32 which = func_8003BE8C();
    s16 found = ScriptSelectEntity(ctx->unk44, which & 0x7F) != NULL;

    if (which & 0x80) {
        found ^= 1;
    }
    if (!found) {
        func_8003BF84();
    }
    return 1;
}

s32 func_800362B8(ScriptCtx* ctx) {
    u8 which;
    u8 index;
    EntityData* data;

    SCRIPT_READ8(which);
    index = func_8003BE8C();
    data = ctx->unk44->data;
    switch (which) {
    case 0:
        D_80077718 = ctx->unk44;
        break;
    case 1:
        ctx->unk44 = D_80077718;
        break;
    case 2:
        ctx->unk44 = data->target.entity;
        break;
    case 3:
        ctx->unk44 = D_80077760;
        break;
    case 4:
        ctx->unk44 = data->held;
        break;
    case 5:
        ctx->unk44 = data->parent;
        break;
    case 6:
        ctx->unk44 = data->contact;
        break;
    case 7:
        ctx->unk44 = g_PlayerEntity;
        break;
    case 8:
        ctx->unk44 = (Entity*)ctx->unk8[index];
        break;
    }
    return 1;
}

s32 func_800363A0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    EntityData* other;
    Entity* target;
    u8 mode;
    u8 index;

    ent = ctx->unk44;
    if (IS_BAD_PTR(ent) || IS_BAD_PTR(data = ent->data)) {
        g_ErrorCount += 1;
        return 1;
    }
    mode = func_8003BF08();
    index = func_8003BF08();
    switch (mode) {
    case 0:
        data->target.unk4 = data->target.entity;
        data->target.unkC = data->target.generation;
        break;
    case 1:
        data->target.generation = data->target.unkC;
        data->target.entity = target = data->target.unk4;
        if (target == NULL) {
            break;
        }
        other = target->data;
        if (other->generation != data->target.generation) {
            data->target.entity = NULL;
            break;
        }
        if (IS_BAD_PTR(target)) {
            data->target.entity = NULL;
            data->target.generation = 0;
            g_ErrorCount += 1;
            break;
        }
        EntityTargetUpdateNow(data);
        return 1;
    case 2:
        target = data->contact;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 3:
        target = D_80077760;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 4:
        target = data->parent;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 5:
        target = data->held;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 6:
        target = g_PlayerEntity;
        if (target != NULL) {
            other = target->data;
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            return 1;
        }
        data->target.entity = NULL;
        break;
    case 7:
        target = (Entity*)ctx->unk8[index];
        if (target != NULL) {
            other = target->data;
            if (other->generation == 0 ||
                (other->flags.half[0] & (ENTITY_DEAD | ENTITY_REMOVE))) {
                data->target.entity = NULL;
                break;
            }
            data->target.entity = target;
            data->target.generation = other->generation;
            EntityTargetUpdateNow(data);
            break;
        }
        data->target.entity = NULL;
        break;
    default:
        g_ErrorCount += 1;
        break;
    }
    return 1;
}

s32 func_80036638(ScriptCtx* ctx) {
    s32 result = 0;
    u8 mode = func_8003BE8C();
    s32 value = func_8003BF24();
    EntityData* data = ctx->unk44->data;
    EntityProps* obj = &data->props;

    value <<= 12;
    switch (mode) {
    case 4:
        if (obj->unkAC < value) {
            result = 1;
        }
        break;
    case 5:
        if (obj->unkAC <= value) {
            result = 1;
        }
        break;
    case 6:
        if (obj->unkAC > value) {
            result = 1;
        }
        break;
    case 7:
        if (obj->unkAC >= value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80036784(ScriptCtx* ctx) {
    u32 mask = func_8003BECC();
    u8 set;
    EntityData* data;

    SCRIPT_READ8(set);
    data = ctx->unk44->data;
    if (set) {
        data->props.flags |= mask;
    } else {
        data->props.flags &= ~mask;
    }
    return 1;
}

s32 func_800367FC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    u8 expect;
    u8 value;

    SCRIPT_READ8(expect);
    SCRIPT_READ8(value);
    if ((value == data->pathState.surface) != expect) {
        func_8003BF84();
    }
    return 1;
}

// Restarts one of the object's three scripts at `offset` (0xFFFF stops it);
// if it is the calling script, the stream goes on from there. A macro: as an
// inline function GCC merges the three copies, which the ROM keeps apart.
#define RESTART(script, offset)                                                \
    if ((offset) != 0xFFFF) {                                                  \
        (script).pc = (script).unk4C + (offset);                               \
    } else {                                                                   \
        (script).pc = NULL;                                                    \
    }                                                                          \
    (script).unk58 = 1;                                                        \
    (script).unk5C = NULL;                                                     \
    (script).unk60 = NULL;                                                     \
    if (ctx == &(script)) {                                                    \
        g_ScriptPc = ctx->pc;                                                  \
    }

s32 func_8003689C(ScriptCtx* ctx) {
    u8 which;
    u16 offset;
    EntityData* data;

    SCRIPT_READ8(which);
    offset = func_8003BEA8();
    data = ctx->unk44->data;
    switch (which) {
    case 0:
        RESTART(data->unk30, offset);
        break;
    case 1:
        RESTART(data->unk94, offset);
        break;
    case 2:
        RESTART(data->mainThread, offset);
        break;
    }
    return 1;
}

s32 func_800369E4(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    u8 op;
    u8 value;
    u8 result;

    if (data->target.entity != NULL) {
        other = data->target.entity->data;
        if (other->generation != data->target.generation) {
            other = NULL;
        }
    } else {
        other = NULL;
    }
    SCRIPT_READ8(op);
    value = func_8003BE8C();
    result = 0;
    switch (op) {
    case 0:
        data->props.unk44 = value;
        result = 1;
        break;

    case 1:
        if (data->props.unk44 == value) {
            result = 1;
        }
        break;

    case 2:
        if (data->props.unk44 != value) {
            result = 1;
        }
        break;

    case 3:
        if (other != NULL && other->props.unk44 == value) {
            result = 1;
        }
        break;

    case 4:
        if (other != NULL && other->props.unk44 != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80036B50(ScriptCtx* ctx) {
    u16 var_v0;
    u8 temp_v1;
    EntityData* data;

    temp_v1 = *g_ScriptPc;
    g_ScriptPc += 1;
    data = ctx->unk44->data;
    if (temp_v1 & 0xFF) {
        var_v0 = data->flags.half[0] & 0xFFFB;
    } else {
        var_v0 = data->flags.half[0] | 4;
    }
    data->flags.half[0] = var_v0;
    return 1;
}

void func_80036B9C(u8* data, u8 field, s32 value) {
    u8* var;

    if (field > 0x80) {
        return;
    }
    var = data + D_8006EEB0[field].offset;
    switch (D_8006EEB0[field].size) {
    case 1:
        *var = value;
        break;
    case 2:
        *(s16*)var = value;
        break;
    case 4:
        *(s32*)var = value;
        break;
    }
}

s32 func_80036C18(u8* data, u8 field) {
    u8* var;

    if (field > 0x80) {
        return 0;
    }
    var = data + D_8006EEB0[field].offset;
    switch (D_8006EEB0[field].size) {
    case 1:
        return *(s8*)var;
    case 2:
        return *(s16*)var;
    case 4:
        return *(s32*)var;
    }
    g_ErrorCount++;
    return 0;
}

void func_80036CC4(u8* data, u8 field, s32 value) {
    u8* var;

    if (field > 0x80) {
        return;
    }
    var = data + D_8006EEB0[field].offset;
    switch (D_8006EEB0[field].size) {
    case 1:
        *var += value;
        break;
    case 2:
        *(s16*)var += value;
        break;
    case 4:
        *(s32*)var += value;
        break;
    }
}

void func_80036D64(u8* data, u8 field, u8 op, s32 value) {
    u8* var;
    u8 size;
    s32 current;

    if (field > 0x80) {
        return;
    }
    var = data + D_8006EEB0[field].offset;
    size = D_8006EEB0[field].size;
    switch (size) {
    case 1:
        current = *(s8*)var;
        break;
    case 2:
        current = *(s16*)var;
        break;
    case 4:
        current = *(s32*)var;
        break;
    default:
        g_ErrorCount++;
        return;
    }
    switch (op) {
    case 0:
        current |= value;
        break;
    case 1:
        current &= value;
        break;
    }
    switch (size) {
    case 1:
        *var = current;
        break;
    case 2:
        *(s16*)var = current;
        break;
    case 4:
        *(s32*)var = current;
        break;
    }
}

s32 func_80036E88(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    u8 dst = func_8003BE8C();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        ctx->unk8[dst] = func_80036C18(ent->data, field);
    }
    return 1;
}

s32 func_80036F20(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = func_8003BF48();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036B9C(ent->data, field, value);
    }
    return 1;
}

s32 func_80036FBC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = ctx->unk8[func_8003BE8C()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036B9C(ent->data, field, value);
    }
    return 1;
}

s32 func_80037048(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = func_8003BF48();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036CC4(ent->data, field, value);
    }
    return 1;
}

s32 func_800370E4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = ctx->unk8[func_8003BE8C()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036CC4(ent->data, field, value);
    }
    return 1;
}

s32 func_80037170(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 op = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = func_8003BF48();

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036D64(ent->data, field, op, value);
    }
    return 1;
}

s32 func_80037228(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 op = func_8003BE8C();
    u8 field = func_8003BE8C();
    s32 value = ctx->unk8[func_8003BE8C()];

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        func_80036D64(ent->data, field, op, value);
    }
    return 1;
}

s32 func_800372D0(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    u8 op = func_8003BE8C();
    s32 value = func_8003BF48();
    s32 var;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        var = func_80036C18(ent->data, field);
        switch (op) {
        case 2:
            if (var == value) {
                result = 1;
            }
            break;
        case 3:
            if (var != value) {
                result = 1;
            }
            break;
        case 4:
            if (var < value) {
                result = 1;
            }
            break;
        case 5:
            if (var <= value) {
                result = 1;
            }
            break;
        case 6:
            if (var > value) {
                result = 1;
            }
            break;
        case 7:
            if (var >= value) {
                result = 1;
            }
            break;
        }
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80037488(ScriptCtx* ctx) {
    s32 result = 0;
    Entity* ent = ctx->unk44;
    s32 which = func_8003BE8C();
    u8 field = func_8003BE8C();
    u8 mode = func_8003BE8C();
    s32 mask = func_8003BF48();
    s32 bits;

    ent = ScriptSelectEntity(ent, which);
    if (ent != NULL) {
        bits = func_80036C18(ent->data, field) & mask;
        switch (mode) {
        case 1:
            if (bits != 0) {
                result = 1;
            }
            break;
        case 0:
            if (bits == 0) {
                result = 1;
            }
            break;
        case 2:
            if (bits == mask) {
                result = 1;
            }
            break;
        case 3:
            if (bits != mask) {
                result = 1;
            }
            break;
        }
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80037630(ScriptCtx* ctx) {
    s32 result = 0;
    u8 index = func_8003BE8C();
    u8 mode = func_8003BE8C();
    s32 mask = func_8003BF48();
    s32 value = ctx->unk8[index];

    mask &= value;
    switch (mode) {
    case 1:
        if (mask != 0) {
            result = 1;
        }
        break;
    case 0:
        if (mask == 0) {
            result = 1;
        }
        break;
    case 2:
        if (mask == value) {
            result = 1;
        }
        break;
    case 3:
        if (mask != value) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80037784(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Particle* node;

    switch (func_8003BE8C()) {
    case 0:
        ent->unkC.half[1] = 5;
        if (ent->sprite != NULL) {
            ParticleFree(ent->sprite);
            ent->sprite = NULL;
        }
        break;
    case 1:
        if (ent->sprite != NULL) {
            ent->unkC.half[1] = 4;
        } else {
            node = ParticleCreate(0x80);
            if (node != NULL) {
                node->flags |= PARTICLE_NO_LIFE;
                ent->unkC.half[1] = 4;
                ent->sprite = node;
            }
        }
        break;
    }
    return 1;
}

s32 func_8003783C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Particle* node = ent->sprite;
    u8 mode = func_8003BE8C();
    s32 value = func_8003BF48();
    SpriteSheet* sheet;

    // The ROM tests the node twice: once as read before the stream bytes,
    // once re-read after them (the stores make CSE keep both).
    if (node != NULL && ent->sprite != NULL) {
        if (mode & 0x80) {
            value = ctx->unk8[value];
        }
        switch (mode & 0x7F) {
        case 0:
            ent->sprite->sprite->flags = value;
            break;
        case 1:
            ent->sprite->rotX = value;
            break;
        case 2:
            ent->sprite->rotY = value;
            break;
        case 3:
            ent->sprite->rotZ = value;
            break;
        case 4:
            ent->sprite->sprite->scale = value;
            break;
        case 5:
            ent->sprite->sprite->scaleY = value;
            break;
        case 6:
            ent->sprite->color.c.r = value;
            break;
        case 7:
            ent->sprite->color.c.g = value;
            break;
        case 8:
            ent->sprite->color.c.b = value;
            break;
        case 9:
            ent->sprite->sprite->frameStep = value;
            break;
        case 10:
            ent->sprite->x = value << 12;
            break;
        case 11:
            ent->sprite->y = value << 12;
            break;
        case 12:
            ent->sprite->z = value << 12;
            break;
        case 13:
            sheet = ent->sprite->sprite->sheet;
            if (sheet != NULL && value >= sheet->frameCount) {
                value = sheet->frameCount - 1;
            }
            ent->sprite->sprite->frame = value;
            ent->sprite->sprite->framePos = value << 8;
            break;
        }
    }
    return 1;
}

s32 func_80037A08(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    KxpsBox box;
    VECTOR offset;
    EntityData* data;

    SCRIPT_READ8(box.type);
    SCRIPT_READ8(box.unk1);
    offset.vx = func_8003BF24();
    offset.vy = func_8003BF24();
    offset.vz = func_8003BF24();
    box.halfZ = box.halfX = func_8003BF24();
    box.halfY = func_8003BF24();
    data = ent->data;
    if (data->flags.half[0] & ENTITY_NEW) {
        return 1;
    }
    box.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    box.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    box.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &box);
    return 1;
}

s32 func_80037BC4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 value = func_8003BE8C();
    EntityData* data = ent->data;

    EntityListUnlink(ent);
    //! @bug The byte operand is not checked against ENTITY_LIST_COUNT: from 15
    //! up the links land past g_EntityLists and g_EntityListTails, whose entry
    //! 15 is libcd's D_800812B4 (StSetRing), and no loop walks the entity.
    data->list = value;
    EntityListPrepend(ent);
    return 1;
}

s32 func_80037C24(ScriptCtx* ctx) {
    s32 mode = func_8003BE8C();
    s32 value = func_8003BF08();
    EntityData* data;

    if (mode & 0x80) {
        value = ctx->unk8[value];
    }
    data = ctx->unk44->data;
    switch (mode & 0x7F) {
    case 0:
        data->animTime = value << 8;
        break;
    case 1:
        data->animTime = 0x7FFFFF00;
        break;
    case 2:
        data->animTime += value << 8;
        break;
    }
    return 1;
}

s32 func_80037CD0(ScriptCtx* ctx) {
    u8 op = func_8003BE8C();
    u32 index = func_8003BEA8();
    s32 value = func_8003BF48();
    s32* var;

    if (op >= 3) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    var = &D_8007B350.words[index];
    switch (op) {
    case 0:
    case 3:
        ctx->unk8[value] = *var;
        break;
    case 1:
    case 4:
        *var = value;
        break;
    case 2:
    case 5:
        *var = ctx->unk8[value];
        break;
    }
    return 1;
}

s32 func_80037DD4(s32 a, u8 op, s32 b) {
    s32 result = 0;

    switch (op) {
    case 2:
        if (a == b) {
            result = 1;
        }
        break;
    case 3:
        if (a != b) {
            result = 1;
        }
        break;
    case 4:
        if (a < b) {
            result = 1;
        }
        break;
    case 5:
        if (a <= b) {
            result = 1;
        }
        break;
    case 6:
        if (a > b) {
            result = 1;
        }
        break;
    case 7:
        if (a >= b) {
            result = 1;
        }
        break;
    }
    return result;
}

s32 func_80037E70(ScriptCtx* ctx) {
    u8 indirect = func_8003BE8C();
    u32 index = func_8003BEA8();
    u8 op = func_8003BE8C();
    s32 value = func_8003BF48();

    if (indirect) {
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index < 0x15F) {
        if (!func_80037DD4(D_8007B350.words[index], op, value)) {
            func_8003BF84();
        }
    }
    return 1;
}

s32 func_80037F9C(ScriptCtx* ctx) {
    u32 index = func_8003BEA8();
    u8 mode = func_8003BE8C();
    s32 mask = func_8003BF48();
    s32 result;

    if (index & 0x8000) {
        index &= 0x7FFF;
        if (index > 0x10) {
            return 1;
        }
        index = ctx->unk8[index];
    }
    if (index >= 0x15F) {
        return 1;
    }
    index = D_8007B350.words[index];
    result = 0;
    index &= mask;
    switch (mode) {
    case 1:
        if (index != 0) {
            result = 1;
        }
        break;
    case 0:
        if (index == 0) {
            result = 1;
        }
        break;
    case 2:
        if (index == mask) {
            result = 1;
        }
        break;
    case 3:
        if (index != mask) {
            result = 1;
        }
        break;
    }
    if (!result) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80038138(ScriptCtx* ctx) {
    s32 i;
    s32 found = 0;
    EntityData* data = ctx->unk44->data;
    EntityPoint* spot = data->points;
    u8 mode = func_8003BE8C();
    u16 id = func_8003BEA8();

    for (i = 0; i < data->boxCounts[5]; i++, spot++) {
        if (spot->id == id) {
            found = 1;
            break;
        }
    }
    if (mode == 2 && found == 1) {
        found = 1;
    } else if (mode == 3 && found == 0) {
        found = 1;
    } else {
        found = 0;
    }
    if (!found) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80038254(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s8 node = func_8003BE8C();
    s32 which = func_8003BE8C();
    u8 mode = func_8003BE8C();
    EntityData* data = ent->data;
    Entity* target;
    Entity* child;
    MATRIX* mtx;
    VECTOR pos;
    VECTOR d;
    s32 i;
    s32 dist;
    s32 pitch;
    s32 yaw;
    s32 sc;
    s32 t;
    s32 back;
    s32 top;
    s32 dx;
    s32 psc;
    s32 ps;
    // One c for both pitch blocks: set twice, its extension is not a
    // birthing insn for sched1, which then computes c before s.
    s32 c;
    s32 qsc;
    s32 qs;
    s32 rsc;
    s32 rs;
    s32 rc;

    target = ScriptSelectEntity(ent, which);
    if (target != NULL) {
        if (node >= 0) {
            child = ent->parts;
            i = node;
            while (i--) {
                if (child == NULL) {
                    break;
                }
                child = child->next;
            }
            if (child == NULL) {
                g_ErrorCount++;
                return 1;
            }
            mtx = &child->matrix;
            data->lockedParts |= 1 << node;
            pos.vx = ent->matrix.t[0] + (mtx->t[0] << 12);
            pos.vy = ent->matrix.t[1] + (mtx->t[1] << 12);
            pos.vz = ent->matrix.t[2] + (mtx->t[2] << 12);
        } else {
            pos.vx = ent->matrix.t[0];
            pos.vy = ent->matrix.t[1];
            pos.vz = ent->matrix.t[2];
            mtx = &ent->matrix;
        }
        switch (mode) {
        case 0:
            d.vx = target->matrix.t[0] - pos.vx;
            d.vy = target->matrix.t[1] - pos.vy;
            d.vz = target->matrix.t[2] - pos.vz;
            dist = ApproxDist2d(d.vx, d.vz);
            pitch = Atan2(d.vy >> 12, dist >> 12);
            yaw = Atan2(d.vx >> 12, d.vz >> 12);
            if (node >= 0) {
                pitch -= data->props.rot[0].angle;
                back = yaw + 0x800;
                yaw = back - data->props.rot[1].angle;
                psc = D_8006FE08[pitch & 0xFFF];
                ps = psc >> 16;
                c = (s16)psc;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = ps;
                mtx->m[1][1] = c;
                mtx->m[2][2] = c;
                mtx->m[1][2] = -ps;
                if (yaw & 0xFFF) {
                    rsc = D_8006FE08[yaw & 0xFFF];
                    rs = rsc >> 16;
                    rc = (s16)rsc;
                    t = mtx->m[0][0];
                    mtx->m[0][0] = (t * rc + mtx->m[2][0] * rs) >> 12;
                    mtx->m[2][0] = (mtx->m[2][0] * rc - t * rs) >> 12;
                    t = mtx->m[0][1];
                    mtx->m[0][1] = (t * rc + mtx->m[2][1] * rs) >> 12;
                    mtx->m[2][1] = (mtx->m[2][1] * rc - t * rs) >> 12;
                    t = mtx->m[0][2];
                    mtx->m[0][2] = (t * rc + mtx->m[2][2] * rs) >> 12;
                    mtx->m[2][2] = (mtx->m[2][2] * rc - t * rs) >> 12;
                }
            } else {
                data->props.rot[1].target = yaw - 0x400;
                data->props.flags &= ~0x600;
                data->props.unk46 = 0;
                data->props.unkB0 = 0;
                data->props.rot[0].target = pitch;
                data->props.rot[0].flags &= ~1;
                data->props.rot[1].flags &= ~1;
            }
            break;
        case 1:
            d.vx = ApproxDist2d(
                target->matrix.t[0] - pos.vx, target->matrix.t[2] - pos.vz);
            dx = target->matrix.t[0] - pos.vx;
            sc = D_8006FE08[data->pathState.angle & 0xFFF];
            if ((dx >> 12) * -(sc >> 16) +
                    ((target->matrix.t[2] - pos.vz) >> 12) * -(s16)sc <
                0) {
                d.vx = -d.vx;
            }
            top = pos.vy + 0x380000;
            d.vy = target->matrix.t[1] - top;
            pitch = Atan2(d.vx >> 12, d.vy >> 12);
            if (node >= 0) {
                pitch -= data->props.rot[0].angle;
                qsc = D_8006FE08[pitch & 0xFFF];
                qs = qsc >> 16;
                c = (s16)qsc;
                mtx->m[0][0] = 0x1000;
                mtx->m[1][0] = 0;
                mtx->m[2][0] = 0;
                mtx->m[0][1] = 0;
                mtx->m[0][2] = 0;
                mtx->m[2][1] = qs;
                mtx->m[1][1] = c;
                mtx->m[1][2] = -qs;
                mtx->m[2][2] = c;
            } else {
                data->props.rot[0].target = 0xC00 - pitch;
                data->props.rot[0].flags &= ~1;
            }
            break;
        }
    }
    return 1;
}

s32 func_80038748(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] = ctx->unk8[src];
    return 1;
}

s32 func_80038790(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = func_8003BECC();
    return 1;
}

s32 func_800387EC(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] += ctx->unk8[src];
    return 1;
}

s32 func_8003883C(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] += func_8003BECC();
    return 1;
}

s32 func_800388A0(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] -= ctx->unk8[src];
    return 1;
}

s32 func_800388F0(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] -= func_8003BECC();
    return 1;
}

s32 func_80038954(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] &= ctx->unk8[src];
    return 1;
}

s32 func_800389A4(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] &= func_8003BECC();
    return 1;
}

s32 func_80038A08(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] |= ctx->unk8[src];
    return 1;
}

s32 func_80038A58(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] |= func_8003BECC();
    return 1;
}

s32 func_80038ABC(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] ^= ctx->unk8[src];
    return 1;
}

s32 func_80038B0C(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] ^= func_8003BECC();
    return 1;
}

s32 func_80038B70(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = -ctx->unk8[index];
    return 1;
}

s32 func_80038BA8(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = ~ctx->unk8[index];
    return 1;
}

s32 func_80038BE0(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] = RngBelow(ctx->unk8[src] + 1);
    return 1;
}

s32 func_80038C50(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = RngBelow(func_8003BF48() + 1);
    return 1;
}

s32 func_80038CD4(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] *= ctx->unk8[src];
    return 1;
}

s32 func_80038D2C(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] *= func_8003BECC();
    return 1;
}

s32 func_80038D94(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] /= ctx->unk8[src];
    return 1;
}

s32 func_80038E10(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] /= func_8003BF48();
    return 1;
}

s32 func_80038E9C(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] %= ctx->unk8[src];
    return 1;
}

s32 func_80038F18(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] %= func_8003BF48();
    return 1;
}

s32 func_80038FA4(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] <<= ctx->unk8[src];
    return 1;
}

s32 func_80038FF4(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] <<= func_8003BECC();
    return 1;
}

s32 func_80039038(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] >>= ctx->unk8[src];
    return 1;
}

s32 func_80039088(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] >>= func_8003BECC();
    return 1;
}

s32 func_800390CC(ScriptCtx* ctx) {
    u8 dst;
    u8 src;

    SCRIPT_READ8(dst);
    SCRIPT_READ8(src);
    ctx->unk8[dst] = D_8006FE08[ctx->unk8[src] & 0xFFF] >> 16;
    return 1;
}

s32 func_8003912C(ScriptCtx* ctx) {
    u8 dst;
    s32 a;
    s32 b;

    SCRIPT_READ8(dst);
    a = ctx->unk8[func_8003BE8C()];
    b = ctx->unk8[func_8003BE8C()];
    ctx->unk8[dst] = Atan2(a, b);
    return 1;
}

s32 func_800391B4(ScriptCtx* ctx) {
    u8 a;
    u8 op;
    u8 b;

    SCRIPT_READ8(a);
    SCRIPT_READ8(op);
    SCRIPT_READ8(b);
    if (func_80037DD4(ctx->unk8[a], op, ctx->unk8[b]) == 0) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80039284(ScriptCtx* ctx) {
    u8 a;
    u8 op;

    SCRIPT_READ8(a);
    SCRIPT_READ8(op);
    if (func_80037DD4(ctx->unk8[a], op, func_8003BF48()) == 0) {
        func_8003BF84();
    }
    return 1;
}

s32 func_80039364(ScriptCtx* ctx) {
    s32 src = func_8003BE8C();
    s32 dst = func_8003BE8C();

    ctx->unk8[dst] = ctx->unk4C[ctx->unk8[src]];
    return 1;
}

s32 func_800393B8(ScriptCtx* ctx) {
    u8 mode;
    u16 offset;
    EntityData* data;
    ScriptCtx* child;
    u8 result;

    SCRIPT_READ8(mode);
    offset = func_8003BEA8();
    data = ctx->unk44->data;
    result = 1;
    switch (mode) {
    case 0:
        child = func_8004AF38(data);
        if (child != NULL) {
            func_8004AEFC(ctx, child);
            child->pc = ctx->unk4C + offset;
        }
        break;
    case 1:
        g_ScriptPc = NULL;
        result = 0;
        break;
    }
    return result;
}

// Edits the object's own spawn point; mode 10 gives it one (func_8004C334)
// and fills it as mode 0 does.
s32 func_8003947C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 mode;
    u16 value;
    EntityData* data;
    D_8007768C_Node* node;

    SCRIPT_READ8(mode);
    value = func_8003BF24();
    data = ent->data;
    if (mode == 10) {
        if (data->unk3E0 != NULL) {
            return 1;
        }
        func_8004C334(ent);
        mode = 0;
    }
    node = data->unk3E0;
    if (node != NULL) {
        switch (mode) {
        case 0:
            node->unk12 = data->pathState.pathIndex;
            node->unk14 = data->pathState.point;
            node->unk16 = data->pathState.step;
            node->unk20 =
                (ent->matrix.t[0] - data->props.velocity[0].unk1C) >> 12;
            node->unk24 =
                (ent->matrix.t[1] - data->props.velocity[1].unk1C) >> 12;
            node->unk28 =
                (ent->matrix.t[2] - data->props.velocity[2].unk1C) >> 12;
            break;
        case 1:
            node->unkE = value;
            break;
        case 2:
            node->unkC = value;
            break;
        case 3:
            data->unk3E8 = value;
            node->unk18 = value;
            break;
        case 4:
            data->unk3EA = value;
            node->unk1A = value;
            break;
        case 5:
            data->unk3EC = value;
            node->unk1C = value;
            break;
        case 6:
            data->unk3EE = value;
            node->unk1E = value;
            break;
        case 7:
            node->unk2C = ctx->unk8[value];
            break;
        case 8:
            node->unk2E = ctx->unk8[value];
            break;
        case 9:
            node->unk10 |= 4;
            break;
        case 11:
            node->unk10 &= ~1;
            break;
        case 12:
            node->unk10 |= 1;
            break;
        case 13:
            node->unk10 |= 0x20;
            break;
        case 14:
            node->unk10 |= 0x40;
            break;
        }
    }
    return 1;
}

s32 func_8003966C(ScriptCtx* ctx) {
    u8 axis;
    s32 value;
    Entity* ent;
    EntityData* data;

    SCRIPT_READ8(axis);
    value = func_8003BECC() << 12;
    ent = ctx->unk44;
    data = ent->data;
    switch (axis) {
    case 1:
        ent->matrix.t[0] = value;
        data->pathState.x = value;
        break;
    case 2:
        ent->matrix.t[1] = value;
        data->pathState.y = value;
        break;
    case 4:
        ent->matrix.t[2] = value;
        data->pathState.z = value;
        break;
    }
    return 1;
}

s32 func_80039718(ScriptCtx* ctx) {
    u8 axis;
    s8 index;
    s32 value;
    Entity* ent;
    EntityData* data;

    SCRIPT_READ8(axis);
    index = func_8003BF08();
    value = ctx->unk8[index];
    ent = ctx->unk44;
    data = ent->data;
    switch (axis) {
    case 1:
        ent->matrix.t[0] = value;
        data->pathState.x = value;
        break;
    case 2:
        ent->matrix.t[1] = value;
        data->pathState.y = value;
        break;
    case 4:
        ent->matrix.t[2] = value;
        data->pathState.z = value;
        break;
    }
    return 1;
}

s32 func_800397B4(ScriptCtx* ctx) {
    u8 which;
    u8 axis;
    s32 value;
    EntityData* data;
    s16 scale;

    which = func_8003BE8C();
    SCRIPT_READ8(axis);
    data = ctx->unk44->data;
    scale = ctx->unk8[12];
    switch (axis) {
    case 0:
        value = D_8007C788[0].unk8;
        break;
    case 1:
        value = D_8007C788[0].unkA;
        break;
    case 2:
        value = D_8007C788[0].unkC;
        break;
    case 3:
        value = D_8007C788[0].unkE;
        break;
    default:
        g_ErrorCount++;
        return 1;
    }
    if (value > 0) {
        value = 0x80;
    }
    if (value < 0) {
        value = -0x80;
    }
    value = func_80024300(data->props.unk8 * scale, value, 15);
    switch (which) {
    case 1:
        data->props.velocity[0].targetSpeed = value;
        data->props.flags |= 0x08000000;
        break;
    case 2:
        data->props.velocity[1].targetSpeed = value;
        data->props.flags |= 0x10000000;
        break;
    case 4:
        data->props.velocity[2].targetSpeed = value;
        data->props.flags |= 0x20000000;
        break;
    }
    return 1;
}

s32 func_80039944(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data;
    Entity* child;
    s32 a;
    s32 b;
    s32 half;
    s32 nb;

    a = -func_8003BF24();
    b = func_8003BF24();
    data = ent->data;
    data->props.gravityScale = func_8003BF24();
    data->props.unk40 = func_80024300(data->props.scale, func_8003BEA8(), 8);
    data->props.unkB0 = data->props.unk46;
    half = a >> 1;
    nb = -b;
    for (child = ent->parts; child != NULL; child = child->next) {
        child->unk38.half[0] = 0x1000;
        child->unk38.half[1] = 0x1000;
        child->unk3C = 0x1000;
        child->unk3E = 0;
        child->unk40 = 0;
        child->unk42 = 0;
        child->unkC.half[0] |= PART_SCATTERED;
        child->unk44 = RngRange(nb, b) << 12;
        child->unk48 = RngRange(half, a) << 12;
        child->unk4C = RngRange(nb, b) << 12;
    }
    func_8004F5F4(0, 0x3FFF, 0x40, 1);
    return 1;
}

s32 func_80039AB4(ScriptCtx* ctx) {
    s32 value = func_8003BF24();
    u8 which;

    D_80077668 = value;
    SCRIPT_READ8(which);
    D_80077664 = ScriptSelectEntity(ctx->unk44, which);
    return 1;
}

Entity* func_80039B08(void) {
    Entity* ent;
    EntityData* data;

    D_800778A8 &= ~4;
    if (D_80077664 != NULL) {
        ent = D_80077664;
    } else if (g_RigHeldActor != NULL && (data = g_RigHeldActor->data,
                                          data->props.grabFlags & GRAB_SWING)) {
        D_800778A8 |= 4;
        ent = g_PlayerEntity;
    } else {
        ent = g_PlayerEntity;
    }
    return ent;
}

s32 func_80039B80(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data;
    s32 flags;
    s16 value;
    Entity* target;
    Entity* source;
    EntityData* other;

    flags = func_8003BE8C();
    value = func_8003BF24();
    target = ScriptSelectEntity(ent, flags & 0x7F);
    if (target == NULL) {
        return 1;
    }
    data = target->data;
    if (flags & 0x80) {
        EntityApplyDamage(data, -value);
        return 1;
    }
    source = ScriptSelectEntity(ent, value);
    if (source == NULL) {
        return 1;
    }
    other = source->data;
    EntityApplyDamage(data, -other->props.attack);
    return 1;
}

s32 func_80039C48(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    PathPlace(&data->pathState, g_CheckpointPath[0], g_CheckpointPoint[0],
              g_CheckpointStep[0]);
    CameraPathUpdate(data, &D_8007F6B0, 1);
    data->flags.half[0] = 0;
    func_8004B2FC();
    func_80055090();
    return 1;
}

s32 func_80039CB4(ScriptCtx* ctx) {
    func_80039CEC(func_8003BEA8());
    return 1;
}

void func_80039CEC(s32 count) {
    D_80077670 = 1;
    g_ScreenFeedbackBlend = 1;
    g_ScreenFeedbackColor[0] = 0x60;
    g_ScreenFeedbackColor[1] = 0x20;
    g_ScreenFeedbackColor[2] = 0x20;
    D_80077974 = count;
    D_800779E0 = 0;
    D_800779E8 = 0;
    g_ScreenFeedbackScale = 0xE6;
    g_ScreenFeedbackDx = 0;
    g_ScreenFeedbackDy = 0;
}

void func_80039D4C(void) {
    s32 phase1;
    s32 phase2;
    s32 sine;
    s32 value;
    s32 count;

    if (D_80077670 == 0) {
        return;
    }
    phase1 = D_800779E8;
    g_ScreenFeedbackDx = D_8006FE08[D_800779E0 & 0xFFF] >> 26;
    g_ScreenFeedbackDy = D_8006FE08[phase1 & 0xFFF] >> 26;
    g_ScreenFeedbackScale = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x100;
    g_ScreenFeedbackColor[1] = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x20;
    g_ScreenFeedbackColor[2] = (D_8006FE08[D_80077A34 & 0xFFF] >> 24) + 0x20;
    phase1 = (phase1 - 0x6C) & 0xFFF;
    phase2 = (phase1 + 0xA4) & 0xFFF;
    sine = D_8006FE08[phase2] >> 16;
    D_800779E0 = (D_800779E0 + 0x38) & 0xFFF;
    D_800779E8 = phase1;
    D_80077A34 = phase2;
    sine = ABS(sine);
    value = (sine >> 5) + 0x40;
    if (value > 0xFF) {
        value = 0xFF;
    }
    func_8001DA34(0, 3, value);
    func_8001DA70(0, 3, 0x50);
    if (--D_80077974 < 0) {
        count = 0;
        g_ScreenFeedbackColor[0] += D_80077974 * 8;
        g_ScreenFeedbackColor[1] += D_80077974 * 8;
        g_ScreenFeedbackColor[2] += D_80077974 * 8;
        if (g_ScreenFeedbackColor[0] < 0) {
            g_ScreenFeedbackColor[0] = 0;
            count = 1;
        }
        if (g_ScreenFeedbackColor[1] < 0) {
            g_ScreenFeedbackColor[1] = 0;
            count++;
        }
        if (g_ScreenFeedbackColor[2] < 0) {
            g_ScreenFeedbackColor[2] = 0;
            count++;
        }
        if (count == 3) {
            g_ScreenFeedbackBlend = -2;
            D_80077670 = 0;
        }
    }
}

s32 func_80039EEC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 off[3];
    s32 range[3];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 type;
    s32 i;
    Particle* node;

    off[0] = func_8003BF24() << 12;
    off[1] = func_8003BF24() << 12;
    off[2] = func_8003BF24() << 12;
    range[0] = func_8003BF24();
    range[1] = func_8003BF24();
    range[2] = func_8003BF24();
    // The seventh 16 bit operand is unused.
    g_ScriptPc += 2;
    count = func_8003BE8C();
    type = func_8003BE8C();
    pos[0] = ent->matrix.t[0] + off[0] + (RngBelow(range[0]) << 12);
    pos[1] = ent->matrix.t[1] + off[1] + (RngBelow(range[1]) << 12);
    pos[2] = ent->matrix.t[2] + off[2] + (RngBelow(range[2]) << 12);
    vel[0] = 0;
    vel[1] = 0;
    vel[2] = 0;
    for (i = 0; i < count; i++) {
        node = ParticleSpawn(type, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
        }
    }
    return 1;
}

s32 func_8003A0DC(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 length;
    s32 count;
    s32 type;
    s32 lo;
    s32 hi;
    s32 i;
    s32 angle0;
    s16 angle1;
    s32* sc;
    Particle* node;

    base[0] = (func_8003BF24() << 12) + ent->matrix.t[0];
    base[1] = (func_8003BF24() << 12) + ent->matrix.t[1];
    base[2] = (func_8003BF24() << 12) + ent->matrix.t[2];
    range[0] = func_8003BF24();
    range[1] = func_8003BF24();
    length = func_8003BF24();
    count = func_8003BE8C();
    type = func_8003BE8C();
    lo = func_8003BE8C() << 3;
    hi = func_8003BE8C() << 3;
    for (i = 0; i < count; i++) {
        angle0 = RngNext();
        angle1 = (angle0 >> 12) & 0xFFF;
        angle0 &= 0xFFF;
        pos[0] = 0;
        pos[2] = RngRange(range[0], range[1]);
        sc = &D_8006FE08[angle0];
        pos[1] = ((*sc >> 16) * pos[2]) >> 12;
        pos[2] = ((s16)*sc * pos[2]) >> 12;
        VectorRotateY(pos, angle1);
        if (length != 0) {
            vel[0] = 0;
            vel[2] = length;
            vel[1] = ((*sc >> 16) * vel[2]) >> 12;
            vel[2] = ((s16)*sc * vel[2]) >> 12;
            VectorRotateY(vel, angle1);
            vel[0] <<= 12;
            vel[1] <<= 12;
            vel[2] <<= 12;
        } else {
            vel[0] = 0;
            vel[1] = 0;
            vel[2] = 0;
        }
        pos[0] = base[0] + (pos[0] << 12);
        pos[1] = base[1] + (pos[1] << 12);
        pos[2] = base[2] + (pos[2] << 12);
        node = ParticleSpawn(type, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
            node->sprite->scale = RngRange(lo, hi);
        }
    }
    return 1;
}

s32 func_8003A3F8(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 base[3];
    s32 range[2];
    s32 pos[3];
    s32 vel[3];
    s32 count;
    s32 type;
    s32 i;
    Particle* node;

    base[0] = (func_8003BF24() << 12) + ent->matrix.t[0];
    base[1] = (func_8003BF24() << 12) + ent->matrix.t[1];
    base[2] = (func_8003BF24() << 12) + ent->matrix.t[2];
    range[0] = func_8003BF24();
    range[1] = func_8003BF24();
    // The sixth 16 bit operand is unused.
    g_ScriptPc += 2;
    count = func_8003BE8C();
    type = func_8003BE8C();
    for (i = 0; i < count; i++) {
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = RngRange(range[0], range[1]);
        VectorRotateX(pos, RngNext() & 0xFFF);
        VectorRotateY(pos, RngNext() & 0xFFF);
        vel[0] = 0;
        vel[1] = 0;
        vel[2] = 0;
        pos[0] += base[0];
        pos[1] += base[1];
        pos[2] += base[2];
        node = ParticleSpawn(type, pos, vel, 0x24);
        if (node != NULL) {
            node->color.c.life = 30;
            node->color.c.r = 0x80;
            node->color.c.g = 0x80;
            node->color.c.b = 0x80;
            node->color.c.step[0] = -8;
            node->color.c.step[1] = -8;
            node->color.c.step[2] = -8;
        }
    }
    return 1;
}

s32 func_8003A5F8(ScriptCtx* ctx) {
    g_ScriptPc++;
    return 1;
}

s32 func_8003A610(ScriptCtx* ctx) {
    u8 c;

    do {
        c = *g_ScriptPc;
        g_ScriptPc++;
    } while (c != 0);
    return 1;
}

s32 func_8003A638(ScriptCtx* ctx) {
    func_80052258(func_8003BF24());
    return 1;
}

s32 func_8003A670(ScriptCtx* ctx) {
    s32 op = func_8003BE8C();
    s32 index = op & 0xF;
    EntityData* data = ctx->unk44->data;

    if (op & 0x80) {
        if (data->unk3E0 != NULL) {
            data->unk3E0->unk4 = ctx->unk8[index];
        }
    } else if (data->unk3E0 != NULL) {
        ctx->unk8[index] = data->unk3E0->unk4;
    } else {
        ctx->unk8[index] = 0;
    }
    return 1;
}

s32 func_8003A6F0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    EntityData* data = ent->data;
    Entity* other = data->contact;
    EntityData* otherData;
    VECTOR v;
    s32 n;

    if (other == NULL) {
        return 1;
    }
    otherData = other->data;
    if (otherData->pathState.flags.half[0] & 0x200) {
        return 1;
    }
    if (ent != g_RigHeldActor) {
        return 1;
    }
    if (other == g_PlayerEntity) {
        return 1;
    }
    if (!(otherData->props.flags & 0x40000000) &&
        !(otherData->props.prevFlags & 0x40000000)) {
        if (!(otherData->props.flags & 0x1000)) {
            otherData->props.velocity[0].unk10 +=
                data->props.velocity[0].unk14 >> 1;
            otherData->props.velocity[1].unk10 +=
                data->props.velocity[1].unk14 >> 1;
            otherData->props.velocity[2].unk10 +=
                data->props.velocity[2].unk14 >> 1;
            otherData->props.velocity[0].unkC +=
                data->props.velocity[0].unk14 >> 2;
            otherData->props.velocity[1].unkC +=
                data->props.velocity[1].unk14 >> 2;
            otherData->props.velocity[2].unkC +=
                data->props.velocity[2].unk14 >> 2;
            otherData->props.flags &= ~0x1C0000;
            otherData->props.prevFlags &= ~0x1C0000;
        }
        v.vx = data->props.velocity[0].unk14;
        v.vy = data->props.velocity[1].unk14;
        v.vz = data->props.velocity[2].unk14;
        if (ApproxDist3d(&v) > 0x190000) {
            otherData->props.flags |= 0x10;
            if (EntityApplyDamage(otherData, -0x14D - data->props.unk3C) == 0) {
                for (n = otherData->unkC; n != 0; n--) {
                    ActorCreateAtParent(other, 0x25, 7);
                }
            }
        }
    }
    data->props.flags |= 0x40000000;
    otherData->props.flags |= 0x40000000;
    return 1;
}

s32 func_8003A8FC(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;

    if (data->unk3E0 != NULL && !(data->unk3E0->unk10 & 4)) {
        func_8003BF84();
    }
    return 1;
}

s32 func_8003A998(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 flags;
    s32 value;
    s32 dist;
    VECTOR d;

    flags = func_8003BE8C();
    value = 0;
    if (g_CameraShakeTimer == 1 ||
        ((flags & 0x80) && g_CameraShakeTimer == -1)) {
        d.vx = (ent->matrix.t[0] - g_ShakeSource[0]) >> 12;
        d.vy = (ent->matrix.t[1] - g_ShakeSource[1]) >> 12;
        d.vz = (ent->matrix.t[2] - g_ShakeSource[2]) >> 12;
        dist = ApproxDist3d(&d);
        if (dist < 10000) {
            value = 10000 - dist;
        }
    }
    ctx->unk8[flags & 0x7F] = value;
    return 1;
}

s32 func_8003AA80(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    Particle* node;

    if (ent->unkC.half[1] != 4) {
        return 1;
    }
    node = ent->sprite;
    if (node == NULL) {
        return 1;
    }
    node->sprite->flags |= SPRITE_SCREEN;
    return 1;
}

s32 func_8003AAD4(ScriptCtx* ctx) {
    s32 flags;
    Entity* ent;
    EntityData* data;
    s32 set;

    flags = func_8003BE8C();
    ent = ScriptSelectEntity(ctx->unk44, flags & 0x7F);
    if (ent != NULL) {
        data = ent->data;
        set = 0;
        if (data->props.flags & 4) {
            set = 1;
        }
        if (flags & 0x80) {
            set = !set;
        }
        if (set) {
            return 1;
        }
        func_8003BF84();
    }
    return 1;
}

s32 func_8003ABA8(ScriptCtx* ctx) {
    func_80055138();
    return 1;
}

s32 func_8003ABC8(ScriptCtx* ctx) {
    func_80053E6C(ctx->unk8[4], &ctx->unk8[4], &ctx->unk8[5]);
    return 1;
}

// Script opcode: stores a halfword (or the register it names, flag 0x40) into
// field `flags & 0x3F` of node `index` of the ATX2 list, of every node when
// `index` is negative; flag 0x80 picks the level's list over the object's.
s32 func_8003ABF4(ScriptCtx* ctx) {
    s32 flags;
    s32 index;
    s32 value;
    EntityData* data;
    s32 count;
    TexAnim* node;

    flags = func_8003BE8C();
    index = func_8003BF08();
    value = func_8003BF24();
    data = ctx->unk44->data;
    if (flags & 0x80) {
        count = g_LevelTexAnimCount;
        node = g_LevelTexAnims;
    } else {
        count = data->texAnimCount;
        node = data->texAnims;
    }
    if (index >= count) {
        return 1;
    }
    if (index >= 0) {
        while (index != 0) {
            node = node->next;
            index--;
        }
        count = index + 1;
    } else {
        index = 0;
    }
    if (flags & 0x40) {
        value = ctx->unk8[value];
    }
    for (; index < count; index++, node = node->next) {
        switch (flags & 0x3F) {
        case 0:
            node->frame = value;
            node->flags |= 1;
            break;
        case 1:
            node->frameStep = value;
            break;
        case 2:
            node->scrollX = value;
            node->flags |= 1;
            break;
        case 3:
            node->scrollY = value;
            node->flags |= 1;
            break;
        case 4:
            node->scrollStepX = value;
            break;
        case 5:
            node->scrollStepY = value;
            break;
        }
    }
    return 1;
}

s32 func_8003AD4C(ScriptCtx* ctx) {
    s32 which = func_8003BE8C();
    s32 index = func_8003BE8C();
    EntityData* data = ctx->unk44->data;
    EntityData* target = (which & 0x80) ? data->contact->data : data;
    CollisionBox* box = target->contactBox;
    s32 value;

    switch (which & 0x7F) {
    case 0:
        value = box->bounds.min[0];
        break;
    case 1:
        value = box->bounds.min[1];
        break;
    case 2:
        value = box->bounds.min[2];
        break;
    case 3:
        value = box->bounds.max[0];
        break;
    case 4:
        value = box->bounds.max[1];
        break;
    case 5:
        value = box->bounds.max[2];
        break;
    case 6:
        value = box->unk5;
        break;
    default:
        value = 0;
        break;
    }
    ctx->unk8[index] = value;
    return 1;
}

s32 func_8003AE34(ScriptCtx* ctx) {
    u8 which;
    s32 dst;
    Entity* ent;
    Entity* target;
    EntityData* data;
    EntityData* other;
    VECTOR d;

    ent = ctx->unk44;
    SCRIPT_READ8(which);
    data = ent->data;
    dst = func_8003BE8C();
    target = ScriptSelectEntity(ent, which);
    if (target == NULL) {
        g_ErrorCount++;
        return 1;
    }
    other = target->data;
    d.vx = (other->pathState.x - data->pathState.x) >> 12;
    d.vy = (other->pathState.y - data->pathState.y) >> 12;
    d.vz = (other->pathState.z - data->pathState.z) >> 12;
    ctx->unk8[dst] = ApproxDist3d(&d);
    return 1;
}

s32 func_8003AF18(ScriptCtx* ctx) {
    EntityData* data = ctx->unk44->data;
    s32 flags = data->props.unk11C;
    s16 result = 0;

    if (flags & 2) {
        if (data->props.unk128 == -1) {
            if (data->props.unk45 == -1) {
                result = (flags & 0x80) != 0;
            }
        } else if (data->props.unk45 == 1 && (flags & 0x40)) {
            result = 1;
        }
    }
    if (!result) {
        func_8003BF84();
    } else {
        data->props.unk11C |= 1;
    }
    return 1;
}

s32 func_8003B014(ScriptCtx* ctx) {
    s32 mode;
    s32 step;
    EntityData* data;
    EntityData* other;
    s32 angle;
    EntityTarget res;

    mode = func_8003BE8C();
    step = func_8003BE8C();
    step = ctx->unk8[step];
    data = ctx->unk44->data;
    if (data->pathState.paths == 0 || !(data->props.unk11C & 1)) {
        return 1;
    }
    other = data->props.unk120->data;
    if (mode == 1) {
        step = 10 - step;
    }
    if (step < 0) {
        data->pathState.y =
            other->pathState.y - (other->pathState.height << 12) +
            (data->pathState.height << 12);
    } else {
        data->pathState.y =
            other->pathState.y - (other->pathState.height << 12) +
            ((data->pathState.height * step / 10) << 12);
    }
    angle = PathStateMeasure(&data->pathState, &other->pathState, &res);
    if (res.side == -1) {
        angle = -angle;
    }
    if (data->props.unk128 == -1) {
        angle += (other->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            angle -= (data->props.width << 12) * (5 - step) / 5;
        }
    } else {
        angle -= (other->props.width + data->props.width) << 11;
        if (step >= 0 && step < 6) {
            angle += (data->props.width << 12) * (5 - step) / 5;
        }
    }
    PathMove(&data->pathState, angle, data->props.width);
    data->props.velocity[0].speed = other->props.velocity[0].speed;
    data->props.velocity[1].speed = other->props.velocity[1].speed;
    data->props.velocity[2].speed = other->props.velocity[2].speed;
    data->props.velocity[0].targetSpeed = other->props.velocity[0].targetSpeed;
    data->props.velocity[1].targetSpeed = other->props.velocity[1].targetSpeed;
    data->props.velocity[2].targetSpeed = other->props.velocity[2].targetSpeed;
    data->props.velocity[0].unkC = 0;
    data->props.velocity[1].unkC = 0;
    data->props.velocity[2].unkC = 0;
    data->props.unkAC = 0;
    return 1;
}

// Skips the instruction that follows.
s32 func_8003B268(ScriptCtx* ctx) {
    func_8003BF84();
    return 1;
}

s32 func_8003B2D0(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    Entity* child;
    EntityData* data;
    VECTOR v;

    count = (s8)*g_ScriptPc;
    g_ScriptPc++;
    x = func_8003BF08();
    y = func_8003BF08();
    z = func_8003BF08();
    i = count;
    ent = ScriptSelectEntity(ent, func_8003BF08());
    if (ent == NULL) {
        return 1;
    }
    child = ent->parts;
    data = ent->data;
    while (i-- != 0) {
        if (child->next == NULL) {
            break;
        }
        child = child->next;
    }
    gte_SetRotMatrix(&ent->matrix);
    gte_ldlvl(child->matrix.t);
    gte_rtir();
    gte_stlvnl(&v);
    if (x != -1) {
        ctx->unk8[x] = (v.vx << 12) + data->pathState.x;
    }
    if (y != -1) {
        ctx->unk8[y] = (v.vy << 12) + data->pathState.y;
    }
    if (z != -1) {
        ctx->unk8[z] = (v.vz << 12) + data->pathState.z;
    }
    return 1;
}

s32 func_8003B47C(ScriptCtx* ctx) {
    u8 index = *g_ScriptPc;

    g_ScriptPc++;
    ctx->unk8[index] = g_LogicFrameCount;
    return 1;
}

s32 func_8003B4B0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;
    D_8007768C_Node* node;
    s32 frame;
    s32 offset;

    ent = ctx->unk44;
    frame = func_8003BF08();
    offset = func_8003BF08();
    g_ScriptPc++;
    data = ent->data;
    node = data->unk3E0;
    if (node == NULL) {
        return 1;
    }
    data->pathState.path = data->pathState.paths + node->unk12;
    data->pathState.point = node->unk14;
    data->pathState.step = node->unk16;
    PathPointEval(&data->pathState);
    PathMove(&data->pathState, ctx->unk8[frame], 0);
    ent->matrix.t[1] = data->pathState.y =
        (node->unk24 << 12) + ctx->unk8[offset];
    return 1;
}

s32 func_8003B5A4(ScriptCtx* ctx) {
    s32 pos[3];
    EntityData* data;
    D_8007768C_Node* node;
    s32 dst;
    s32 value;

    data = ctx->unk44->data;
    dst = func_8003BE8C();
    value = 0;
    node = data->unk3E0;
    if (node != NULL) {
        pos[0] = node->unk20 << 12;
        pos[2] = node->unk28 << 12;
        value = PathSignedDistance(&data->pathState, pos);
    }
    ctx->unk8[dst] = value >> 12;
    return 1;
}

s32 func_8003B634(ScriptCtx* ctx) {
    D_8006F0B4_Save header;
    s32 mode;
    s32 index;
    s32 blocks;
    // One local for the card state and every counter: the ROM keeps them all
    // in $v1, and only their merged references outrank the file size.
    s32 i;

    mode = func_8003BE8C();
    index = func_8003BE8C();
    switch (mode) {
    case 0:
        if (D_80077674 == 3) {
            i = 3;
        } else {
            i = func_80055B98();
        }
        switch (i) {
        case 3:
            D_80077674 = func_800559A4(D_80077678, D_8007767C, &header, 8);
            if (D_80077674 == 0) {
                if (header.unk4 != 0) {
                    D_80077674 = 5;
                }
            } else if (D_80077674 == 1 || D_80077674 == 5) {
                i = func_8005663C(D_80077688, D_80080F40);
                blocks = 0;
                for (i--; i >= 0; i--) {
                    blocks += (D_80080F40[i].size + 0x1FFF) / 0x2000;
                }
                if (blocks >= 15) {
                    D_80077674 = 8;
                } else {
                    D_80077674 = 9;
                }
            }
            break;
        case 2:
            D_80077674 = i;
            func_80055B6C(D_8007767C);
            break;
        case 7:
            break;
        default:
            func_80055B6C(D_8007767C);
            break;
        }
        ctx->unk8[index] = D_80077674;
        break;
    case 1:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_800559A4(D_80077678, D_8007767C, &D_8006F0B4, 0x40);
        if (D_80077674 == 0) {
            if (D_8006F0B4.unk4 != 0) {
                D_80077674 = 5;
            } else {
                for (i = 0; i < 12; i++) {
                    D_8007B350.words[i] = D_8006F0B4.unkC[i];
                }
            }
        }
        ctx->unk8[index] = D_80077674;
        break;
    case 2:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_800559A4(D_80077678, D_8007767C, &header, 8);
        if (D_80077674 == 5) {
            D_80077674 = func_80055694(D_80077678, D_8007767C, 0x40);
        } else if (header.unk8 > D_8006F0B4.unk8) {
            D_8006F0B4.unk8 = header.unk8;
        }
        if (D_80077674 != 0) {
            ctx->unk8[index] = D_80077674;
            return 1;
        }
        for (i = 0; i < 12; i++) {
            D_8006F0B4.unkC[i] = D_8007B350.words[i];
        }
        ctx->unk8[index] = D_80077674 =
            func_80055724(D_80077678, D_8007767C, &D_8006F0B4, 0x40);
        break;
    case 3:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_80055580(D_80077688);
        ctx->unk8[index] = D_80077674 = func_800566BC(D_8007767C);
    case 4:
        D_80077674 = 3;
        break;
    }
    return 1;
}

s32 func_8003B9B4(ScriptCtx* ctx) {
    EntityData* target = ctx->unk44->data;
    u8 value = *g_ScriptPc;

    g_ScriptPc++;
    if (target->pathState.surface == value) {
        target->pathState.surface = 0;
    }
    return 1;
}

s32 func_8003B9E8(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    D_8007B350.vars.musicVolume = ctx->unk8[index];
    CdMusicApplyVolume();
    return 1;
}

void func_8003BA2C(Entity* ent) {
    if (D_8007B350.vars.unkC8 & 0x400) {
        func_80052ED4(D_800777A8, 4, NULL, &D_8007C218, 0);
    } else {
        func_80052ED4(D_800777A8, 0, NULL, &D_8007C218, 0);
    }
}

s32 func_8003BA74(ScriptCtx* ctx) {
    EntityData* data;
    s32 mode;
    u8 index;
    s32 value;
    s32 volume;

    mode = *g_ScriptPc;
    g_ScriptPc += 2;
    SCRIPT_READ8(index);
    data = ctx->unk44->data;
    value = ctx->unk8[index];
    volume = data->props.hitPoints;
    switch (mode) {
    case 0:
        D_800777A8 = value;
        D_800777D4 = ctx->unk54->hitPoints;
        func_800539C0(&D_8007C218, 0);
        break;
    case 1:
        data->unk400 = func_8003BA2C;
        func_800539C0(&D_8007C218, (volume * 999) / D_800777D4);
        if (D_8007B350.vars.unkC8 & 0x400) {
            func_80052ED4(D_800777A8, 4, NULL, &D_8007C218, 0);
        } else {
            func_80052ED4(D_800777A8, 0, NULL, &D_8007C218, 0);
        }
        break;
    }
    return 1;
}

s32 func_8003BBA0(ScriptCtx* ctx) {
    KxpsBox arg;
    VECTOR offset;
    Entity* ent;
    EntityData* data;
    u8 index1;
    u8 index2;
    s32 width;
    s32 height;

    ent = ctx->unk44;
    arg.type = func_8003BE8C();
    arg.unk1 = func_8003BE8C();
    g_ScriptPc++;
    SCRIPT_READ8(index1);
    SCRIPT_READ8(index2);
    width = ctx->unk8[index1];
    height = ctx->unk8[index2];
    data = ent->data;
    if (data->flags.half[0] & ENTITY_NEW) {
        return 1;
    }
    offset.vx = 0;
    offset.vy = -height;
    offset.vz = 0;
    arg.halfX = width;
    arg.halfZ = width;
    arg.halfY = height;
    arg.centerX.half =
        (ent->matrix.m[0][0] * offset.vx + ent->matrix.m[0][1] * offset.vy +
         ent->matrix.m[0][2] * offset.vz) >>
        12;
    arg.centerY.half =
        (ent->matrix.m[1][0] * offset.vx + ent->matrix.m[1][1] * offset.vy +
         ent->matrix.m[1][2] * offset.vz) >>
        12;
    arg.centerZ.half =
        (ent->matrix.m[2][0] * offset.vx + ent->matrix.m[2][1] * offset.vy +
         ent->matrix.m[2][2] * offset.vz) >>
        12;
    CollisionBoxAdd(ent->data, ent->matrix.t, &arg);
    return 1;
}

s32 func_8003BCAC(ScriptCtx* ctx) {
    s32 index;
    s32 mode;
    s32 value1;
    s32 value2;

    index = func_8003BE8C();
    mode = func_8003BE8C();
    value1 = func_8003BE8C();
    value2 = func_8003BE8C();
    if (index & 0x80) {
        value1 = ctx->unk8[value1];
        value2 = ctx->unk8[value2];
    }
    if (mode != 0) {
        func_8001DA70(index & 0x7F, value1, value2);
    } else {
        func_8001DA34(index & 0x7F, value1, value2);
    }
    return 1;
}

s32 func_8003BD5C(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    ctx->unk8[index] = TextCharFrame(ctx->unk8[index]);
    return 1;
}

// Runs the script of `ctx` until a handler returns 0, unless it still has
// frames to wait.
void ScriptThreadRun(ScriptCtx* ctx) {
    if (ctx->unk58 > 0 && --ctx->unk58 > 0) {
        return;
    }
    g_ScriptPc = ctx->pc;
    if (g_ScriptPc == NULL) {
        return;
    }
    do {
        if (*g_ScriptPc >= 0xBC) {
            ctx->pc = NULL;
            g_ErrorCount++;
            return;
        }
    } while (D_8006E8C8[*g_ScriptPc++].handler(ctx) && g_ScriptPc != NULL);
    ctx->pc = g_ScriptPc;
}
