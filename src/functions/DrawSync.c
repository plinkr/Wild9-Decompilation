// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void DrawSync(s32 mode) {
    if (D_80075478.level >= 2) {
        D_80075474(D_800695E0, mode);
    }
    D_80075470->sync(mode);
}
