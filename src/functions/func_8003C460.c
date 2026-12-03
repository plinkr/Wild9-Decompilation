// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

void func_8003C460(void) {
    SVECTOR dir;
    VECTOR pos;
    VECTOR step;
    s32 dist;
    s32 shade;
    s32 r;
    s32 g;
    s32 b;
    s32 i;

    dir.vx = D_80077AD0[0];
    dir.vy = D_80077AD0[1];
    dir.vz = D_80077AD0[2];
    gte_ldv0(&dir);
    gte_rtv0tr();
    gte_stlvl(&pos);
    step.vx = pos.vx >> 1;
    step.vy = pos.vy >> 1;
    dist = pos.vx >= 0 ? pos.vx : -pos.vx;
    if (dist < 0x2000 && pos.vz > 0) {
        shade = 0x7F - (dist >> 6);
        if (D_80077A44 == &D_8006F9A4) {
            shade >>= 1;
        }
    } else {
        shade = 0;
    }
    for (i = 0; i < 6; i++) {
        D_8007D3A8[i]->unk14 = pos.vx << 12;
        D_8007D3A8[i]->unk18 = pos.vy << 12;
        D_8007D3A8[i]->unk1C = pos.vz << 12;
        switch (i) {
        case 1:
            r = shade * 2;
            g = shade * 2;
            b = shade * 2;
            break;
        case 2:
            r = shade;
            g = shade >> 1;
            b = shade >> 1;
            break;
        case 3:
            r = shade >> 2;
            g = shade >> 1;
            b = shade >> 2;
            break;
        case 4:
            r = shade >> 2;
            g = shade >> 2;
            b = shade >> 1;
            break;
        default:
            if (D_80077A44 == &D_8006FA94 && i == 0) {
                r = 0xFF;
                g = 0xFF;
                b = 0xFF;
            } else {
                r = shade >> 1;
                g = shade >> 1;
                b = shade >> 1;
            }
            break;
        }
        D_8007D3A8[i]->unkC.c.r = r;
        D_8007D3A8[i]->unkC.c.g = g;
        D_8007D3A8[i]->unkC.c.b = b;
        if (i != 1) {
            pos.vx -= step.vx;
            pos.vy -= step.vy;
        }
        if (i == 2) {
            pos.vz -= 0x3426;
            step.vx >>= 3;
            step.vy >>= 3;
        }
    }
}
