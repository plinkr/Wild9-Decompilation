// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_M.OBJ: the state of the SPU memory allocator, with no code in the
// game.
// Ported from psy-q-decomp src/spu/s_m.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "globals.h"

s32 _spu_AllocBlockNum = 0;
s32 _spu_AllocLastNum = 0;
SPU_MALLOC* _spu_memList = NULL;
