// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8003C13C(Entity* ent) {
    Entity* child;

    for (child = ent->parts; child != NULL; child = child->next) {
        child->unkC.half[0] &= ~0x1002;
    }
}
