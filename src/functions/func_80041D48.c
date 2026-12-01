// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"

void func_80041D48(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    Entity* ent;
    EntityData* obj;
    Entity* other;
    EntityData* target;
    u8 flag;
    s32 state;
    s32 dx;
    s32 dist;
    s32 idx;
    s16 kind;
    s16 kind2;
    s32 pan;
    s32 i;
    D_80077B14_Node* fx;

    ent = ctx->unk44;
    obj = ent->data;
    other = obj->unk3D8;
    flag = obj->unk3DC->unk4;
    target = other->data;
    if (flag == 1 && D_80077A94 == 0 && D_80077888 == 0) {
        state = target->unkA;
        D_80077888 = flag;
        dx = (obj->unk2CC.unk20 - target->unk2CC.unk20) >> 12;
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
                    if (obj->unk190.unk32 == 0) {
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
        kind = D_80077A0C[idx];
        if (kind == 2 || kind == 3) {
            if (D_80077A44->unk40 == 0) {
                if (D_800777E8 < 0x28 && D_80077B74 < 0x1E &&
                    (D_80077A44 != &D_8006F8B4 || kind != 5)) {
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
                        kind2 = D_80077A0C[target->unk160];
                        if (kind2 == 2) {
                            func_8004F5F4(0x3F, 0x3FFF, 0x40, 1);
                        } else if (kind2 == 3) {
                            func_8004F5F4(0x3C, 0x3FFF, 0x40, 1);
                        } else {
                            func_8004F5F4(0x3D, 0x3FFF, 0x40, 1);
                        }
                    }
                }
            } else if (kind == 2 && D_800777E8 < 0x14 && D_800779B8 > 0 &&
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
                if (dist < 0x78 && kind != 5) {
                    D_80077B74 = 0x64;
                }
            } else if (D_80077A44->unk40 == 0) {
                if (dist < 0xFA) {
                    if (D_80077824 >= 0xC9 &&
                        (D_8007B350.unk0[9] == 0 ? dist < 0x32 : dist < 0x78) &&
                        (D_80077984 == 0 || D_80077910 == target->unk160) &&
                        D_800779B8 > 0) {
                        D_80077910 = target->unk160;
                        if (D_80077A94 == 0) {
                            D_8007B350.unk0[3]--;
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
                            D_80077AFC[D_80077910].vx + (D_80077AA4 >> 3);
                        D_80077BE8 = 0;
                        D_8007D420[2] =
                            D_80077AFC[D_80077910].vz + (D_80077A9C >> 3);
                        func_8003C174(ent, -1, 2);
                        func_8003C174(ent, -1, 3);
                        func_8003C174(ent, 0x16, 0);
                        D_80077A38 = 3;
                        D_80077B90 = 3;
                        func_8004F5F4(0x42, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0x36, 0x3FFF, 0x40, 1);
                        if (D_80077A44 == &D_8006FB84) {
                            ent = func_80028B98(0xE, 0);
                            obj = ent->data;
                            obj->unk160 = target->unk160;
                            obj->unk164 = -1;
                            obj->unk168 = 2;
                            obj->unk4 |= 0x100;
                            obj->unk190.unk0 &= ~0x80;
                            obj->unk2CC.unk20 =
                                D_8007792C[target->unk160].vx << 12;
                            obj->unk2CC.unk24 =
                                D_8007792C[target->unk160].vy << 12;
                            obj->unk2CC.unk28 =
                                D_8007792C[target->unk160].vz << 12;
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
            } else if (target->unk168 != 0 || kind != 0x100) {
                if (kind == 0x200) {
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
                    D_80077A0C[target->unk160] = 0;
                    target->unk4 |= 0x10;
                    pos[0] = other->unk18.t[0];
                    pos[1] = other->unk18.t[1];
                    D_800777C4--;
                    pos[2] = other->unk18.t[2];
                    for (i = 0; i < 0xC; i++) {
                        vel[0] = func_8001F820(-0x32, 0x32) << 12;
                        vel[1] = func_8001F820(-0x20, 0x20) << 12;
                        vel[2] = func_8001F820(-0x32, 0x32) << 12;
                        fx = func_80027B64(0x11, pos, vel, 0);
                        if (fx != NULL) {
                            fx->unkC.c.g = 0x96;
                            fx->unkC.c.r = 0;
                            fx->unkC.c.b = 0;
                            fx->unk30 = 0x4000;
                            fx->sprite->unk4 = func_8001F820(2, 0x4C);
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
                    if (D_80077A0C[i] < 2) {
                        D_80077A0C[i] = 0x800;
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
