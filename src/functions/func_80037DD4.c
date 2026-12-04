// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_80037DD4(s32 a, u8 op, s32 b) {
    s32 result = 0;

    switch (op) {
    case 2:
        if (a == b) {
            result = 1;
        }
        break;
    case 3:
        if (a != b) {
            result = 1;
        }
        break;
    case 4:
        if (a < b) {
            result = 1;
        }
        break;
    case 5:
        if (a <= b) {
            result = 1;
        }
        break;
    case 6:
        if (a > b) {
            result = 1;
        }
        break;
    case 7:
        if (a >= b) {
            result = 1;
        }
        break;
    }
    return result;
}
