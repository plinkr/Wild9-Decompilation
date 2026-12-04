// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// One step of the memory card transfer started by func_800560D8 (read, mode
// 4) or func_8005616C (write, mode 8): one 0x80-byte sector per call. Returns
// 7 while busy, 0 when done, else the error kept in D_800778A0.
s32 func_80056200(void) {
    s32 mode;
    s32 result;
    s32 n;
    s32 i;

    mode = D_80077860 & 0xC;
    if (mode == 0xC || mode == 0) {
        D_800778A0 = 6;
        return 6;
    }
    if (D_80077860 & 0x70) {
        result = func_80055D20();
        if (result != 0) {
            return result;
        }
        return 7;
    }
    if (D_800776C4 == -1) {
        if (func_80056010() != 0) {
            return func_80055D20();
        }
        return 7;
    }
    result = func_80055B98();
    switch (result) {
    case 0:
        if (mode == 4) {
            if (!(D_80077860 & 1)) {
                D_80077860 |= 1;
                D_800777D0 = D_8007D1C0.header.type & 3;
                D_80077890 += 0x80;
            } else if (D_800777D0 != 0) {
                D_800777D0--;
                D_80077890 += 0x80;
            } else {
                n = D_800777A0 - D_80077B6C;
                if (n > 0x80) {
                    n = 0x80;
                }
                memcpy(D_80077B4C + D_80077B6C, D_8007D1C0.block.data, n);
                D_80077B6C += n;
                if (D_80077B6C >= D_800777A0) {
                    func_80055EEC();
                    D_800778A0 = 0;
                    return 0;
                }
            }
            memset((s8*)&D_8007D1C0, 0, sizeof(D_8007D1C0));
            lseek(D_800776C4, 0x80, 1);
            break;
        }
        if (D_800777D0 > 0) {
            D_80077890 += 0x80;
            i = 1 - D_800777D0;
            D_8007D1C0.block = D_80073FE8[i];
            D_800777D0--;
            break;
        }
        if (D_800777D0 == 0) {
            D_800777D0 = -1;
            D_80077890 += 0x80;
        } else {
            D_80077B6C += 0x80;
        }
        if (D_80077B6C >= D_800777A0) {
            func_80055EEC();
            D_800778A0 = 0;
            return 0;
        }
        n = D_800777A0 - D_80077B6C;
        if (n > 0x80) {
            n = 0x80;
        }
        memcpy(D_8007D1C0.block.data, D_80077B4C + D_80077B6C, n);
        break;
    case 6:
        if (mode == 4) {
            result = read(D_800776C4, &D_8007D1C0, sizeof(D_8007D1C0));
        } else {
            result = write(D_800776C4, &D_8007D1C0, sizeof(D_8007D1C0));
        }
        if (result == -1) {
            func_80055EEC();
            D_800778A0 = 6;
        }
        break;
    case 7:
        break;
    case 1:
        D_800778A0 = result;
        func_80055EEC();
        return func_80055D20();
    default:
        D_800778A0 = result;
        func_80055EEC();
        break;
    }
    return 7;
}
