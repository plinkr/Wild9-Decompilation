// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * libgpu: returns the low byte last written with GPU command `command`
 * (see func_8005BD70).
 */
u8 func_8005BD94(s32 command) { return D_80078548[command]; }
