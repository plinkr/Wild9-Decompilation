// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

// MAC3 to a word, without the move to $t4.
#define func_8004BB54_stlvnl2(r0)                                              \
    __asm__ volatile("swc2 $27,0(%0)" : : "r"(r0) : "memory")

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} func_8004BB54_Matrix;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} func_8004BB54_Vector;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} func_8004BB54_SVector;

// Projection result: depth (MAC3) and screen position (SXY2). One struct, as
// the ROM keeps both in a single 8 byte stack slot.
typedef struct {
    s32 z;
    s16 x;
    s16 y;
} func_8004BB54_Screen;

typedef struct func_8004BB54_Node {
    struct func_8004BB54_Node* next; /* 0x00 */
    u8 pad4[4];
    void* spawn; /* 0x08 */
    u16 unkC;    /* 0x0C */
    u16 unkE;    /* 0x0E */
    u16 flags;   /* 0x10 */
    s16 unk12;   /* 0x12 */
    s16 unk14;   /* 0x14 */
    s16 unk16;   /* 0x16 */
    s16 unk18;   /* 0x18 */
    s16 unk1A;   /* 0x1A */
    s16 unk1C;   /* 0x1C */
    s16 unk1E;   /* 0x1E */
    s32 x;       /* 0x20 */
    s32 y;       /* 0x24 */
    s32 z;       /* 0x28 */
    u16 unk2C;   /* 0x2C */
    u16 unk2E;   /* 0x2E */
    u8 pad30[0x10];
    u16 unk40; /* 0x40 */
} func_8004BB54_Node;

typedef struct {
    s32 count; /* 0x00 */
    u8 pad4[0xC];
    func_8004BB54_Node* first; /* 0x10 */
} func_8004BB54_List;

typedef struct {
    u8 pad0[0x10];
    void* data; /* 0x10 */
    u8 pad14[0x18];
    s32 x; /* 0x2C */
    s32 y; /* 0x30 */
    s32 z; /* 0x34 */
} func_8004BB54_Spawn;

typedef struct {
    u8 pad0[4];
    u16 flags; /* 0x004 */
    u8 pad6[0x18A];
    s32 unk190; /* 0x190 */
    u8 pad194[0xBC];
    u16 unk250; /* 0x250 */
    u16 unk252; /* 0x252 */
    u8 pad254[0xA];
    u16 unk25E; /* 0x25E */
    u16 unk260; /* 0x260 */
    u8 pad262[0x6A];
    u8 unk2CC[0x20]; /* 0x2CC */
    s32 unk2EC;      /* 0x2EC */
    s32 unk2F0;      /* 0x2F0 */
    s32 unk2F4;      /* 0x2F4 */
    u8 pad2F8[0xE8];
    func_8004BB54_Node* node; /* 0x3E0 */
    u8 pad3E4[4];
    s16 unk3E8; /* 0x3E8 */
    s16 unk3EA; /* 0x3EA */
    s16 unk3EC; /* 0x3EC */
    s16 unk3EE; /* 0x3EE */
} func_8004BB54_Obj;

// Projects a world position split in 15 bit halves to screen space.
#define func_8004BB54_PROJECT(px, py, pz)                                      \
    {                                                                          \
        hi.vx = (px) >> 15;                                                    \
        hi.vy = (py) >> 15;                                                    \
        hi.vz = (pz) >> 15;                                                    \
        gte_ldlvl(&hi);                                                        \
        gte_rtir_sf0();                                                        \
        lo.vx = (px) & 0x7FFF;                                                 \
        lo.vy = (py) & 0x7FFF;                                                 \
        lo.vz = (pz) & 0x7FFF;                                                 \
        gte_stlvnl(&hi);                                                       \
        gte_ldlvl(&lo);                                                        \
        gte_rtir();                                                            \
        hi.vx <<= 3;                                                           \
        hi.vy <<= 3;                                                           \
        hi.vz <<= 3;                                                           \
        gte_stlvnl(&lo);                                                       \
        hi.vx += lo.vx;                                                        \
        hi.vy += lo.vy;                                                        \
        hi.vz += lo.vz;                                                        \
        hi.vx += m.t[0];                                                       \
        hi.vy += m.t[1];                                                       \
        hi.vz += m.t[2];                                                       \
        gte_SetTransVector(&hi);                                               \
        gte_ldv0(&sv);                                                         \
        gte_rtps();                                                            \
        gte_stsxy(&scr.x);                                                     \
        func_8004BB54_stlvnl2(&scr.z);                                         \
    }

void func_8004BB54(void* arg0) {
    func_8004BB54_Vector hi;
    func_8004BB54_Matrix m;
    func_8004BB54_Screen scr;
    func_8004BB54_SVector sv;
    func_8004BB54_Vector lo;
    func_8004BB54_List* list;
    func_8004BB54_Node* node;
    func_8004BB54_Node** link;
    func_8004BB54_Spawn* spawn;
    func_8004BB54_Obj* obj;
    void* camera;
    s32 width;
    s32 height;
    s32 sx;
    s32 sy;
    s32 z;

    list = arg0;
    if (list != NULL) {
        camera = NULL;
        // !FAKE: D_8007B458 and D_8007B64C as arrays read at [0] keep the
        // lui in $v0 (and in a branch delay slot) like the ROM.
        spawn = D_8007B458[0];
        if (spawn != NULL) {
            camera = spawn->data;
        }
        m = *(func_8004BB54_Matrix*)D_80077BA4;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        width = D_80081258[0];
        height = D_80081258[1];
        gte_SetRotMatrix(&m);
        link = &list->first;
        for (node = list->first; node != NULL; node = node->next) {
            if (node->flags & 0x10) {
                goto keep;
            }
            spawn = node->spawn;
            obj = NULL;
            if (spawn != NULL) {
                obj = spawn->data;
            }
            if (obj != NULL && (obj->flags & 0x10)) {
                func_80029EF4(obj, 8);
                func_80029030(spawn);
                node->spawn = NULL;
                if (obj->flags & 2) {
                    if ((node->flags & 8) && !(node->unk40 & 8)) {
                        list->count--;
                        func_8001EA44(node);
                        continue;
                    }
                    node->flags |= 0x10;
                }
            keep:
                *link = node;
                link = &node->next;
                continue;
            }
            *link = node;
            link = &node->next;
            if ((node->flags & 0x40) ||
                (camera != NULL &&
                 (func_8004BA0C(camera, node, NULL) < 2000 ||
                  (obj != NULL && func_8004BA0C(camera, NULL, obj) < 2000)))) {
                goto activate;
            }
            func_8004BB54_PROJECT(node->x, node->y, node->z);
            sx = scr.x + node->unk18;
            sy = scr.y - node->unk1A;
            z = scr.z + 0x1000;
            if ((u32)sx < (u32)(width + node->unk18 * 2) &&
                (u32)sy < (u32)(height + (node->unk1C - node->unk1A)) &&
                (u32)z < (u32)(node->unk1E + 0x1000)) {
            activate:
                if (node->spawn == NULL) {
                    spawn = func_80028B98(node->unkC, node->unkE);
                    if (spawn != NULL) {
                        node->spawn = spawn;
                        obj = spawn->data;
                        obj->node = node;
                        obj->flags |= 0x80;
                        obj->unk3E8 = node->unk18;
                        obj->unk3EA = node->unk1A;
                        obj->unk3EC = node->unk1C;
                        obj->unk3EE = node->unk1E;
                        if ((node->flags & 1) && node->unk12 >= 0) {
                            obj->unk190 |= 0x80;
                            func_800188E8(obj->unk2CC, node->unk12, node->unk14,
                                          node->unk16);
                            spawn->x = obj->unk2EC;
                            spawn->z = obj->unk2F4;
                        } else {
                            obj->unk190 &= ~0x80;
                            obj->unk2EC = spawn->x = node->x << 12;
                            obj->unk2F4 = spawn->z = node->z << 12;
                        }
                        obj->unk2F0 = spawn->y = node->y << 12;
                        obj->unk252 = obj->unk250 = node->unk2C;
                        obj->unk260 = obj->unk25E = node->unk2E;
                    }
                }
            } else if (obj != NULL) {
                if (!(obj->flags & 0x140) &&
                    (D_8007B64C[0] == 0 || !(obj->flags & 0x400)) &&
                    !(obj->unk190 & 0x01000000)) {
                    func_8004BB54_PROJECT(
                        spawn->x >> 12, spawn->y >> 12, spawn->z >> 12);
                    sx = scr.x + obj->unk3E8;
                    sy = scr.y - obj->unk3EA;
                    z = scr.z - 0x40;
                    if ((u32)sx >= (u32)(width + obj->unk3E8 * 2) ||
                        (u32)sy >=
                            (u32)(height + (obj->unk3EC - obj->unk3EA)) ||
                        (u32)z >= (u32)obj->unk3EE) {
                        obj->flags |= 0x10;
                    }
                }
            }
        }
        *link = NULL;
    }
}
