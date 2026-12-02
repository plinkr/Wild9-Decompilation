// SPDX-License-Identifier: AGPL-3.0-or-later

#ifndef WILD9_PRIM_H
#define WILD9_PRIM_H

#include "types.h"

// Packed stores into a textured PsyQ primitive (POLY_FT4, POLY_GT4). The game
// copies u0/v0 with the CLUT and u1/v1 with the texture page as one word
// each, a u/v pair as one halfword, and the colour with the GPU code as one
// word; PsyQ's layout keeps those fields as bytes, so the helpers carry the
// word access. `src` has the same u/v plus CLUT or texture page layout
// (func_80026B20_Frame).
#define copyUV0Clut(p, src) (*(u32*)&(p)->u0 = *(u32*)&(src)->u0)
#define copyUV1TPage(p, src) (*(u32*)&(p)->u1 = *(u32*)&(src)->u1)
#define copyUV3(p, uv) (*(u16*)&(p)->u3 = *(u16*)(uv))
#define setRGBC0(p, rgbc) (*(u32*)&(p)->r0 = (rgbc))

#endif
