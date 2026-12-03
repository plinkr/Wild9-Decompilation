// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_8001B59C(void) {
    MATRIX m = *D_80077BA4;
    s32 i;

    for (i = 0; i < 15; i++) {
        Entity* node = D_80081218[i];

        if (node != NULL) {
            do {
                EntityData* data = node->data;
                Entity* next = node->next;

                if ((data->unk4.word & 0x90) == 0x10) {
                    func_80029030(node);
                } else {
                    func_8001B694(node);
                }
                node = next;
            } while (node != NULL);
            func_8001B25C(D_80081218[i], &m);
        }
    }
}
