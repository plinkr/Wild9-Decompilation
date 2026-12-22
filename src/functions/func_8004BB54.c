// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "gte.h"
#include "path.h"
#include "heap.h"
#include "actor.h"
#include "entity_event.h"

// MAC3 to a word, without the move to $t4.
#define func_8004BB54_stlvnl2(r0)                                              \
    __asm__ volatile("swc2 $27,0(%0)" : : "r"(r0) : "memory")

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

void func_8004BB54(D_8007768C_List* arg0) {
    VECTOR hi;
    MATRIX m;
    func_8004BB54_Screen scr;
    SVECTOR sv;
    VECTOR lo;
    D_8007768C_List* list;
    D_8007768C_Node* node;
    D_8007768C_Node** link;
    Entity* spawn;
    EntityData* obj;
    void* camera;
    s32 width;
    s32 height;
    s32 sx;
    s32 sy;
    s32 z;

    list = arg0;
    if (list != NULL) {
        camera = NULL;
        spawn = D_8007B350.vars.unk108;
        if (spawn != NULL) {
            camera = spawn->data;
        }
        m = *g_CameraMatrix;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        width = D_80081258.unk0;
        height = D_80081258.unk2;
        gte_SetRotMatrix(&m);
        link = &list->unk10;
        for (node = list->unk10; node != NULL; node = node->next) {
            if (node->unk10 & 0x10) {
                goto keep;
            }
            spawn = node->unk8;
            obj = NULL;
            if (spawn != NULL) {
                obj = spawn->data;
            }
            if (obj != NULL && (obj->flags.half[0] & ENTITY_REMOVE)) {
                EntityFireEvent(obj, ENTITY_EVENT_REMOVE);
                ActorUnlinkAndFree(spawn);
                node->unk8 = NULL;
                if (obj->flags.half[0] & 2) {
                    if ((node->unk10 & 8) && !(node[1].unk10 & 8)) {
                        list->unk0--;
                        HeapFree(node);
                        continue;
                    }
                    node->unk10 |= 0x10;
                }
            keep:
                *link = node;
                link = &node->next;
                continue;
            }
            *link = node;
            link = &node->next;
            if ((node->unk10 & 0x40) ||
                (camera != NULL &&
                 (func_8004BA0C(camera, node, NULL) < 2000 ||
                  (obj != NULL && func_8004BA0C(camera, NULL, obj) < 2000)))) {
                goto activate;
            }
            func_8004BB54_PROJECT(node->unk20, node->unk24, node->unk28);
            sx = scr.x + node->unk18;
            sy = scr.y - node->unk1A;
            z = scr.z + 0x1000;
            if ((u32)sx < (u32)(width + node->unk18 * 2) &&
                (u32)sy < (u32)(height + (node->unk1C - node->unk1A)) &&
                (u32)z < (u32)(node->unk1E + 0x1000)) {
            activate:
                if (node->unk8 == NULL) {
                    spawn = ActorCreate(node->unkC, node->unkE);
                    if (spawn != NULL) {
                        node->unk8 = spawn;
                        obj = spawn->data;
                        obj->spawnPoint = node;
                        obj->flags.half[0] |= 0x80;
                        obj->unk3E8 = node->unk18;
                        obj->unk3EA = node->unk1A;
                        obj->unk3EC = node->unk1C;
                        obj->unk3EE = node->unk1E;
                        if ((node->unk10 & 1) && node->unk12 >= 0) {
                            obj->props.flags |= 0x80;
                            PathPlace(&obj->pathState, node->unk12, node->unk14,
                                      node->unk16);
                            spawn->matrix.t[0] = obj->pathState.x;
                            spawn->matrix.t[2] = obj->pathState.z;
                        } else {
                            obj->props.flags &= ~0x80;
                            obj->pathState.x = spawn->matrix.t[0] =
                                node->unk20 << 12;
                            obj->pathState.z = spawn->matrix.t[2] =
                                node->unk28 << 12;
                        }
                        obj->pathState.y = spawn->matrix.t[1] =
                            node->unk24 << 12;
                        obj->props.rot[0].target = obj->props.rot[0].angle =
                            node->unk2C;
                        obj->props.rot[1].target = obj->props.rot[1].angle =
                            node->unk2E;
                    }
                }
            } else if (obj != NULL) {
                if (!(obj->flags.half[0] & 0x140) &&
                    (D_8007B350.vars.unk2FC == 0 ||
                     !(obj->flags.half[0] & 0x400)) &&
                    !(obj->props.flags & 0x01000000)) {
                    func_8004BB54_PROJECT(
                        spawn->matrix.t[0] >> 12, spawn->matrix.t[1] >> 12,
                        spawn->matrix.t[2] >> 12);
                    sx = scr.x + obj->unk3E8;
                    sy = scr.y - obj->unk3EA;
                    z = scr.z - 0x40;
                    if ((u32)sx >= (u32)(width + obj->unk3E8 * 2) ||
                        (u32)sy >=
                            (u32)(height + (obj->unk3EC - obj->unk3EA)) ||
                        (u32)z >= (u32)obj->unk3EE) {
                        obj->flags.half[0] |= ENTITY_REMOVE;
                    }
                }
            }
        }
        *link = NULL;
    }
}
