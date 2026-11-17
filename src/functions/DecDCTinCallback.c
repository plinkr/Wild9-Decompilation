// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// DMA channel 0 is the MDEC input.
void DecDCTinCallback(void* callback) { DMACallback(0, callback); }
