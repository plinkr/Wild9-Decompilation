// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "lines.h"

void* func_80019C80(func_80019718_Anim* anim, func_80019718_Frame* frame,
                    VECTOR* pos, void* prim) {
    func_8001FD54_Clnk* link;
    func_80019718_Anim* next;
    func_80019718_Frame* dest;
    // Two points are used; the ROM's frame holds four (0x20 bytes).
    SVECTOR line[4];
    s32 color;

    if (frame->unkE < 0xFF) {
        link = &anim->unk8[frame->unkE];
        next = &D_80077B1C[link->unk2];
        dest = &next->unk4[link->unk4];
        line[0].vx = frame->unk10 - pos->vx;
        line[0].vy = frame->unk14 - pos->vy;
        line[0].vz = frame->unk18 - pos->vz;
        line[1].vx = dest->unk10 - pos->vx;
        line[1].vy = dest->unk14 - pos->vy;
        line[1].vz = dest->unk18 - pos->vz;
        if (link->unk0 & 1) {
            color = (link->unk0 & 2) ? 0x40 : 0x80;
        } else {
            color = (link->unk0 & 2) ? 0x4000 : 0x8000;
        }
        if (link->unk0 & 0x80) {
            color |= 0x800000;
        }
        return AddLine3D(line, color, prim);
    }
    return prim;
}
