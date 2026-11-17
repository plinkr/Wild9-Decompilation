// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

/**
 * libcd: delivers the CD-ROM event 0xF0000003 with spec 0x20 (BIOS
 * DeliverEvent).
 */
void func_8006067C(void) { func_8005DF74(0xF0000003, 0x20); }
