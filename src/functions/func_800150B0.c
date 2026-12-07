// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "prim.h"
#include "frame.h"

void func_800150B0(s32 x, s32 y, u32 sheet, s32 index) {
    func_80026B20_Sheet* obj;
    func_80026B20_Frame* frame;
    func_800150B0_Prim* prim;
    u32* ot;

    if (sheet < 0xA0) {
        obj = D_8007C8C0[sheet].obj;
        if (obj != NULL && index < obj->unk4) {
            frame = &obj->frames[index];
            prim = func_8001E7BC(sizeof(func_800150B0_Prim));
            if (prim != NULL) {
                func_8001EBF8(prim);
                prim->sprt.x0 = x;
                prim->sprt.y0 = y;
                prim->sprt.w = frame->x1 - frame->x0;
                prim->sprt.h = frame->y1 - frame->y0;
                copyUV0Clut(&prim->sprt, frame);
                if (frame->flags & 0x10) {
                    setRGBC0(&prim->sprt, 0x66808080);
                } else {
                    setRGBC0(&prim->sprt, 0x64808080);
                }
                addPrimLen(g_CurOt, &prim->sprt, 4);
                setDrawTPage(&prim->tpage, 1, 1, frame->tpage);
                ot = g_CurOt;
                prim->tpage.tag = *ot | (prim->tpage.tag & 0xFF000000);
                *ot = (u32)&prim->tpage & 0xFFFFFF;
            }
        }
    }
}
