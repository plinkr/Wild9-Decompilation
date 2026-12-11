// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "rng.h"

// Picks one of the objects of list `list` (all 15 lists when -1) matching
// `type` and `subtype` (unless negative) at random (RngRange).
Entity* func_8002A854(s32 list, s32 type, s32 subtype) {
    Entity* other;
    EntityData* data;
    s32 count;
    s32 total;
    s32 i;
    s32 end;

    if (list == -1) {
        i = 0;
        end = 15;
    } else {
        i = list;
        end = list + 1;
    }
    count = 0;
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            data = other->data;
            if (type >= 0 && data->unkA != type) {
                continue;
            }
            if (subtype >= 0 && subtype != data->unk9) {
                continue;
            }
            count++;
        }
    }
    if (count == 0) {
        return NULL;
    }
    if (list == -1) {
        i = 0;
        end = 15;
    } else {
        i = list;
        end = list + 1;
    }
    // count is reused for the pick; with a new local CSE drops this copy.
    total = count;
    count = RngRange(0, total);
    if (count == total) {
        count--;
    }
    for (; i < end; i++) {
        for (other = g_EntityLists[i]; other != NULL; other = other->next) {
            data = other->data;
            if (type >= 0 && data->unkA != type) {
                continue;
            }
            if (subtype >= 0 && subtype != data->unk9) {
                continue;
            }
            if (count-- == 0) {
                return other;
            }
        }
    }
    return NULL;
}
