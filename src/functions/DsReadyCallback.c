// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

s32 DsReadyCallback(s32 value) {
    s32 old = D_8007D3F4[0];

    D_8007D3F4[0] = value;
    return old;
}
