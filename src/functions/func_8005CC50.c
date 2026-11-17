// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

/**
 * libgpu: installs func_8005C134 as the GPU DMA callback (channel 2).
 */
void func_8005CC50(void) { DMACallback(2, func_8005C134); }
