// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Bounding box of count vertices: out[0] gets the minimum, out[1] the maximum.
void func_8001F888(SVECTOR* v, s32 count, SVECTOR* out) {
    VECTOR min;
    VECTOR max;

    min.vx = min.vy = min.vz = 0x7FFFFFFF;
    max.vx = max.vy = max.vz = 0x80000000;
    while (count--) {
        if (v->vx < min.vx) {
            min.vx = v->vx;
        }
        if (v->vy < min.vy) {
            min.vy = v->vy;
        }
        if (v->vz < min.vz) {
            min.vz = v->vz;
        }
        if (v->vx > max.vx) {
            max.vx = v->vx;
        }
        if (v->vy > max.vy) {
            max.vy = v->vy;
        }
        if (v->vz > max.vz) {
            max.vz = v->vz;
        }
        v++;
    }
    out[0].vx = min.vx;
    out[0].vy = min.vy;
    out[0].vz = min.vz;
    out[1].vx = max.vx;
    out[1].vy = max.vy;
    out[1].vz = max.vz;
}
