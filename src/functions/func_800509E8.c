// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "rng.h"

// Midpoint displacement: sets pts[mid] between pts[lo] and pts[hi], off by up
// to `amp` per axis, then recurses on both halves with half the amplitude.
void func_800509E8(SVECTOR* pts, s32 amp, s32 lo, s32 hi) {
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* m;
    s32 mid;

    if (hi - lo < 2) {
        return;
    }
    mid = (lo + hi) >> 1;
    a = &pts[lo];
    b = &pts[hi];
    m = &pts[mid];
    m->vx = ((a->vx + b->vx) >> 1) + RngRange(-amp, amp);
    m->vy = ((a->vy + b->vy) >> 1) + RngRange(-amp, amp);
    m->vz = ((a->vz + b->vz) >> 1) + RngRange(-amp, amp);
    func_800509E8(pts, amp >> 1, lo, mid);
    func_800509E8(pts, amp >> 1, mid, hi);
}
