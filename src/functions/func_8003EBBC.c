// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

// !FAKE: gte_rtv0tr that also clobbers $12-$15 (t4-t7): the allocation of the
// values live across the GTE sequence only matches with these clobbers.
#define func_8003EBBC_gte_rtv0tr()                                             \
    __asm__ volatile("nop\n\tnop\n\t.word 0x4A480012"                          \
                     :                                                         \
                     :                                                         \
                     : "$12", "$13", "$14", "$15")

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} func_8003EBBC_SVec;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} func_8003EBBC_Vec;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x15A];
    s32 unk160;
    u8 pad164[0x2C];
    s32 unk190;
    u8 pad194[0xCA];
    s16 unk25E;
    u8 pad260[0x8C];
    s32 unk2EC;
    s32 unk2F0;
    s32 unk2F4;
} func_8003EBBC_Obj;

void func_8003EBBC(void) {
    func_8003EBBC_SVec sv;
    func_8003EBBC_Vec rel;
    func_8003EBBC_Vec out;
    // !FAKE: each loop has its own pointer locals; a local shared by both
    // loops becomes one pseudo across the function and changes the allocation.
    func_8003EBBC_Vec* pos;
    func_8003EBBC_Vec* dst;
    s16* c;
    s32 floor;
    s32 diff;
    func_8003EBBC_Vec* pos2;
    func_8003EBBC_Vec* dst2;
    func_8003EBBC_Vec* src;
    s16* c2;
    s32 top;
    s32 diff2;
    func_8003EBBC_Obj* obj;
    void* ret;
    s32 i;
    s32 j;
    u16 v;

    D_80077838++;
    if (D_80077838 == 0) {
        D_80077838 = 1;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                D_80077AC4[i * 16 + j] = 0;
            }
        }
    }

    for (i = 0; i < D_80077A44->count; i++) {
        if (((s16*)D_80077920)[i] != 0) {
            continue;
        }
        pos = (func_8003EBBC_Vec*)(i * 16 + (s32)D_80077AFC);
        rel.vx = pos->vx - (D_8007BF40[0] & ~0x7FF);
        rel.vz = pos->vz - (D_8007BF40[2] & ~0x7FF);
        if (rel.vx >= 0x4000) {
            ((s16*)D_80077920)[i] = 1;
        } else if (rel.vx < -0x4000) {
            ((s16*)D_80077920)[i] = 2;
        } else if (rel.vz >= 0x4000) {
            ((s16*)D_80077920)[i] = 3;
        } else if (rel.vz < -0x4000) {
            ((s16*)D_80077920)[i] = 4;
        } else {
            D_80077AC4[(((rel.vx + 0x4000) >> 11) << 4) +
                       ((rel.vz + 0x4000) >> 11)] = D_80077838;
            sv.vx = pos->vx - D_8007BF40[0];
            sv.vy = pos->vy - D_8007BF40[1];
            sv.vz = pos->vz - D_8007BF40[2];
            gte_ldv0(&sv);
            func_8003EBBC_gte_rtv0tr();
            gte_stlvl(&out);
            dst = (func_8003EBBC_Vec*)(i * 16 + (s32)D_8007792C);
            dst->vx = out.vx;
            dst->vy = out.vy;
            dst->vz = out.vz;
            // !FAKE: floor and c as separate statements.
            floor = M2C_FIELD(D_80077A44, s32*, 0x1C) - 900;
            out.vz -= D_80077C0C[0] + floor;
            c = D_80077C0C;
            if (out.vz > 0) {
                diff = out.vx - c[-2];
                if (diff < 0) {
                    diff = -diff;
                }
                if (diff < out.vz) {
                    switch (((s16*)D_80077848)[i]) {
                    case 0:
                    case 2:
                        ((s16*)D_80077848)[i] = 1;
                        break;
                    case 1:
                        ((s16*)D_80077848)[i] = 3;
                        break;
                    }
                    continue;
                }
            }
            ((s16*)D_80077848)[i] = 0;
        }
    }

    for (i = 0; i < D_80077A44->count; i++) {
        if (((s16*)D_80077920)[i] == 0) {
            continue;
        }
        if (i == D_80077910) {
            D_80077910 = -1;
        }
        ((s16*)D_80077848)[i] = 0;
        switch (((s16*)D_80077920)[i]) {
        case 1:
            sv.vx = 0;
            sv.vz = func_8001F7B4() & 0x7FFF;
            break;
        case 2:
            sv.vx = 0x7FFF;
            sv.vz = func_8001F7B4() & 0x7FFF;
            break;
        case 3:
            sv.vx = func_8001F7B4() & 0x7FFF;
            sv.vz = 0;
            break;
        case 4:
            sv.vx = func_8001F7B4() & 0x7FFF;
            sv.vz = 0x7FFF;
            break;
        }
        if (D_80077AC4[((sv.vx >> 11) << 4) + (sv.vz >> 11)] == D_80077838) {
            continue;
        }
        D_80077AC4[((sv.vx >> 11) << 4) + (sv.vz >> 11)] = D_80077838;
        ((func_8003EBBC_Vec*)D_80077AFC)[i].vx =
            (D_8007BF40[0] & ~0x7FF) + ((sv.vx - 0x4000) & ~0x7FF) +
            (func_8001F7B4() & 0x3FF);
        ((func_8003EBBC_Vec*)D_80077AFC)[i].vy = 0;
        ((func_8003EBBC_Vec*)D_80077AFC)[i].vz =
            (D_8007BF40[2] & ~0x7FF) + ((sv.vz - 0x4000) & ~0x7FF) +
            (func_8001F7B4() & 0x3FF);
        ((s16*)D_80077AC0)[i] = func_8001F7B4() & 0xFFF;
        ((s16*)D_80077B5C)[i] = 0;
        if (D_80077A44 == &D_8006FA94) {
            ((s16*)D_80077B60)[i] = 0;
        }
        ((s16*)D_80077A0C)[i] = func_8001F7B4() & 1;
        if ((func_8001F7B4() & 0xFFF) >= 0xE75) {
            if (D_80077A44->unk40 == 1 && D_800777C4 < 2 &&
                (func_8001F7B4() & 3) == 1) {
                ret = func_80028B98(0x51, 0);
                if (ret != NULL) {
                    obj = M2C_FIELD(ret, func_8003EBBC_Obj**, 0x10);
                    src = (func_8003EBBC_Vec*)(i * 16 + (s32)D_8007792C);
                    obj->unk4 |= 0x100;
                    obj->unk160 = i;
                    obj->unk190 &= ~0x80;
                    obj->unk2EC = src->vx << 12;
                    D_800777C4++;
                    obj->unk2F0 = src->vy << 12;
                    obj->unk2F4 = src->vz << 12;
                    obj->unk25E = ((u16*)D_80077AC0)[i] - D_80077808;
                    ((s16*)D_80077A0C)[i] = 0x200;
                    ((s16*)D_80077AC0)[i] = 0;
                } else {
                    ((s16*)D_80077A0C)[i] = 0;
                }
            } else if (D_80077A44 == &D_8006F9A4 &&
                       (func_8001F7B4() & 0xFFF) >= 0xE75) {
                ((s16*)D_80077A0C)[i] = 4;
            } else {
                v = ((u16*)D_80077A0C)[i] + 2;
                ((u16*)D_80077A0C)[i] = v;
                if (D_80077A44->unk40 == 1 && (s16)v == 2) {
                    ((s16*)D_80077AC0)[i] = 0;
                }
            }
        }
        pos2 = (func_8003EBBC_Vec*)(i * 16 + (s32)D_80077AFC);
        sv.vx = pos2->vx - D_8007BF40[0];
        sv.vy = pos2->vy - D_8007BF40[1];
        sv.vz = pos2->vz - D_8007BF40[2];
        gte_ldv0(&sv);
        func_8003EBBC_gte_rtv0tr();
        gte_stlvl(&out);
        dst2 = (func_8003EBBC_Vec*)(i * 16 + (s32)D_8007792C);
        dst2->vx = out.vx;
        dst2->vy = out.vy;
        dst2->vz = out.vz;
        // !FAKE: top and c2 as separate statements.
        top = out.vz + 900;
        out.vz = top - D_80077C0C[0];
        c2 = D_80077C0C;
        if (out.vz > 0) {
            diff2 = out.vx - c2[-2];
            if (diff2 < 0) {
                diff2 = -diff2;
            }
            if (diff2 < out.vz) {
                switch (((s16*)D_80077848)[i]) {
                case 0:
                case 2:
                    ((s16*)D_80077848)[i] = 1;
                    break;
                case 1:
                    ((s16*)D_80077848)[i] = 3;
                    break;
                }
            }
        }
        ((s16*)D_80077920)[i] = 0;
    }
}
