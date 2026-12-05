// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Writes `size` bytes of `src` to the memory card file `name` on `port`,
// after a file header and the icon (D_80073FE8).
s32 func_80055724(char* name, s32 port, void* src, s32 size) {
    func_800559A4_Block buf;
    D_8007D1C0_Header header;
    char path[64];
    s32 result;
    s32 fd;
    s32 i;

    strcpy(path, name);
    memset(&header, 0, sizeof(header));
    header.magic[0] = 'S';
    header.magic[1] = 'C';
    header.type = 0x11;
    header.blocks = (size + sizeof(header) * 2 + 0x1FFF) / 0x2000;
    // The module was built with the builtin memcpy, which inlines a constant
    // size copy (word moves: the stack and D_80074068 are word aligned).
    __builtin_memcpy(&header.title, &D_80074068, sizeof(header.title));
    for (i = 0; i < 16; i++) {
        header.clut[i] = D_80073FC8[i * 2] + (D_80073FC8[i * 2 + 1] << 8);
    }
    result = func_800555E8(port);
    if (result == 0) {
        fd = open(path, 2);
        if (fd != -1) {
            result = write(fd, &header, sizeof(header));
            if (result != -1) {
                result = write(fd, D_80073FE8, sizeof(D_80073FE8));
                if (result != -1) {
                    for (; size > 0;
                         src = (u8*)src + sizeof(buf), size -= sizeof(buf)) {
                        memset(&buf, 0, sizeof(buf));
                        if (size < 0x80) {
                            memcpy(buf.data, src, size);
                        } else {
                            buf = *(func_800559A4_Block*)src;
                        }
                        result = write(fd, &buf, sizeof(buf));
                        if (result == -1) {
                            break;
                        }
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
