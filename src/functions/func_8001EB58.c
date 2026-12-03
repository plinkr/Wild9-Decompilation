// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8001EB58(void) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* next;

    for (block = D_80077950[D_80077560]; block != NULL; block = next) {
        next = block->unk8;
        block->unk10 = -block->unk10;
        D_80077550--;
        func_8001E53C(block);
        func_8001E454(block);
    }
    D_80077950[D_80077560] = NULL;
}
