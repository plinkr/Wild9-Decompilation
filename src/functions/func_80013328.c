// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"

void func_80013328(D_8007B350_Slot* slot) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;
    D_8007BCC0_Entry* entry;
    POLY_FT4* prim;
    s32 i;
    s32 x;
    s32 y;
    s32 w;
    s32 u0;
    s32 u1;
    s32 over;
    s32 rgbc;
    s32 value;
    u32* ot;

    entry = D_8007BCC0;
    sheet = D_8007C8C0[slot->unk0].obj;
    if (sheet == NULL) {
        return;
    }
    frame = sheet->frames;
    prim = func_8001E920(6 * sizeof(POLY_FT4));
    if (prim == NULL) {
        return;
    }
    func_8001EBF8(prim);
    for (i = 0; i < 6; i++) {
        if (D_8007B350.vars.unk308 == 0) {
            entry->unk4 += entry->unk8;
            if (slot->unkC < entry->unk4) {
                entry->unk4 = -entry->unk0;
            }
            if (entry->unk4 + entry->unk0 < 0) {
                entry->unk4 = slot->unkC;
            }
        }
        x = entry->unk4;
        w = entry->unk0;
        u0 = frame->u0;
        y = entry->unk6 + slot->unk18;
        u1 = frame->u1;
        if (x < 0) {
            u0 -= (((x << 16) / w) * (u1 - u0)) >> 16;
            w += x;
            x = 0;
        }
        over = x + w;
        if (D_80081258.unk0 < over) {
            over -= D_80081258.unk0;
            u1 -= (((over << 16) / w) * (u1 - u0)) >> 16;
            w -= over;
        }
        prim->x0 = x;
        prim->y0 = y;
        prim->x1 = x + w;
        prim->y1 = y;
        prim->x2 = x;
        prim->y2 = entry->unk2 + y;
        prim->x3 = x + w;
        prim->y3 = entry->unk2 + y;
        prim->u0 = u0;
        prim->v0 = frame->v0;
        prim->u1 = u1;
        prim->v1 = frame->v0;
        prim->u2 = u0;
        prim->v2 = frame->v1;
        prim->u3 = u1;
        prim->v3 = frame->v1;
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        value = entry->unkC;
        rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
        if (frame->flags & 0x10) {
            rgbc |= 0x02000000;
        }
        setRGBC0(prim, rgbc);
        if (prim->y2 > 0 && prim->y0 < D_80081258.unk2) {
            ot = g_CurOt;
            prim->tag = ot[0x3FF] | 0x09000000;
            ot[0x3FF] = (u32)prim & 0xFFFFFF;
        }
        prim++;
        entry++;
    }
}
