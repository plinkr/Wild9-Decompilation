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

void func_8003EBBC(void) {
    SVECTOR sv;
    VECTOR rel;
    VECTOR out;
    // !FAKE: each loop has its own copy of z and c; one local shared by both
    // loops becomes one pseudo across the function and changes the allocation.
    s16* c;
    s32 z;
    s16* c2;
    s32 z2;
    s32 diff;
    EntityData* data;
    Entity* ent;
    s32 i;
    s32 j;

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
        if (D_80077920[i] != 0) {
            continue;
        }
        rel.vx = D_80077AFC[i].vx - (D_8007BF40[0] & ~0x7FF);
        rel.vz = D_80077AFC[i].vz - (D_8007BF40[2] & ~0x7FF);
        if (rel.vx >= 0x4000) {
            D_80077920[i] = 1;
        } else if (rel.vx < -0x4000) {
            D_80077920[i] = 2;
        } else if (rel.vz >= 0x4000) {
            D_80077920[i] = 3;
        } else if (rel.vz < -0x4000) {
            D_80077920[i] = 4;
        } else {
            D_80077AC4[(((rel.vx + 0x4000) >> 11) << 4) +
                       ((rel.vz + 0x4000) >> 11)] = D_80077838;
            sv.vx = D_80077AFC[i].vx - D_8007BF40[0];
            sv.vy = D_80077AFC[i].vy - D_8007BF40[1];
            sv.vz = D_80077AFC[i].vz - D_8007BF40[2];
            gte_ldv0(&sv);
            func_8003EBBC_gte_rtv0tr();
            gte_stlvl(&out);
            D_8007792C[i].vx = out.vx;
            D_8007792C[i].vy = out.vy;
            D_8007792C[i].vz = out.vz;
            // !FAKE: z and c as separate statements.
            z = D_80077A44->unk1C - 900;
            out.vz -= D_80077C0C[0] + z;
            c = D_80077C0C;
            if (out.vz > 0) {
                diff = out.vx - c[-2];
                if (diff < 0) {
                    diff = -diff;
                }
                if (diff < out.vz) {
                    switch (D_80077848[i]) {
                    case 0:
                    case 2:
                        D_80077848[i] = 1;
                        break;
                    case 1:
                        D_80077848[i] = 3;
                        break;
                    }
                    continue;
                }
            }
            D_80077848[i] = 0;
        }
    }

    for (i = 0; i < D_80077A44->count; i++) {
        if (D_80077920[i] == 0) {
            continue;
        }
        if (i == D_80077910) {
            D_80077910 = -1;
        }
        D_80077848[i] = 0;
        switch (D_80077920[i]) {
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
        D_80077AFC[i].vx =
            (D_8007BF40[0] & ~0x7FF) + ((sv.vx - 0x4000) & ~0x7FF) +
            (func_8001F7B4() & 0x3FF);
        D_80077AFC[i].vy = 0;
        D_80077AFC[i].vz =
            (D_8007BF40[2] & ~0x7FF) + ((sv.vz - 0x4000) & ~0x7FF) +
            (func_8001F7B4() & 0x3FF);
        D_80077AC0[i] = func_8001F7B4() & 0xFFF;
        D_80077B5C[i] = 0;
        if (D_80077A44 == &D_8006FA94) {
            D_80077B60[i] = 0;
        }
        D_80077A0C[i] = func_8001F7B4() & 1;
        if ((func_8001F7B4() & 0xFFF) >= 0xE75) {
            if (D_80077A44->unk40 == 1 && D_800777C4 < 2 &&
                (func_8001F7B4() & 3) == 1) {
                ent = func_80028B98(0x51, 0);
                if (ent != NULL) {
                    data = ent->data;
                    data->unk4 |= 0x100;
                    data->unk160 = i;
                    data->unk190.unk0 &= ~0x80;
                    data->unk2CC.unk20 = D_8007792C[i].vx << 12;
                    D_800777C4++;
                    data->unk2CC.unk24 = D_8007792C[i].vy << 12;
                    data->unk2CC.unk28 = D_8007792C[i].vz << 12;
                    data->unk25E = D_80077AC0[i] - D_80077808;
                    D_80077A0C[i] = 0x200;
                    D_80077AC0[i] = 0;
                } else {
                    D_80077A0C[i] = 0;
                }
            } else if (D_80077A44 == &D_8006F9A4 &&
                       (func_8001F7B4() & 0xFFF) >= 0xE75) {
                D_80077A0C[i] = 4;
            } else {
                D_80077A0C[i] += 2;
                if (D_80077A44->unk40 == 1 && D_80077A0C[i] == 2) {
                    D_80077AC0[i] = 0;
                }
            }
        }
        sv.vx = D_80077AFC[i].vx - D_8007BF40[0];
        sv.vy = D_80077AFC[i].vy - D_8007BF40[1];
        sv.vz = D_80077AFC[i].vz - D_8007BF40[2];
        gte_ldv0(&sv);
        func_8003EBBC_gte_rtv0tr();
        gte_stlvl(&out);
        D_8007792C[i].vx = out.vx;
        D_8007792C[i].vy = out.vy;
        D_8007792C[i].vz = out.vz;
        // !FAKE: z2 and c2 as separate statements.
        z2 = out.vz + 900;
        out.vz = z2 - D_80077C0C[0];
        c2 = D_80077C0C;
        if (out.vz > 0) {
            diff = out.vx - c2[-2];
            if (diff < 0) {
                diff = -diff;
            }
            if (diff < out.vz) {
                switch (D_80077848[i]) {
                case 0:
                case 2:
                    D_80077848[i] = 1;
                    break;
                case 1:
                    D_80077848[i] = 3;
                    break;
                }
            }
        }
        D_80077920[i] = 0;
    }
}
