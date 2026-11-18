// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/sr_gaks.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"
#include "psyq/libspu_gaks.h"

void SpuGetAllKeysStatus(char* status) { spu_rgetallkeysstatus(0, 24, status); }
