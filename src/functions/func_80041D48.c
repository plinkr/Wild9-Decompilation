// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct func_80041D48_Obj {
    u8 pad0[0x4];
    u16 unk4;
    u8 pad6[0x4];
    u16 unkA;
    u8 padC[0x10];
    u8 unk1C;
    u8 pad1D[0x7];
    s32 unk24;
    u8 pad28[0x138];
    s32 unk160;
    s32 unk164;
    s32 unk168;
    u8 pad16C[0x24];
    s32 unk190;
    u8 pad194[0x2E];
    s16 unk1C2;
    u8 pad1C4[0x84];
    s16 unk248;
    s16 unk24A;
    s16 unk24C;
    u8 pad24E[0x9E];
    s32 unk2EC;
    s32 unk2F0;
    s32 unk2F4;
    u8 pad2F8[0xE0];
    struct func_80041D48_Ent* unk3D8;
    u8* unk3DC;
} func_80041D48_Obj;

typedef struct func_80041D48_Ent {
    u8 pad0[0x10];
    func_80041D48_Obj* unk10;
    u8 pad14[0x18];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} func_80041D48_Ent;

void func_80041D48(void* arg0) {
    s32 pos[3];
    s32 vel[3];
    func_80041D48_Ent* ent;
    func_80041D48_Obj* obj;
    func_80041D48_Ent* other;
    func_80041D48_Obj* target;
    u8 flag;
    s32 state;
    s32 dx;
    s32 dist;
    s32 idx;
    u16 kind;
    s16 kind2;
    s32 pan;
    s32 i;
    void* fx;

    ent = M2C_FIELD(arg0, func_80041D48_Ent**, 0x44);
    obj = ent->unk10;
    other = obj->unk3D8;
    flag = obj->unk3DC[4];
    target = other->unk10;
    if (flag == 1 && D_80077A94 == 0 && D_80077888 == 0) {
        state = target->unkA;
        D_80077888 = flag;
        dx = (obj->unk2EC - target->unk2EC) >> 12;
        dist = dx >= 0 ? dx : -dx;
        if (state == 0x10) {
            if (D_80077A44->unk40 == flag) {
                if (target->unk248 == 0xF) {
                    D_80077964 = 0x1E;
                    obj->unk248 = 0x15;
                    obj->unk24A = 0x15;
                    obj->unk24C = 0x15;
                    obj->unk24 = 0;
                    obj->unk1C &= 0x7F;
                    func_8004F5F4(0x79, 0x3FFF, 0x40, 1);
                    if (D_800779FC < 0xC9) {
                        D_800779FC = 0xC8;
                        D_800779F4 = 3;
                    }
                    if (D_80077A00 < 0xC9) {
                        D_80077A00 = 0xC8;
                        D_800779F8 = 3;
                    }
                    func_8002A0A8(obj, -0x96);
                    if (obj->unk1C2 == 0) {
                        obj->unk248 = 0x11;
                        obj->unk24A = 0x11;
                        obj->unk24C = 0x11;
                        obj->unk24 = 0;
                        obj->unk1C &= 0x7F;
                        func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                    }
                } else {
                    func_8004F5F4(0x7B, 0x3FFF, 0x40, 1);
                    func_8004F5F4(0x81, 0x3FFF, 0x40, 1);
                    obj->unk1C &= 0x7F;
                    obj->unk248 = state;
                    obj->unk24A = state;
                    obj->unk24C = state;
                    obj->unk24 = 0;
                    D_80077788 = 0x50;
                    D_800779B8--;
                    if (D_800779B8 <= 0) {
                        D_8007D410[0] =
                            D_8007B2D0[0] - ((D_80077AA4 * 0x190) >> 12);
                        D_8007D410[2] =
                            D_8007B2D0[2] - ((D_80077A9C * 0x190) >> 12);
                    }
                }
                if (D_800779FC <= 0) {
                    D_800779FC = 0;
                    D_800779F4 = 3;
                }
                if (D_80077A00 < 0x100) {
                    D_80077A00 = 0xFF;
                    D_800779F8 = 3;
                }
            } else {
                D_80077788 = 0x14;
            }
            return;
        }
        idx = target->unk160;
        kind = ((u16*)D_80077A0C)[idx];
        if (kind == 2 || kind == 3) {
            if (D_80077A44->unk40 == 0) {
                if (D_800777E8 < 0x28 && D_80077B74 < 0x1E &&
                    (D_80077A44 != &D_8006F8B4 || (s16)kind != 5)) {
                    if (D_800779FC < 0xC9) {
                        D_800779FC = 0xC8;
                        D_800779F4 = 3;
                    }
                    if (D_80077A00 < 0xC9) {
                        D_80077A00 = 0xC8;
                        D_800779F8 = 3;
                    }
                    D_8007796C = 0;
                    D_80077984 = D_80077824 >> 1;
                    if (D_80077984 >= 0x33) {
                        D_800779EC = 0;
                        D_800779BC = 3;
                        func_8004F5F4(0x54, 0x3FFF, 0x40, 1);
                        kind2 = ((s16*)D_80077A0C)[target->unk160];
                        if (kind2 == 2) {
                            func_8004F5F4(0x3F, 0x3FFF, 0x40, 1);
                        } else if (kind2 == 3) {
                            func_8004F5F4(0x3C, 0x3FFF, 0x40, 1);
                        } else {
                            func_8004F5F4(0x3D, 0x3FFF, 0x40, 1);
                        }
                    }
                }
            } else if ((s16)kind == 2 && D_800777E8 < 0x14 && D_800779B8 > 0 &&
                       D_80077964 == 0) {
                func_8002A0A8(obj, -0x96);
                D_80077964 = 0x3C;
                obj->unk24 = 0;
                obj->unk1C &= 0x7F;
                obj->unk248 = 0x11;
                obj->unk24A = 0x11;
                obj->unk24C = 0x11;
                if (D_800779FC < 0xC9) {
                    D_800779FC = 0xC8;
                    D_800779F4 = 3;
                }
                if (D_80077A00 < 0xC9) {
                    D_80077A00 = 0xC8;
                    D_800779F8 = 3;
                }
                func_8004F5F4(0x74, 0x3FFF, 0x40, 1);
                func_8004F5F4(
                    func_8001F7B4() != 0 ? 0x79 : 0x7A, 0x3FFF, 0x40, 1);
                func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
            }
        } else {
            if (D_80077A44 == &D_8006F8B4) {
                if (dist < 0x78 && (s16)kind != 5) {
                    D_80077B74 = 0x64;
                }
            } else if (D_80077A44->unk40 == 0) {
                if (dist < 0xFA) {
                    if (D_80077824 >= 0xC9 &&
                        (D_8007B374[0] == 0 ? dist < 0x32 : dist < 0x78) &&
                        (D_80077984 == 0 || D_80077910 == target->unk160) &&
                        D_800779B8 > 0) {
                        D_80077910 = target->unk160;
                        if (D_80077A94 == 0) {
                            D_8007B350[3]--;
                        }
                        if (D_800779FC < 0x100) {
                            D_800779FC = 0xFF;
                            D_800779F4 = 0xA;
                        }
                        if (D_80077A00 < 0x100) {
                            D_80077A00 = 0xFF;
                            D_800779F8 = 0xA;
                        }
                        D_80077A94 = 1;
                        D_8007D420[1] = dx;
                        D_8007D420[0] =
                            ((s32*)(D_80077AFC + D_80077910 * 0x10))[0] +
                            (D_80077AA4 >> 3);
                        D_80077BE8 = 0;
                        D_8007D420[2] =
                            ((s32*)(D_80077AFC + D_80077910 * 0x10))[2] +
                            (D_80077A9C >> 3);
                        func_8003C174(ent, -1, 2);
                        func_8003C174(ent, -1, 3);
                        func_8003C174(ent, 0x16, 0);
                        D_80077A38 = 3;
                        D_80077B90 = 3;
                        func_8004F5F4(0x42, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0x36, 0x3FFF, 0x40, 1);
                        if (D_80077A44 == &D_8006FB84) {
                            ent = func_80028B98(0xE, 0);
                            obj = ent->unk10;
                            obj->unk160 = target->unk160;
                            obj->unk164 = -1;
                            obj->unk168 = 2;
                            obj->unk4 |= 0x100;
                            obj->unk190 &= ~0x80;
                            obj->unk2EC = ((s32*)((u8*)D_8007792C +
                                                  target->unk160 * 0x10))[0]
                                          << 12;
                            obj->unk2F0 = ((s32*)((u8*)D_8007792C +
                                                  target->unk160 * 0x10))[1]
                                          << 12;
                            obj->unk2F4 = ((s32*)((u8*)D_8007792C +
                                                  target->unk160 * 0x10))[2]
                                          << 12;
                            func_8003C104(ent);
                            func_8003C174(ent, 7, -1);
                        }
                    } else {
                        if (D_800779FC < 0xC9) {
                            D_800779FC = 0xC8;
                            D_800779F4 = 3;
                        }
                        if (D_80077A00 < 0xC9) {
                            D_80077A00 = 0xC8;
                            D_800779F8 = 3;
                        }
                        pos[0] = 0;
                        pos[1] = 0;
                        pos[2] = 0;
                        func_8003DE34(ent, pos, dx < 0, 0xF);
                        switch (func_8001F7B4() & 3) {
                        case 0:
                            func_8004F5F4(0x4F, 0x3FFF, 0x40, 1);
                            break;
                        case 1:
                            func_8004F5F4(0x50, 0x3FFF, 0x40, 1);
                            break;
                        case 2:
                            func_8004F5F4(0x51, 0x3FFF, 0x40, 1);
                            break;
                        case 3:
                            func_8004F5F4(0x52, 0x3FFF, 0x40, 1);
                            break;
                        }
                        if (dx < 0) {
                            D_800779BC = 5;
                            if (D_80077B90 < 2) {
                                D_80077B90++;
                            } else if (D_80077B90 == 2) {
                                func_8003C174(ent, -1, 3);
                                pos[0] = 0x14;
                                D_80077B90++;
                                func_8003DB94(ent, pos);
                                D_80077828 = 0xA;
                            }
                        } else {
                            D_800779BC = 4;
                            if (D_80077A38 < 2) {
                                D_80077A38++;
                            } else if (D_80077A38 == 2) {
                                func_8003C174(ent, -1, 2);
                                pos[0] = -0x14;
                                D_80077A38++;
                                func_8003DB94(ent, pos);
                                D_80077828 = 0xA;
                            }
                        }
                        D_80077984 = 0x12C - dist;
                        D_8007796C = 0x200;
                        if (D_800779B8 <= 0) {
                            dist = 0;
                        }
                        if (dist < 0x78) {
                            D_800777F0 = (0xB4 - dist) * 16;
                        } else {
                            D_800777F0 = (0xFA - dist) * 8;
                        }
                        if (dx > 0) {
                            D_800777F0 = -D_800777F0;
                        }
                        D_80077964 = 0xA;
                    }
                    func_8004F5F4(
                        func_8001F7B4() & 1 ? 0x38 : 0x39, 0x3FFF, 0x40, 1);
                    obj->unk248 = 1;
                    obj->unk24A = 1;
                    obj->unk24C = 1;
                    obj->unk24 = 0;
                    obj->unk1C &= 0x7F;
                }
            } else if (target->unk168 != 0 || (s16)kind != 0x100) {
                if ((s16)kind == 0x200) {
                    if (D_800779FC < 0x33) {
                        D_800779FC = 0x32;
                        D_800779F4 = 3;
                    }
                    if (D_80077A00 < 0x33) {
                        D_80077A00 = 0x32;
                        D_800779F8 = 3;
                    }
                    func_8004F5F4(
                        func_8001F7B4() & 1 ? 0x89 : 0x8A, 0x3FFF, 0x40, 1);
                    ((s16*)D_80077A0C)[target->unk160] = 0;
                    target->unk4 |= 0x10;
                    pos[0] = other->unk2C;
                    pos[1] = other->unk30;
                    D_800777C4--;
                    pos[2] = other->unk34;
                    for (i = 0; i < 0xC; i++) {
                        vel[0] = func_8001F820(-0x32, 0x32) << 12;
                        vel[1] = func_8001F820(-0x20, 0x20) << 12;
                        vel[2] = func_8001F820(-0x32, 0x32) << 12;
                        fx = func_80027B64(0x11, pos, vel, 0);
                        if (fx != NULL) {
                            M2C_FIELD(fx, u8*, 0xD) = 0x96;
                            M2C_FIELD(fx, s8*, 0xC) = 0;
                            M2C_FIELD(fx, s8*, 0xE) = 0;
                            M2C_FIELD(fx, s32*, 0x30) = 0x4000;
                            M2C_FIELD(M2C_FIELD(fx, void**, 0x48), s16*, 4) =
                                func_8001F820(2, 0x4C);
                        }
                    }
                } else if (D_80077910 != idx) {
                    if (D_800779B8 > 0) {
                        D_80077910 = idx;
                        if (D_800779FC < 0x100) {
                            D_800779FC = 0xFF;
                            D_800779F4 = 3;
                        }
                        if (D_80077A00 < 0x100) {
                            D_80077A00 = 0xFF;
                            D_800779F8 = 3;
                        }
                        func_8004F5F4(0x71, 0x3FFF, 0x40, 1);
                        func_8004F5F4(func_8001F7B4() != 0 ? 0x79 : 0x7A,
                                      0x3FFF, 0x40, 1);
                        if (D_80077964 == 0) {
                            func_8002A0A8(obj, -0x96);
                            D_80077964 = 0x3C;
                            obj->unk248 = 0x11;
                            obj->unk24A = 0x11;
                            obj->unk24C = 0x11;
                            obj->unk24 = 0;
                            obj->unk1C &= 0x7F;
                            func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                        }
                    }
                    // !FAKE: reusing the loop counter keeps the index in s1.
                    i = target->unk160;
                    if (((s16*)D_80077A0C)[i] < 2) {
                        ((s16*)D_80077A0C)[i] = 0x800;
                    }
                }
            }
            if ((D_800778B8 >> 1) < D_80077824) {
                if (D_80077A44 == &D_8006F8B4) {
                    pan = 0x70;
                    if (dx > 0) {
                        pan = 0x10;
                    }
                    func_8004F5F4(0x46, 0x3FFF, pan, 1);
                } else if (D_80077A44 == &D_8006F9A4) {
                    pan = 0x70;
                    if (dx > 0) {
                        pan = 0x10;
                    }
                    func_8004F5F4(0x47, 0x3FFF, pan, 1);
                } else if (D_80077A44 == &D_8006FB84) {
                    pan = 0x70;
                    if (dx > 0) {
                        pan = 0x10;
                    }
                    func_8004F5F4(0x45, 0x3FFF, pan, 1);
                }
            }
        }
    }
}
