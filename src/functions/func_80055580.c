// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_80055580(char* name) {
    char buffer[0x40];

    strcpy(buffer, name);
    return format(buffer);
}
