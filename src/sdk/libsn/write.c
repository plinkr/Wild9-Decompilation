// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSN WRITE.OBJ.

#include "types.h"
#include "functions.h"

s32 PCwrite(s32 fd, char* buf, u32 len) {
    s32 total = 0;
    s32 chunk;
    s32 n;

    while (len != 0) {
        chunk = len;
        if (len > 0x8000) {
            chunk = 0x8000;
        }
        n = _SN_write(0, fd, chunk, buf);
        total += n;
        if (n == -1) {
            return -1;
        }
        buf += n;
        len -= n;
        if (n < chunk) {
            return total;
        }
    }
    return total;
}
