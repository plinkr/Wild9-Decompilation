// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_8002116C(RECT* a, RECT* b) {
    if (b->x >= a->x + a->w || b->y >= a->y + a->h) {
        return 0;
    }
    if (a->x >= b->x + b->w) {
        return 0;
    }
    return a->y < b->y + b->h;
}
