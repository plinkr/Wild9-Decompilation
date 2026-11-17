// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

/**
 * DecDCTinCallback: installs `callback` for the MDEC input DMA channel (0).
 */
void func_80067A80(void* callback) { func_80057954(0, callback); }
