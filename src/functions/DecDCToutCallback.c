// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/press/libpress.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "functions.h"

void DecDCToutCallback(void* callback) { DMACallback(1, callback); }
