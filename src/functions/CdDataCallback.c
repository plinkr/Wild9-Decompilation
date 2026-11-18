// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// DMA channel 3 is the CD-ROM.
void* CdDataCallback(void* callback) { return DMACallback(3, callback); }
