// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

/**
 * libgpu: writes a GPU command word to the port at D_80075580 and keeps its
 * low byte in D_80078548, indexed by the command (top byte).
 */
void func_8005BD70(u32 command) {
    *D_80075580 = command;
    D_80078548[command >> 24] = command;
}
