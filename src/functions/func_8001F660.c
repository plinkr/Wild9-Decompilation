// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8001F660(void) {
    s32** p = D_8006A564;

    while (*p != NULL) {
        **p++ = 1;
    }
}
