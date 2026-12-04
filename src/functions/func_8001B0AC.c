// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "gte.h"

// Type 3 entities without flag 2 have a mesh as data. The u8 return's
// truncation keeps the drawing loop long enough that the mask stays in it.
static inline u8 drawsMesh(Entity* ent) {
    return ent->unkC.half[1] == 3 && !(ent->unkC.half[0] & 2);
}

// Draws the meshes of an entity list, each with `view` times the entity's
// matrix, into a primitive buffer sized for all of them.
void func_8001B0AC(Entity* list, MATRIX* view) {
    MATRIX m;
    Entity* ent;
    D_80077968_Node* mesh;
    s32 size;
    void* buf;
    void* prim;

    size = 0;
    for (ent = list; ent != NULL; ent = ent->next) {
        if (drawsMesh(ent)) {
            mesh = ent->data;
            if (mesh != NULL) {
                size += mesh->unkA;
            }
        }
    }
    size *= 0x34;
    buf = func_8001E920(size);
    if (buf != NULL) {
        prim = (u8*)buf + size;
        ent = list;
        while (ent != NULL) {
            if (!drawsMesh(ent)) {
                ent = ent->next;
                continue;
            }
            mesh = ent->data;
            if (mesh == NULL) {
                ent = ent->next;
                continue;
            }
            func_8001AE48(view, &ent->unk18, &m);
            gte_SetRotMatrix(&m);
            gte_SetTransMatrix(&m);
            prim = func_8001AB20(prim, mesh, mesh->mrg);
            ent = ent->next;
        }
        if (prim == (u8*)buf + size) {
            func_8001EA44(buf);
        } else {
            prim = func_8001E628(buf, prim);
            func_8001EBF8(prim);
        }
    }
}
