// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void StoreImage(RECT* rect, u32* p) {
    func_8005A078(D_8006963C, rect);
    D_80075470->addque2(
        (s32 (*)(u32, u32))D_80075470->drs, (u32)rect, sizeof(RECT), (u32)p);
}
