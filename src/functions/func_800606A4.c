// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// libcd EVENT.OBJ: delivers the CD-ROM data ready event (spec 0x40).
void func_800606A4(u8 intr, u8* result) { DeliverEvent(0xF0000003, 0x40); }
