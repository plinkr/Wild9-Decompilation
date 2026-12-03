// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Calls func_80029BC0 for every pair of objects of lists `list` and
// `otherList` that both have flag 0x40 set and whose unk190.unk3E mask lets
// the other list through. With `arg2` 1, the pair D_80077938/D_80077864 is
// skipped.
void func_80029A24(s32 arg0, s32 list, s32 arg2, s32 otherList) {
    Entity* ent;
    Entity* other;

    for (ent = D_80081218[list]; ent != NULL; ent = ent->next) {
        EntityData* data = ent->data;

        if (!(data->unk190.unk0 & 0x40) || (data->unk4.half[0] & 0x200) ||
            ((data->unk190.unk3E >> otherList) & 1)) {
            continue;
        }
        for (other = D_80081218[otherList]; other != NULL;
             other = other->next) {
            EntityData* otherData;

            if (ent == other) {
                continue;
            }
            if (ent == D_80077938 && other == D_80077864 && arg2 == 1) {
                continue;
            }
            otherData = other->data;
            // The ROM tests flag 0x200 of `data` again, not of `otherData`.
            if (!(otherData->unk190.unk0 & 0x40) ||
                (data->unk4.half[0] & 0x200) ||
                ((otherData->unk190.unk3E >> list) & 1)) {
                continue;
            }
            func_80029BC0(arg0, ent, arg2, other);
        }
    }
}
