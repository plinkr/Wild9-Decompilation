// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Reads `size` bytes of the memory card file `name` on `port` into `dst`,
// after its two header sectors.
s32 func_800559A4(char* name, s32 port, void* dst, s32 size) {
    func_800559A4_Block buf;
    char path[64];
    s32 result;
    s32 fd;

    strcpy(path, name);
    result = func_800555E8(port);
    if (result == 0) {
        fd = open(path, 1);
        if (fd != -1) {
            result = read(fd, &buf, sizeof(buf));
            if (result != -1) {
                read(fd, &buf, sizeof(buf));
                for (; size > 0;
                     size -= sizeof(buf), dst = (u8*)dst + sizeof(buf)) {
                    memset(&buf, 0, sizeof(buf));
                    result = read(fd, &buf, sizeof(buf));
                    if (size < 0x80) {
                        memcpy(dst, buf.data, size);
                    } else {
                        *(func_800559A4_Block*)dst = buf;
                    }
                    if (result == -1) {
                        break;
                    }
                }
            }
            close(fd);
            if (result == -1) {
                result = 1;
            } else {
                result = 0;
            }
        } else {
            result = 5;
        }
    }
    return result;
}
