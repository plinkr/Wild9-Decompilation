// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_n2p.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libspu_n2p.h"

u32 _spu_2pitch(s32 base, u32 fine) { return spu_2pitch(base, fine); }
