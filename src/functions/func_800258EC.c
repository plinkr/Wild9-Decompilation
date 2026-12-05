// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Width of `str` drawn with the sheet in slot `index`: a character's frame
// (func_800257B0) gives its width when unk12 has flag 1; otherwise it
// advances by unk10, or 8.
s32 func_800258EC(u8* str, s32 index) {
    func_80026B20_Sheet* sheet = D_8007C8C0[index].obj;
    s32 width;
    s8 c;

    if (sheet == NULL) {
        return 0;
    }
    width = 0;
    while ((c = *str++) != 0) {
        c = func_800257B0(c);
        if ((sheet->unk12 & 1) && c > 0 && c < sheet->unk4) {
            func_80026B20_Frame* frame = &sheet->frames[c];

            width += frame->u1 - frame->u0 + 1;
        } else if (sheet->unk10 != 0) {
            width += sheet->unk10;
        } else {
            width += 8;
        }
    }
    return width;
}
