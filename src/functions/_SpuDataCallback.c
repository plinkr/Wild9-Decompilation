// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// DMA channel 4 is the SPU.
void _SpuDataCallback(void* callback) { DMACallback(4, callback); }
