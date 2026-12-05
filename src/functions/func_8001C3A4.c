// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "gte.h"

func_8001C4E8_Line* func_8001C3A4(
    SVECTOR* pos, u32 color, func_8001C4E8_Line* line) {
    func_8001C470_Xy xy[4]; // Two are used; the ROM reserves 0x10 bytes.
    s32 i;

    for (i = 0; i < 2; i++) {
        gte_ldv0(&pos[i]);
        gte_rtps();
        gte_stsxy(&xy[i]);
    }
    return func_8001C4E8(line, xy, color);
}
