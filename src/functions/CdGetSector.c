// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 CdGetSector(u8* madr, s32 size) { return CD_getsector(madr, size) == 0; }
