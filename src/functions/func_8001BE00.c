// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "gte.h"

// Draws the box with corners `a` and `b` as four outlines.
void func_8001BE00(SVECTOR* a, SVECTOR* b, u32 color) {
    SVECTOR v;
    func_8001C470_Xy sxy[8];
    func_8001C470_Xy xy[4];
    func_8001C40C_Line* line;
    s32 i;

    if (color < 10) {
        color = D_8006E448[color].rgb[3];
    }
    line = func_8001E920(4 * sizeof(func_8001C40C_Line));
    if (line == NULL) {
        return;
    }
    func_8001EBF8(line);
    for (i = 0; i < 8; i++) {
        v.vx = (i & 1) ? a->vx : b->vx;
        v.vy = (i & 2) ? a->vy : b->vy;
        v.vz = (i & 4) ? a->vz : b->vz;
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy[i]);
    }
    xy[0] = sxy[4];
    xy[1] = sxy[0];
    xy[2] = sxy[1];
    xy[3] = sxy[5];
    func_8001C40C(line, xy, color);
    line++;
    xy[0] = sxy[6];
    xy[1] = sxy[4];
    xy[2] = sxy[5];
    xy[3] = sxy[7];
    func_8001C40C(line, xy, color);
    line++;
    xy[0] = sxy[3];
    xy[1] = sxy[7];
    xy[2] = sxy[6];
    xy[3] = sxy[2];
    func_8001C40C(line, xy, color);
    xy[0] = sxy[0];
    xy[1] = sxy[2];
    xy[2] = sxy[3];
    xy[3] = sxy[1];
    func_8001C40C(line + 1, xy, color);
}
