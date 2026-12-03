// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Creates the memory card file `name` on `port` with room for `size` bytes.
s32 func_80055694(char* name, s32 port, u32 size) {
    char path[64];
    s32 result;
    s32 fd;

    strcpy(path, name);
    size = ((size + 0x20FF) / 0x2000) << 16;
    result = func_800555E8(port);
    if (result == 0) {
        fd = open(path, size | 0x200);
        if (fd != -1) {
            close(fd);
        } else {
            result = 5;
        }
    }
    return result;
}
