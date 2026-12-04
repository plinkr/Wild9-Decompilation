// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "gte.h"

#define SWAP(a, b)                                                             \
    {                                                                          \
        (a) = (a) ^ (b);                                                       \
        (b) = (a) ^ (b);                                                       \
        (a) = (a) ^ (b);                                                       \
    }

void func_80019DAC(s32 all) {
    VECTOR pos;
    SVECTOR line[4];
    u32 colors[2];
    VECTOR out;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    u8* buf;
    func_8001C4E8_Line* prim;
    s32 count;
    s32 i;
    u32 color;
    u32 other;

    if (D_80077B1C == NULL || D_800777E0 == NULL) {
        return;
    }
    count = D_800777E0->unk2CC.unkC;
    // Two sets for flow (one after cross-jumping): count outranks other.
    if (all != 0) {
        count = 0;
    } else if (count < 0) {
        count = 0;
    }
    color = 0x8080;
    other = 0x4040;
    colors[0] = 0x808000;
    colors[1] = 0x404000;
    anim = &D_80077B1C[count];
    gte_SetRotMatrix(D_80077BA4);
    count = 1;
    if (all != 0) {
        count = D_8007786C;
    }
    for (; count > 0; count--) {
        frame = anim->unk4;
        buf = func_8001E920(anim->unk0 * 32 + 0xFF0);
        if (buf == NULL) {
            return;
        }
        // !FAKE: a macro's do-while(0)? its loop notes give i the weight that
        // ranks it above anim in global-alloc (i $s2, anim $s3)
        do {
            i = 0;
        } while (0);
        prim = (func_8001C4E8_Line*)(buf + anim->unk0 * 32 + 0xFE0);
        for (; i < anim->unk0; i++) {
            pos.vx = frame->unk10;
            pos.vy = frame->unk14;
            pos.vz = frame->unk18;
            func_80024240(&pos, &out);
            out.vx += D_80077BA4->t[0];
            out.vy += D_80077BA4->t[1];
            out.vz += D_80077BA4->t[2];
            gte_SetTransVector(&out);
            prim = func_80019C80(anim, frame, &pos, prim);
            if (i < anim->unk0 - 1) {
                line[0].vx = frame[0].unk10 - pos.vx;
                line[0].vy = frame[0].unk14 - pos.vy;
                line[0].vz = frame[0].unk18 - pos.vz;
                line[1].vx = frame[1].unk10 - pos.vx;
                line[1].vy = frame[1].unk14 - pos.vy;
                line[1].vz = frame[1].unk18 - pos.vz;
                prim = func_8001C3A4(line, color, prim);
                line[0].vx = frame[0].unk10 - pos.vx;
                line[0].vy = frame[0].unk14 - pos.vy - frame[0].unkC;
                line[0].vz = frame[0].unk18 - pos.vz;
                line[1].vx = frame[1].unk10 - pos.vx;
                line[1].vy = frame[1].unk14 - pos.vy - frame[1].unkC;
                line[1].vz = frame[1].unk18 - pos.vz;
                prim = func_8001C3A4(line, colors[0], prim);
                frame++;
                SWAP(color, other);
                SWAP(colors[0], colors[1]);
            }
        }
        prim++;
        if ((u8*)prim == buf + anim->unk0 * 32 + 0xFF0) {
            func_8001EA44(buf);
        } else {
            func_8001EBF8(func_8001E628(buf, prim));
        }
        anim++;
    }
}
