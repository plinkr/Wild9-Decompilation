// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 CdGetSector2(void* madr, s32 size) {
    return CD_getsector2(madr, size) == 0;
}
