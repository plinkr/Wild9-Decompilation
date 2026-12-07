// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"

s32 func_8001EBF8(void* ptr) {
    D_80075F0C_Block* block;
    D_80075F0C_Block* cur;
    D_80075F0C_Block* prev;
    D_80075F0C_Block* next;

    if (ptr == NULL) {
        return 0;
    }
    block = (D_80075F0C_Block*)ptr - 1;
    for (cur = D_8007D1B0[2]; cur != NULL; cur = cur->unk8) {
        if (cur == block) {
            prev = cur->unkC;
            next = cur->unk8;
            if (prev != NULL) {
                prev->unk8 = next;
            } else {
                D_8007D1B0[2] = next;
            }
            if (next != NULL) {
                next->unkC = prev;
            }
            cur->unk8 = D_80077950[g_DrawBufferIndex];
            D_80077950[g_DrawBufferIndex] = cur;
            return cur->unk10;
        }
    }
    return 0;
}
