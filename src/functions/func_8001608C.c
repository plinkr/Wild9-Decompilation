// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"
#include "decomp.h"

void func_8001608C(void) {
    s32 i = 0;
    Entity** p = D_80081218;

    for (; i < 15; i++, p++) {
        Entity* node = *p;

        if (node == NULL) {
            continue;
        }

        do {
            EntityData* data = node->data;

            if ((data->unk4.half[0] & 0x211) == 0) {
                void (*fn)(Entity*) = data->unk400;

                if (fn != NULL) {
                    fn(node);
                }
            }
            node = node->next;
        } while (node != NULL);
    }
}
