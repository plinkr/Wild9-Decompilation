// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Nearest object to `ent` by list and class: a negative `list` or `classId`
// means that argument is not used.
Entity* func_8002A13C(Entity* ent, s32 list, s32 classId, s32 variant) {
    Entity* found;

    if (list < 0) {
        found = func_8002A18C(ent, classId, variant);
    } else if (classId >= 0) {
        found = func_8002A5A4(ent, list, classId, variant);
    } else {
        found = func_8002A2F4(ent, list);
    }
    return found;
}
