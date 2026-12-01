// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_8001E404(void* ptr) {
    D_80075F0C_Block* block = (D_80075F0C_Block*)ptr - 1;
    s32 ret = func_8001E340(block, 1);

    if ((ret == 0) && (block->unk10 < 0)) {
        ret = -6;
    }
    return ret;
}
