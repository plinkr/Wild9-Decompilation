// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libgpu_sys_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "functions.h"
#include "globals.h"
void func_8005A078(char* log, RECT* r) {
    switch (D_80075478.level) {
    case 1:
        if (r->w > D_80075478.w || r->w + r->x > D_80075478.w ||
            r->y > D_80075478.h || r->y + r->h > D_80075478.h || r->w <= 0 ||
            r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80075474(D_800695F4, log);
            D_80075474(D_80069600, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80075474(D_80069614, log);
        D_80075474(D_80069600, r->x, r->y, r->w, r->h);
        break;
    }
}
