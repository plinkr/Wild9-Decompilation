// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// Screen shake while D_800778C8 > 0: rumbles pad 0, sets the offset
// D_8007D400 from the next triple of D_80077594 scaled by the strength, and
// restarts the table at D_8006C3AC after its zero triple.
void func_80021F94(void) {
    s32 value;
    s32 shift;
    s32 sine;

    if (D_800778C8 > 0) {
        value = D_800778C8;
        if (value > 0x400) {
            value = 0x400;
        }
        sine = D_8006FE08[value & 0xFFF] >> 16;
        value = ((sine >= 0 ? sine : -sine) >> 4) + 0x20;
        if (value >= 0x100) {
            value = 0xFF;
        }
        func_8001DA34(0, 3, 0x20);
        func_8001DA70(0, 3, value);
        shift = D_800778C8 >> 8;
        if (shift > 0) {
            D_8007D400[0] = D_80077594[0] << shift;
            D_8007D400[1] = D_80077594[1] << shift;
            D_8007D400[2] = D_80077594[2] << shift;
        } else {
            D_8007D400[0] = D_80077594[0] >> (7 - (D_800778C8 >> 5));
            D_8007D400[1] = D_80077594[1] >> (7 - (D_800778C8 >> 5));
            D_8007D400[2] = D_80077594[2] >> (7 - (D_800778C8 >> 5));
        }
        if ((D_8007D400[0] | D_8007D400[1] | D_8007D400[2]) == 0) {
            D_80077594 = D_8006C3AC;
        } else {
            D_80077594 += 3;
        }
        D_800778C8 -= 10;
    } else {
        D_8007D400[0] = 0;
        D_8007D400[1] = 0;
        D_8007D400[2] = 0;
    }
}
