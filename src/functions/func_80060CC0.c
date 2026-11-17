// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

/**
 * CdDataCallback: installs `callback` for the CD-ROM DMA channel (3).
 */
void func_80060CC0(void* callback) { func_80057954(3, callback); }
