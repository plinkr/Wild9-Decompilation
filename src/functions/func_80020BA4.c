// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "heap.h"

void func_80020BA4(void) {
    D_80077BD8_Atx* atx;
    D_80077BD8_Frame* cur;
    D_80077BD8_Frame* prev;
    DR_MOVE* buf;
    DR_MOVE* prim;
    u32* ot;
    RECT rect;
    s32 x;
    s32 y;
    s32 oldX;
    s32 oldY;

    if (D_80077A80 == 0) {
        return;
    }
    buf = HeapAllocTop(D_80077A80 * 5 * sizeof(DR_MOVE) + 4);
    if (buf == NULL) {
        return;
    }
    prim = buf + D_80077A80 * 5 - 1;
    for (atx = D_80077BD8; atx != NULL; atx = atx->next) {
        if (atx->unk8 < 0) {
            atx->unk8 = 0;
        } else if (atx->unk8 >= atx->unk6 << 8) {
            atx->unk8 = (atx->unk6 << 8) - 1;
        }
        prev = &atx->unk14[atx->unk8 >> 8];
        atx->unk8 += atx->unkA;
        if (atx->unk8 < 0) {
            atx->unk8 = (atx->unk6 << 8) - 1;
        } else if (atx->unk8 >= atx->unk6 << 8) {
            atx->unk8 = 0;
        }
        cur = &atx->unk14[atx->unk8 >> 8];
        if ((cur != prev &&
             (cur->unk8 != prev->unk8 || cur->unkA != prev->unkA)) ||
            (atx->unk4 & 1)) {
            rect.x = cur->unk8;
            rect.y = cur->unkA;
            rect.w = cur->unk2;
            rect.h = 1;
            SetDrawMove(prim, &rect, cur->unk4, cur->unk6);
            ot = g_CurOt;
            prim->tag = ot[0x3FF] | 0x05000000;
            ot[0x3FF] = (u32)prim & 0xFFFFFF;
            prim--;
        }

        oldY = atx->unkE;
        y = oldY + atx->unk12;
        while (y >= cur->unkE << 8) {
            y -= cur->unkE << 8;
        }
        while (y < 0) {
            y += cur->unkE << 8;
        }
        atx->unkE = y;
        y >>= 8;
        oldY >>= 8;

        oldX = atx->unkC;
        x = oldX + atx->unk10;
        while (x >= cur->unkC << 8) {
            x -= cur->unkC << 8;
        }
        while (x < 0) {
            x += cur->unkC << 8;
        }
        atx->unkC = x;
        x >>= 8;
        x &= ~3;
        oldX >>= 8;
        oldX &= ~3;

        if (y == oldY && x == oldX &&
            (cur == prev ||
             (cur->unk14 == prev->unk14 && cur->unk16 == prev->unk16)) &&
            !(atx->unk4 & 1)) {
            continue;
        }
        atx->unk4 &= ~1;
        rect.x = cur->unk14 + x;
        rect.y = cur->unk16 + y;
        rect.w = cur->unkC - x;
        rect.h = cur->unkE - y;
        SetDrawMove(prim, &rect, cur->unk10, cur->unk12);
        ot = g_CurOt;
        prim->tag = ot[0x3FF] | 0x05000000;
        ot[0x3FF] = (u32)prim & 0xFFFFFF;
        prim--;
        if (x != 0) {
            rect.x = cur->unk14;
            rect.y = cur->unk16 + y;
            rect.w = x;
            rect.h = cur->unkE - y;
            SetDrawMove(prim, &rect, cur->unk10 + cur->unkC - x, cur->unk12);
            ot = g_CurOt;
            prim->tag = ot[0x3FF] | 0x05000000;
            ot[0x3FF] = (u32)prim & 0xFFFFFF;
            prim--;
        }
        if (y != 0) {
            rect.x = cur->unk14 + x;
            rect.y = cur->unk16;
            rect.w = cur->unkC - x;
            rect.h = y;
            SetDrawMove(prim, &rect, cur->unk10, cur->unk12 + cur->unkE - y);
            ot = g_CurOt;
            prim->tag = ot[0x3FF] | 0x05000000;
            ot[0x3FF] = (u32)prim & 0xFFFFFF;
            prim--;
        }
        if (x != 0 && y != 0) {
            rect.x = cur->unk14;
            rect.y = cur->unk16;
            rect.w = x;
            rect.h = y;
            SetDrawMove(prim, &rect, cur->unk10 + cur->unkC - x,
                        cur->unk12 + cur->unkE - y);
            ot = g_CurOt;
            prim->tag = ot[0x3FF] | 0x05000000;
            ot[0x3FF] = (u32)prim & 0xFFFFFF;
            prim--;
        }
    }
    HeapFreeDeferred(HeapShrinkFront(buf, prim));
}
