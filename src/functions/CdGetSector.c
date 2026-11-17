// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 CdGetSector(void) { return CD_getsector() == 0; }
