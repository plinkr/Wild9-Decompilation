// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

/**
 * _SpuDataCallback: installs `callback` for the SPU DMA channel (4).
 */
void func_8005DF84(void* callback) { func_80057954(4, callback); }
