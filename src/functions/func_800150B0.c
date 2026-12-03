// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "prim.h"

void func_800150B0(s32 x, s32 y, u32 sheet, s32 index) {
    func_80026B20_Sheet* obj;
    func_80026B20_Frame* frame;
    func_800150B0_Prim* prim;
    u32* ot;
    u32* ot2;
    u32** table;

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
                ot = D_800779A4[0];
                prim->sprt.tag = *ot | 0x04000000;
                *ot = (u32)&prim->sprt & 0xFFFFFF;
                setlen(&prim->tpage, 1);
                // !FAKE: reading the OT table through a local keeps the ROM's
                // schedule of the second link (lead: a linking macro).
                table = D_800779A4;
                prim->tpage.code[0] = (frame->tpage & 0x9FF) | 0xE1000600;
                ot2 = table[0];
                prim->tpage.tag = *ot2 | (prim->tpage.tag & 0xFF000000);
                *ot2 = (u32)&prim->tpage & 0xFFFFFF;
            }
        }
    }
}
