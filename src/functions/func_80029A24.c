// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "world.h"

// Calls func_80029BC0 for every pair of objects of lists `list` and
// `otherList` that both have flag 0x40 set and whose props.unk3E mask lets
// the other list through. With `arg2` 1, the pair g_PlayerEntity/D_80077864 is
// skipped.
void func_80029A24(s32 arg0, s32 list, s32 arg2, s32 otherList) {
    Entity* ent;
    Entity* other;

    for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if (!(data->props.flags & 0x40) || (data->unk4.half[0] & 0x200) ||
            ((data->props.unk3E >> otherList) & 1)) {
            continue;
        }
        for (other = g_EntityLists[otherList]; other != NULL;
             other = other->next) {
            EntityData* otherData;

            if (ent == other) {
                continue;
            }
            if (ent == g_PlayerEntity && other == D_80077864 && arg2 == 1) {
                continue;
            }
            otherData = other->data;
            // The ROM tests flag 0x200 of `data` again, not of `otherData`.
            if (!(otherData->props.flags & 0x40) ||
                (data->unk4.half[0] & 0x200) ||
                ((otherData->props.unk3E >> list) & 1)) {
                continue;
            }
            func_80029BC0(arg0, ent, arg2, other);
        }
    }
}
