// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Looks up the state of `port` through D_80076440 and forwards it to
 * _padSetActAlign.
 */
s32 PadSetActAlign(s32 port, void* arg1) {
    return _padSetActAlign(D_80076440(port), arg1);
}
