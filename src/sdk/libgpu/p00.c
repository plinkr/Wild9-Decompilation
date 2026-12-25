// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBGPU P00.OBJ.
// Ported from dcb_decomp src/main/psyq/libgpu_p00.c (MIT, (c) 2026 ReGame
// Labs), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y) { return getTPage(tp, abr, x, y); }
