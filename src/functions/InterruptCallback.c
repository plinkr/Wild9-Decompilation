// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void InterruptCallback(s32 arg0, void* callback) {
    D_800752D8->InterruptCallback(arg0, callback);
}
