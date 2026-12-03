// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_800518B4(func_80051194_Obj* obj, EntityData* data) {
    func_80025304_Arg arg;
    s32 pos[3];
    SVECTOR* pt;
    s32 i;

    pos[0] = obj->pos[0] << 12;
    pos[1] = obj->pos[1] << 12;
    pos[2] = obj->pos[2] << 12;
    arg.unk0 = 1;
    arg.unk1 = 100;
    arg.unkA = 0xC0;
    arg.unkC = 0xC0;
    arg.unkE = 0xC0;
    pt = obj->pts;
    for (i = 0; i < 17; i++) {
        arg.unk4.half = pt->vx;
        arg.unk6.half = pt->vy;
        arg.unk8.half = pt->vz;
        pt++;
        func_80025304(data, pos, &arg);
    }
}
