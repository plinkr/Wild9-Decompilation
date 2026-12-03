// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "gte.h"

// Draws the box between the world positions `min` and `max` (20.12 fixed point)
// as four outlines and prints `value` at its centre.
void func_8001BFEC(s32* min, s32* max, u32 color, s32 value) {
    SVECTOR v;
    func_8001C470_Xy sxy[8];
    func_8001C470_Xy xy[4];
    VECTOR half;
    VECTOR mid;
    func_8001C40C_Line* line;
    u32 rgb;
    s32 i;
    s32 x;

    rgb = color;
    if (color < 10) {
        rgb = D_8006E448[color].rgb[3];
    }
    line = func_8001E920(4 * sizeof(func_8001C40C_Line));
    if (line == NULL) {
        return;
    }
    func_8001EBF8(line);
    gte_SetRotMatrix(D_80077BA4);
    mid.vx = ((min[0] >> 1) + (max[0] >> 1)) >> 12;
    mid.vy = ((min[1] >> 1) + (max[1] >> 1)) >> 12;
    mid.vz = ((min[2] >> 1) + (max[2] >> 1)) >> 12;
    func_80024240(&mid, &mid);
    mid.vx += D_80077BA4->t[0];
    mid.vy += D_80077BA4->t[1];
    mid.vz += D_80077BA4->t[2];
    gte_SetTransVector(&mid);
    half.vx = (max[0] - min[0]) >> 13;
    half.vy = (max[1] - min[1]) >> 13;
    half.vz = (max[2] - min[2]) >> 13;
    for (i = 0; i < 8; i++) {
        if (i & 1) {
            v.vx = -half.vx;
        } else {
            v.vx = half.vx;
        }
        if (i & 2) {
            v.vy = -half.vy;
        } else {
            v.vy = half.vy;
        }
        if (i & 4) {
            v.vz = -half.vz;
        } else {
            v.vz = half.vz;
        }
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy[i]);
    }
    xy[0] = sxy[4];
    xy[1] = sxy[0];
    xy[2] = sxy[1];
    xy[3] = sxy[5];
    func_8001C40C(line, xy, rgb);
    line++;
    xy[0] = sxy[6];
    xy[1] = sxy[4];
    xy[2] = sxy[5];
    xy[3] = sxy[7];
    func_8001C40C(line, xy, rgb);
    line++;
    xy[0] = sxy[3];
    xy[1] = sxy[7];
    xy[2] = sxy[6];
    xy[3] = sxy[2];
    func_8001C40C(line, xy, rgb);
    xy[0] = sxy[0];
    xy[1] = sxy[2];
    xy[2] = sxy[3];
    xy[3] = sxy[1];
    func_8001C40C(line + 1, xy, rgb);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0;
    gte_ldv0(&v);
    gte_rtps();
    gte_stsxy(&sxy[0]);
    sprintf(D_8007C7A8, D_80077520, value);
    x = sxy[0].v.x;
    func_80025F44(
        D_8007C7A8, x - strlen((char*)D_8007C7A8) * 4, sxy[0].v.y, color);
}
