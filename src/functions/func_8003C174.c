// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8003C174(Entity* ent, s32 clearIndex, s32 setIndex) {
    Entity* child;

    for (child = ent->parts;
         (clearIndex >= 0 || setIndex >= 0) && child != NULL;
         child = child->next) {
        if (--setIndex == -1) {
            child->unkC.half[0] |= 0x1002;
        }
        if (--clearIndex == -1) {
            child->unkC.half[0] &= ~0x1002;
        }
    }
}
