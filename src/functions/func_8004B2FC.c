// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "heap.h"
#include "actor.h"

void func_8004B2FC(void) {
    D_8007768C_Node* saved = D_80077690;
    D_8007768C_Node** link = &D_8007768C->unk10;
    D_8007768C_Node* node;
    Entity* ent;
    Entity* next;
    EntityData* data;
    s32 i;

    for (node = D_8007768C->unk10; node != NULL; node = node->next) {
        if (node->unk8 != NULL && node->unkC != 2) {
            ActorUnlinkAndFree(node->unk8);
            node->unk8 = NULL;
        }
        if (node->unk10 & 8) {
            if (node[1].unk10 & 8) {
                func_8004B260(node, node + 1);
            } else {
                *link = node->next;
                HeapFree(node);
                D_8007768C->unk0--;
                continue;
            }
        } else {
            if (!(node->unk10 & 0x20)) {
                func_8004B260(node, saved);
            }
            saved++;
        }
        *link = node;
        link = &node->next;
    }
    for (i = 0; i < ENTITY_LIST_COUNT; i++) {
        for (ent = g_EntityLists[i]; ent != NULL; ent = next) {
            data = ent->data;
            next = ent->next;
            // Separate tests: GCC folds `!= 2 && != 1` into one range check.
            if (data->classId == ACTOR_CLASS_WEX) {
                continue;
            }
            if (data->classId == 1) {
                continue;
            }
            if (data->classId != 0xB6 || data->variant == 0) {
                ActorUnlinkAndFree(ent);
            }
        }
    }
}
