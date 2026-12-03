// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Host file reader: opens `name` with PCopen and sizes the range
// D_800778F4..D_80077B78 (the whole file when D_80077B78 is -1), then points
// D_80077B80 at `buf` or a new allocation for func_8001CDB0 to fill.
u8* func_8001CBD4(u8* name, u8* buf, s32 size) {
    s32 i;

    if (D_80077528 != -1 || (D_80077894 & 8)) {
        return NULL;
    }
    for (i = 0; i < 0x40 && name[i] != 0; i++) {
        D_8007C278[i] = name[i];
    }
    D_8007C278[i] = 0;
    D_80077528 = PCopen(D_8007C278, 0, 0);
    if (D_80077528 == -1) {
        return NULL;
    }
    D_80077894 = (D_80077894 | 8) & ~0x10;
    // The host can report a size before it is stable: read it until three
    // reads agree. A goto, not a do-while: the ROM's register choice (a0/a1
    // for the last read) needs the reads outside a loop construct.
retry:
    D_800777DC = PClseek(D_80077528, 0, 2) - D_800778F4;
    if (D_800777DC != PClseek(D_80077528, 0, 2) - D_800778F4 ||
        D_800777DC != PClseek(D_80077528, 0, 2) - D_800778F4) {
        goto retry;
    }
    if (D_80077B78 != -1) {
        if (D_800777DC < D_80077B78 - D_800778F4) {
            func_8001CB6C();
            return NULL;
        }
        D_800777DC = D_80077B78 - D_800778F4;
    }
    while (PClseek(D_80077528, D_800778F4, 0) != D_800778F4) {
    }
    D_80077BB4 = 0;
    D_80077B80 = buf;
    if (D_80077B80 != NULL && size < D_800777DC) {
        func_8001CB6C();
        D_80077B80 = NULL;
        return NULL;
    }
    if (buf == NULL) {
        D_80077B80 = func_8001E7BC(D_800777DC);
        if (D_80077B80 == NULL) {
            func_8001CB6C();
        }
    }
    return D_80077B80;
}
