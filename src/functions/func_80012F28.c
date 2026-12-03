// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Swaps the red and blue fields of a 15 bit pixel.
#define SWAP_RB(p)                                                             \
    ((((p) & 0x1F) << 10) | ((p) & 0x3E0) | (((p) & 0x7C00) >> 10))

// Writes all `size` bytes at `data` to the PC file `fd`.
#define WRITE_ALL(fd, data, size)                                              \
    {                                                                          \
        s32 done = 0;                                                          \
        s32 total = (size);                                                    \
                                                                               \
        do {                                                                   \
            done += PCwrite(fd, (data) + done, total - done);                  \
        } while (done != total);                                               \
    }

// Saves the displayed frame buffer to the PC as the next free
// "<D_80077524>SONYnnnn.TGA", 16 rows at a time, bottom up.
void func_80012F28(void) {
    RECT rect;
    u16 pixel[2];
    u8 name[0x80];
    s32 i;
    s32 fd;
    s32 rows;
    s32 size;
    s32 left;
    s32 j;
    void* buf;
    u16* top;
    u16* bottom;

    for (i = 0; i < 9999; i++) {
        sprintf(name, D_80068874, D_80077524, i);
        // LIBSN's PCopen takes char*; the game's sprintf and PCcreat take u8*.
        if ((fd = PCopen((char*)name, 0, 0)) == -1) {
            break;
        }
        while (PCclose(fd) != 0) {
        }
    }
    if (fd != -1) {
        return;
    }
    fd = PCcreat(name, 0);
    if (fd == -1) {
        return;
    }
    rows = 16;
    size = D_80081258.unk0 * 32;
    buf = func_8001E7BC(size);
    if (buf == NULL) {
        return;
    }
    WRITE_ALL(fd, D_80069DD8, 18);
    switch (D_80077560 & 1) {
    case 0:
        rect.x = 0;
        rect.y = 0;
        break;
    case 1:
        rect.x = 0;
        rect.y = 0x100;
        break;
    }
    left = D_80081258.unk2;
    rect.y += left - rows;
    rect.w = D_80081258.unk0;
    rect.h = rows;
    do {
        if (left < rows) {
            rows = left;
        }
        StoreImage(&rect, buf);
        DrawSync(0);
        top = buf;
        bottom = top + rect.w * (rect.h - 1);
        for (j = 0; j < rect.h; j += 2) {
            for (i = 0; i < rect.w; i++) {
                pixel[0] = SWAP_RB(*top);
                pixel[1] = SWAP_RB(*bottom);
                *top++ = pixel[1];
                *bottom++ = pixel[0];
            }
            bottom -= rect.w * 2;
        }
        WRITE_ALL(fd, (char*)buf, size);
        left -= rows;
        rect.y -= rows;
    } while (left > 0);
    while (PCclose(fd) != 0) {
    }
    func_8001EA44(buf);
}
