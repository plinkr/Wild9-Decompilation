// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// The game code calls abs(), which its compiler expanded inline (bgez/negu).
void func_800508C8(s32 index, s32 x, s32 y, s32 z) {
    index &= 0xFFFF;
    D_80077F10[index][0] = D_80077730[0];
    D_80077F10[index][1] = D_80077732[0];
    D_80077F10[index][2] = D_80077734[0];
    D_80077FD0[index][0] = D_80077738[0];
    D_80077FD0[index][1] = D_8007773A[0];
    D_80077FD0[index][2] = D_8007773C[0];
    D_80077740 = x + y + z;
    D_80077738[0] = x;
    D_8007773A[0] = y;
    D_8007773C[0] = z;
    D_80077730[0] = __builtin_abs(x - D_80077720);
    D_80077732[0] = __builtin_abs(y - D_80077724);
    D_80077734[0] = __builtin_abs(z - D_80077728);
}
