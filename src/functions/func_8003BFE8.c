// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_8003BFE8(void) {
    if (D_80077A44 == &D_8007AFB8 || D_80077A44 == &D_8007B0A8) {
        if (D_80077A44 == &D_8007AFB8) {
            func_80052ED4(
                0, D_80077A98 < 1, D_8007AFA8, &D_8007BF50, D_80077914 > 0);
        } else {
            func_80052ED4(0, D_80077A98 <= 0 ? 9 : 8, D_8007AFA8, &D_8007BF50,
                          D_80077914 > 0);
        }
        func_80053440(0, D_8007D3C0, &D_8007F618, D_800777F8 > 0);
    } else {
        func_80052ED4(
            0, D_80077A8C < 16 || D_800779B8 <= 0, NULL, &D_8007BF50, 0);
        func_80053440(0, D_8007D3C0, &D_8007F618, 0);
    }
}
