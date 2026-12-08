// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Loads entry `index` of the archive `name`: offsets[0] is the entry count,
// offsets[index] and offsets[index + 1] the bounds of the entry in the file.
// The rest is func_8001CEE4 with a buffer allocated by the reader.
void* func_8001D04C(u8* name, s32* offsets, s32 index) {
    u8 path[0x80];
    s32 i;

    if (name == NULL || index <= 0 || offsets[0] < index) {
        return NULL;
    }
    D_800778F4 = offsets[index];
    D_80077B78 = offsets[index + 1];
    for (i = 0; name[i] != 0; i++) {
    }
    if (i >= 2 && name[i - 1] == '1' && name[i - 2] == ';') {
        func_8001D490();
        return func_8001C938(name, NULL, 0);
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
    return func_8001CBD4(name, NULL, 0);
}
