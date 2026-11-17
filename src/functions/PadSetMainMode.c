// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

/**
 * Looks up the state of `port` through D_80076440 and forwards it to
 * _padSetMainMode.
 */
s32 PadSetMainMode(s32 port, s32 arg1, s32 arg2) {
    return _padSetMainMode(D_80076440(port), arg1, arg2);
}
