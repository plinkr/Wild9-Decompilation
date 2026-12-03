// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

s32 DsSyncCallback(s32 value) {
    s32 old = D_8007D3F0[0];

    D_8007D3F0[0] = value;
    return old;
}
