// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

void func_80015DC8(void) {
    D_8007B350_Type* state;

    state = &D_8007B350.vars;
    if (state->unk3E4 | state->unk3E8 | state->unk3EC) {
        func_80015DC8_Prim* prim = func_8001E920(sizeof(func_80015DC8_Prim));
        DR_TPAGE* tpage;
        u32* ot;
        u32* ot2;
        u8 r;
        u8 g;
        u8 b;

        if (prim != NULL) {
            tpage = &prim->tpage;
            func_8001EBF8(prim);
            prim->poly.x0 = 0;
            prim->poly.y0 = 0;
            prim->poly.x1 = D_80081258.unk0;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = D_80081258.unk2;
            prim->poly.x3 = D_80081258.unk0;
            prim->poly.y3 = D_80081258.unk2;
            if (state->unk3E4 < 0x100) {
                r = state->unk3E4;
            } else {
                r = 0xFF;
            }
            prim->poly.r0 = r;
            if (state->unk3E8 < 0x100) {
                g = state->unk3E8;
            } else {
                g = 0xFF;
            }
            prim->poly.g0 = g;
            if (state->unk3EC < 0x100) {
                b = state->unk3EC;
            } else {
                b = 0xFF;
            }
            prim->poly.b0 = b;
            prim->poly.code = 0x2A;
            ot = D_800779A4[0];
            prim->poly.tag = ot[3] | 0x05000000;
            ot[3] = (u32)&prim->poly & 0xFFFFFF;
            setlen(tpage, 1);
            tpage->code[0] = 0xE1000640;
            ot2 = D_800779A4[0];
            tpage->tag = ot2[3] | (tpage->tag & 0xFF000000);
            ot2[3] = (u32)tpage & 0xFFFFFF;
        }
    }
    // The ROM recomputes the block address for the second fade.
    state = &D_8007B350.vars;
    if (state->unk3D8 | state->unk3DC | state->unk3E0) {
        func_80015DC8_Prim* prim = func_8001E920(sizeof(func_80015DC8_Prim));
        DR_TPAGE* tpage;
        u32* ot;
        u32* ot2;
        u8 r;
        u8 g;
        u8 b;

        if (prim != NULL) {
            tpage = &prim->tpage;
            func_8001EBF8(prim);
            prim->poly.x0 = 0;
            prim->poly.y0 = 0;
            prim->poly.x1 = D_80081258.unk0;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = D_80081258.unk2;
            prim->poly.x3 = D_80081258.unk0;
            prim->poly.y3 = D_80081258.unk2;
            if (state->unk3D8 < 0x100) {
                r = state->unk3D8;
            } else {
                r = 0xFF;
            }
            prim->poly.r0 = r;
            if (state->unk3DC < 0x100) {
                g = state->unk3DC;
            } else {
                g = 0xFF;
            }
            prim->poly.g0 = g;
            if (state->unk3E0 < 0x100) {
                b = state->unk3E0;
            } else {
                b = 0xFF;
            }
            prim->poly.b0 = b;
            prim->poly.code = 0x2A;
            ot = D_800779A4[0];
            prim->poly.tag = ot[3] | 0x05000000;
            ot[3] = (u32)&prim->poly & 0xFFFFFF;
            setlen(tpage, 1);
            tpage->code[0] = 0xE1000620;
            ot2 = D_800779A4[0];
            tpage->tag = ot2[3] | (tpage->tag & 0xFF000000);
            ot2[3] = (u32)tpage & 0xFFFFFF;
        }
    }
}
