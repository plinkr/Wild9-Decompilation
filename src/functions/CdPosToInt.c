// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 CdPosToInt(CdlLOC* p) {
    u8 temp_a1;
    u8 temp_a2;
    u8 temp_v1;

    temp_v1 = p->minute;
    temp_a2 = p->second;
    temp_a1 = p->sector;
    return (((((((temp_v1 >> 4) * 0xA) + (temp_v1 & 0xF)) * 0x3C) +
              (((temp_a2 >> 4) * 0xA) + (temp_a2 & 0xF))) *
             0x4B) +
            (((temp_a1 >> 4) * 0xA) + (temp_a1 & 0xF))) -
           0x96;
}
