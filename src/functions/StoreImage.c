// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void StoreImage(RECT* rect, u32* p) {
    func_8005A078(D_8006963C, rect);
    D_80075470->addque2((GpuExec)D_80075470->drs, rect, sizeof(RECT), (u32)p);
}
