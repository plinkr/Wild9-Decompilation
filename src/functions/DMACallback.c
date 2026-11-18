// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void* DMACallback(s32 arg0, void* callback) {
    return D_800752D8->DMACallback(arg0, callback);
}
