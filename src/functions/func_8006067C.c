// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// libcd EVENT.OBJ: delivers the CD-ROM command complete event (spec 0x20).
void func_8006067C(u8 intr, u8* result) { DeliverEvent(0xF0000003, 0x20); }
