// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// !FAKE: the position words at 0x2EC/0x2F0/0x2F4 are accessed with M2C_FIELD:
// as struct fields GCC lets the D_80077C0A/D_80077C0C loads pass the stores.
typedef struct func_80048D84_Obj {
    u8 pad0[0x4];
    u16 unk4;
    u8 pad6[0x160 - 0x6];
    s32 unk160;
    u8 pad164[0x190 - 0x164];
    s32 unk190;
    u8 pad194[0x26C - 0x194];
    u16 unk26C;
    u8 pad26E[0x278 - 0x26E];
    s16 unk278[7];
} func_80048D84_Obj;

typedef struct func_80048D84_Info {
    u8 pad0[0xC];
    u8 unkC;
} func_80048D84_Info;

typedef struct func_80048D84_Ctl {
    u8 pad0[0x48];
    func_80048D84_Info* unk48;
} func_80048D84_Ctl;

typedef struct func_80048D84_Ent {
    u8 pad0[0x10];
    func_80048D84_Obj* unk10;
    func_80048D84_Ctl* unk14;
} func_80048D84_Ent;

typedef struct func_80048D84_Arg {
    u8 pad0[0x44];
    func_80048D84_Ent* unk44;
} func_80048D84_Arg;

void func_80048D84(func_80048D84_Arg* arg0) {
    func_80048D84_Ent* ent;
    func_80048D84_Obj* obj;
    func_80048D84_Ent* other;
    func_80048D84_Obj* otherObj;
    func_80048D84_Ctl* ctl;
    s16* entry;
    s32 idx;
    s32 z;
    s32 delta;
    s32 range;
    s16 val;
    s32 scaled;

    ent = arg0->unk44;
    obj = ent->unk10;
    idx = obj->unk160;
    z = D_8007BF48[0] + D_80077820[idx];
    while (z < -0x63F) {
        z += D_80077820[15];
    }
    if (z < D_8007F638[0] + 0xD20 && D_8007C830[0] + 0x7E0 < z) {
        D_80077804 = idx;
    }
    if (D_800778CC == 1 || (D_80077B58 == idx && D_80077820[14] - 0x640 < z)) {
        D_80077834[idx] = func_80045DF0();
        if (D_800779D4 == 1 && D_80077840 == D_800779D4 && D_80077B00 == -1) {
            D_80077B00 = idx;
        }
        other = (func_80048D84_Ent*)D_80077750[idx];
        if (other != NULL) {
            otherObj = other->unk10;
            otherObj->unk4 |= 0x10;
            D_80077750[idx] = 0;
        }
        if (D_80077834[idx][6] >= 0) {
            func_80046288(idx);
        }
        obj->unk26C = D_80077834[idx][3];
        if (D_800778CC == 0) {
            if (++D_80077B58 == 15) {
                D_80077B58 = 0;
                D_8007BF40[2] += D_80077820[15];
            }
        }
        if (D_800778CC == 1) {
            obj->unk26C +=
                ((D_80077820[14] - D_80077820[idx]) / 48) * D_80077834[idx][4];
            if (idx == 14) {
                D_800778CC = 0;
                D_80077B58 = 0;
            }
        } else {
            D_80077784--;
            if (D_80077930 == 1 && D_80077784 == 0) {
                entry = D_80077834[idx];
                if (entry[6] < 0 && entry[0] > 300) {
                    other = func_80028B98(0x25, 0xF);
                    D_80077750[idx] = (s32)other;
                    if (other == NULL) {
                        D_80077784 = 15;
                        return;
                    }
                    range = D_80077834[idx][0] - 100;
                    D_80077A04[idx * 4] = func_8001F820(-range, range);
                    D_80077A04[idx * 4 + 1] = func_8001F820(-range, range);
                    otherObj = ((func_80048D84_Ent*)D_80077750[idx])->unk10;
                    otherObj->unk278[0] = 0x30;
                    otherObj->unk278[1] = 0x30;
                    otherObj->unk278[2] = 0x30;
                    otherObj->unk278[3] = 0x30;
                    otherObj->unk278[4] = 0x30;
                    otherObj->unk278[5] = 0x30;
                    otherObj->unk278[6] = 0x30;
                    otherObj->unk4 |= 0x100;
                    otherObj->unk190 &= ~0x80;
                }
            }
            if (D_80077784 == 0) {
                D_80077784 = (func_8001F7B4() & 0x10) + 0x10;
            }
        }
    }
    if (D_80077B00 == idx) {
        delta = (0x514 - z) >> 4;
        if (delta < D_80077824) {
            D_8007BF40[2] += D_80077824;
        } else {
            D_8007BF40[2] += delta;
            D_80077BC0 = (z < 0x5DC) ? 2 : 1;
        }
    }
    obj->unk26C += D_80077834[idx][4];
    M2C_FIELD(obj, s32*, 0x2EC) =
        (D_80077C08 + D_8007BF40[0] + D_80077A6C) << 12;
    M2C_FIELD(obj, s32*, 0x2F0) =
        (D_80077C0A + D_8007BF40[1] + D_80077A70) << 12;
    M2C_FIELD(obj, s32*, 0x2F4) = (D_80077C0C[0] + z) << 12;
    if (M2C_FIELD(obj, s32*, 0x2F4) < (s32)0xFF000000) {
        D_80077764 = idx;
    }
    other = (func_80048D84_Ent*)D_80077750[idx];
    if (other != NULL) {
        ctl = other->unk14;
        otherObj = other->unk10;
        if (ctl != NULL && (ctl->unk48->unkC & 4)) {
            otherObj->unk4 |= 0x10;
            D_80077750[idx] = 0;
        } else {
            M2C_FIELD(otherObj, s32*, 0x2EC) =
                (D_80077C08 + D_8007BF40[0] + D_80077A04[idx * 4] + D_80077A6C)
                << 12;
            M2C_FIELD(otherObj, s32*, 0x2F0) =
                (D_80077C0A + D_8007BF40[1] + D_80077A04[idx * 4 + 1] +
                 D_80077A70)
                << 12;
            M2C_FIELD(otherObj, s32*, 0x2F4) = (D_80077C0C[0] + z) << 12;
        }
    }
    if (z < D_8007C828[2] + 0x2A0 && D_8007C828[2] - 0x2A0 < z) {
        D_8007C828[14] = idx;
        val = D_80077834[idx][0];
        if (D_8007C828[9] != val) {
            scaled = (val * 0xB5) >> 8;
            D_8007C828[9] = val;
            D_8007C828[10] = scaled;
            if (scaled > 0) {
                D_8007C828[11] = ((val - scaled) << 12) / scaled;
                D_8007C828[12] = (scaled << 12) / (val - scaled);
            }
        }
    }
    if (z < D_8007F630[2] + 0x2A0 && D_8007F630[2] - 0x2A0 < z) {
        D_8007F630[14] = idx;
        val = D_80077834[idx][0];
        if (D_8007F630[9] != val) {
            scaled = (val * 0xB5) >> 8;
            D_8007F630[9] = val;
            D_8007F630[10] = scaled;
            if (scaled > 0) {
                D_8007F630[11] = ((val - scaled) << 12) / scaled;
                D_8007F630[12] = (scaled << 12) / (val - scaled);
            }
        }
    }
    if (D_80077AF0[idx] != D_80077834[idx][1]) {
        func_8003C174(ent, D_80077834[idx][1], D_80077AF0[idx]);
        D_80077AF0[idx] = D_80077834[idx][1];
    }
    if (D_80077834[idx][1] < 0) {
        obj->unk4 |= 4;
    } else {
        obj->unk4 &= ~4;
    }
}
