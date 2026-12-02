// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Returns 0 when the two strings are equal, 1 otherwise.
s32 func_8001F090(s8* a, s8* b) {
    while (*a != 0) {
        if (*a++ != *b) {
            return 1;
        }
        b++;
    }
    return *b != 0;
}
