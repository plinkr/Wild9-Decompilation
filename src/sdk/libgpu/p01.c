// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBGPU P01.OBJ.
// Ported from psy-q-decomp src/gpu/prim.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

u16 GetClut(s32 x, s32 y) { return getClut(x, y); }
