// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001ED10(void) {
    D_80075F0C_Block* block = D_80075F0C;

    if (block != NULL) {
        do {
            block = block->next;
        } while (block != NULL);
    }
}
