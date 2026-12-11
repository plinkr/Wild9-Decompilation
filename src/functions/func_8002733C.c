// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "heap.h"

void func_8002733C(void) {
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    POLY_FT4* prims;
    POLY_FT4* prim;
    D_80077B14_Node* node;
    D_80077B14_Node* next;
    u8* color;
    s8* step;
    s32 value;
    s32 count;
    s32 sc;
    s32 sin;
    s32 cos;
    s32 i;

    D_80077BE0 = 0;
    if (D_80077904 <= 0) {
        return;
    }
    prim = NULL;
    prims = HeapAllocTop(D_80077904 * sizeof(POLY_FT4));
    if (prims != NULL) {
        prim = prims + D_80077904 - 1;
    }
    node = D_800779A0;
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    while (node != NULL) {
        next = node->next;
        if (node->unkB != 0) {
            if (D_8007B350.vars.unk308 == 0) {
                node->unkB--;
            }
        } else {
            if (D_8007B350.vars.unk308 == 0 && node->unk4C != NULL) {
                node->unk4C(node);
            }
            sc = D_8006FE08[node->unk3A & 0xFFF];
            sin = sc >> 16;
            cos = (s16)sc;
            m.m[0][0] = cos;
            m.m[1][0] = 0;
            m.m[2][0] = -sin;
            m.m[0][1] = 0;
            m.m[1][1] = 0x1000;
            m.m[2][1] = 0;
            m.m[0][2] = sin;
            m.m[1][2] = 0;
            m.m[2][2] = cos;
            if (node->unk38 & 0xFFF) {
                func_800268E0(&m, 1, node->unk38, 0);
            }
            if (node->unk3C & 0xFFF) {
                func_800268E0(&m, 2, node->unk3C, 0);
            }
            if (D_8007B350.vars.unk308 == 0) {
                node->unk38 += node->unk3E;
                node->unk3A += node->unk40;
                node->unk3C += node->unk42;
            }
            m.t[0] = node->unk14 >> 12;
            m.t[1] = node->unk18 >> 12;
            m.t[2] = node->unk1C >> 12;
            node->sprite->unk8 = node->unkC.color;
            if (func_80026B20(node->sprite, &m, prim)) {
                D_80077BE0++;
                if (prim != NULL) {
                    prim--;
                }
            }
            if (D_8007B350.vars.unk308 == 0) {
                if ((node->unkA & 1) || --node->unkC.c.unk6 != 0) {
                    color = node->unkC.rgb;
                    step = node->unkC.c.step;
                    count = 3;
                    for (i = 0; i < 3; i++) {
                        value = *color + *step;
                        if (value <= 0) {
                            value = 0;
                            count--;
                        } else if (value > 0xFF) {
                            value = 0xFF;
                        }
                        *color = value;
                        color++;
                        step++;
                    }
                    if (count == 0 && (node->unkA & 0x20)) {
                        node->unkC.c.unk6 = 1;
                    }
                    if (node->unk44 != 0 &&
                        (node->sprite->unk4 += node->unk44) <= 0 &&
                        (node->unkA & 0x40)) {
                        node->unkC.c.unk6 = 1;
                    }
                    node->unk20 += node->unk2C;
                    node->unk24 += node->unk30;
                    node->unk28 += node->unk34;
                    node->unk14 += node->unk20;
                    node->unk18 += node->unk24;
                    node->unk1C += node->unk28;
                } else {
                    func_80027C48(node);
                }
            }
        }
        node = next;
    }
    if (prims != NULL) {
        HeapFreeDeferred(HeapShrinkFront(prims, prim));
    }
    g_CameraMatrix = saved;
}
