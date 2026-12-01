// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80017BB0(void) {
    s32 i = 0;
    Entity** p = D_80081218;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                func_80017B64(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < 15);
}
