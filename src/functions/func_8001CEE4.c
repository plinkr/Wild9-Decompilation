// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Loads a file: from the CD when its name ends in ";1", otherwise from the
// host (prefixed with the directory D_80077524 when set). Returns the buffer.
void* func_8001CEE4(u8* name, u8* buf, s32 size) {
    u8 path[0x80];
    s32 i;

    if (name == NULL || (buf != NULL && size == 0)) {
        return NULL;
    }
    D_800778F4 = 0;
    D_80077B78 = -1;
    for (i = 0; name[i] != 0; i++) {
    }
    if (i >= 2 && name[i - 1] == '1' && name[i - 2] == ';') {
        func_8001D490();
        return func_8001C938(name, buf, size);
    }
    if (D_80077524 != NULL) {
        for (i = 0; i < 0x80 && D_80077524[i] != 0; i++) {
            path[i] = D_80077524[i];
        }
        for (; i < 0x80 && *name != 0; i++) {
            path[i] = *name++;
        }
        path[i] = 0;
        name = path;
    }
    return func_8001CBD4(name, buf, size);
}
