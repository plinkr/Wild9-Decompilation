// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80024C8C(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                func_8002461C(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < 15);
}
