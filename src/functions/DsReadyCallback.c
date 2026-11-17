// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * Stores `value` in D_8007D3F4 and returns the previous contents.
 */
s32 DsReadyCallback(s32 value) {
    s32 old = D_8007D3F4[0];

    D_8007D3F4[0] = value;
    return old;
}
