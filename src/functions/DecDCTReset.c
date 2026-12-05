// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

/**
 * func_80067AC8 is Sony's MDEC_rest, the name its error string gives.
 */
void DecDCTReset(s32 arg0) {
    if (arg0 == 0) {
        ResetCallback();
    }
    func_80067AC8(arg0);
}
