// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "gte.h"
#include "heap.h"

void func_8002F384(func_8002EF38_Point* points) {
    func_8002F624_Style style;
    func_8002F624_Prim* prim;
    func_8002EF38_Point* p;
    s32 i;

    prim = HeapAllocTop(6 * sizeof(func_8002F624_Prim));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    for (p = points, i = 0; i < 12; i += 3, p += 3) {
        gte_ldv3(&p[0], &p[1], &p[2]);
        gte_rtpt();
        gte_stsxy3(&p[0], &p[1], &p[2]);
        gte_stsz3(&p[0].screen.sz, &p[1].screen.sz, &p[2].screen.sz);
    }
    style.tpage = 0x20;
    style.rgb[0] = 0x806850;
    style.rgb[1] = 0x806850;
    style.rgb[2] = 0x101010;
    style.rgb[3] = 0x101010;
    func_8002F624(&points[0], &points[1], &points[6], &points[7], prim, &style);
    prim++;
    func_8002F624(&points[1], &points[2], &points[7], &points[8], prim, &style);
    prim++;
    func_8002F624(&points[2], &points[3], &points[8], &points[9], prim, &style);
    prim++;
    func_8002F624(
        &points[3], &points[4], &points[9], &points[10], prim, &style);
    prim++;
    func_8002F624(
        &points[4], &points[5], &points[10], &points[11], prim, &style);
    prim++;
    func_8002F624(
        &points[5], &points[0], &points[11], &points[6], prim, &style);
}
