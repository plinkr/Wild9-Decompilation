// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

/**
 * Resets the MDEC ("MDEC_rest"): func_80067AC8(mode), preceded by
 * ResetCallback for mode 0.
 */
void DecDCTReset(s32 arg0) {
    if (arg0 == 0) {
        ResetCallback();
    }
    func_80067AC8(arg0);
}
