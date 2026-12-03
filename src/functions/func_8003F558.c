// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"

void func_8003F558(ScriptCtx* ctx) {
    s32 pos[4];
    s32 vel[4];
    Entity* ent;
    EntityData* obj;
    D_80077B14_Node* part;
    func_80043764_Spot* pt;
    D_8007BD18_Slot* slot;
    s32 mode;
    // !FAKE: i, j and part each hold several values, as the ROM's registers
    // do (the sound id never crosses a call but sits in j's s2).
    s32 i;
    s32 j;
    u16 base;

    ent = ctx->unk44;
    obj = ent->data;
    if (obj->unkA == 2) {
        if (obj->unk190.unk32 >= 1000) {
            obj->unk190.unk32 = 999;
        }
        if (D_80077A44->unk40 == 0 && D_80077A44 != &D_8006F8B4) {
            obj->unk190.unk32 = 999 - (D_80077A38 + D_80077B90) * 166;
        }
        func_800538C8(
            D_8007D3C0, D_8007B350.vars.unkC - (D_8007B350.vars.unkC != 0), 5);
        func_800539C0(&D_8007F618, obj->unk190.unk32);
        if (D_80077924 > 0 && D_8007B350.vars.unk30 == 0) {
            D_80077924++;
            if (D_80077924 >= 51) {
                if (D_80077C00 != NULL) {
                    obj = D_80077C00->data;
                    obj->unk4.half[0] |= 0x10;
                    obj = D_80077BF8->data;
                }
                func_8004EC68();
                func_8003E5C0();
                D_8007B350.vars.unk30 = 1;
                D_80077924 = 0;
            }
        }
        mode = 0;
        if (D_800779F4 == 0 || D_800779B8 <= 0) {
            func_8001D96C(0, 0);
            D_800779FC = 0;
        } else {
            func_8001D96C(0, (u8)D_800779FC);
            D_800779F4--;
        }
        if (D_800779F8 == 0 || D_800779B8 <= 0) {
            func_8001D9B8(0, 0);
            D_80077A00 = 0;
        } else {
            func_8001D9B8(0, (u8)D_80077A00);
            D_800779F8--;
        }
        if (D_80077B74 > 0) {
            D_80077B74--;
            func_8003F3C0(ent, D_80077B74);
            if (D_80077B74 >= 31) {
                func_8002A0A8(obj, -3);
                if (D_800779FC < 128) {
                    D_800779FC = 127;
                    D_800779F4 = 1;
                }
                if (D_80077A00 < 21) {
                    D_80077A00 = 20;
                    D_800779F8 = 1;
                }
                if (D_80077BA8 == 0) {
                    D_80077BA8 = func_8004F5F4(0x59, 0x3FFF, 0x40, 1);
                    func_8004F5F4(0x5B, 0x3FFF, 0x40, 1);
                } else if (D_800779B8 > 0) {
                    func_80050024(D_80077BA8, 0x59, 0x3FFF, 0x40, 0x7F);
                }
            } else {
                D_80077BA8 = 0;
            }
        }
        if (obj->unk190.unk32 <= 0 && D_80077A44 == &D_8006F8B4) {
            D_80077B74 = 0;
            D_80077A38 = 3;
            D_80077B90 = 3;
        }
        if (D_80077A94 != 0) {
            func_8002A0A8(obj, -obj->unk190.unk32);
            D_80077B88 = 0;
            D_80077BC8 = 0;
            D_800777F0 = 0;
            obj->unk190.unkBE[2].unk2 = 0;
            if (D_80077BE8 == 0) {
                obj->unk190.unkBE[1].unk2 +=
                    (0x800 - obj->unk190.unkBE[1].unk2) >> 3;
                D_8007BF40[0] += (D_8007D420[0] - D_8007BF40[0]) >> 2;
                D_8007BF40[2] += (D_8007D420[2] - D_8007BF40[2]) >> 2;
                pos[0] = ent->unk18.t[0];
                pos[1] = ent->unk18.t[1] - 0xA000;
                D_80077A94++;
                pos[2] = ent->unk18.t[2] - 0x47000;
                vel[0] = func_8001F820(-2, 2) << 12;
                vel[1] = func_8001F820(-1, -4) << 12;
                vel[2] = func_8001F820(-1, -4) << 12;
                part = func_80027B64(7, pos, vel, 0);
                if (part != NULL) {
                    part->unkC.c.r = 0x30;
                    part->unkC.c.g = 0x30;
                    part->unkC.c.b = 0x30;
                    part->unk44 = -2;
                    part->sprite->unk4 = func_8001F820(20, 25);
                }
                if (obj->unk190.unkBE[0].unk2 < 0x3FC) {
                    if (obj->unk190.unkBE[0].unk2 < 0x2BC) {
                        pos[0] = 0;
                        pos[1] = 0xA0000;
                        pos[2] = 0;
                        func_8003DB94(ent, pos);
                        D_80077828 = 10;
                    }
                    obj->unk2CC.unk24 +=
                        (D_8007BCB0[1] - obj->unk2CC.unk24) >> 2;
                    obj->unk2CC.unk28 +=
                        (D_8007BCB0[2] - obj->unk2CC.unk28) >> 2;
                    obj->unk190.unkBE[0].unk2 +=
                        (0x400 - obj->unk190.unkBE[0].unk2) >> 2;
                } else {
                    if (obj->unk190.unkB8 == 0) {
                        ENTITY_SET_UNKB8(obj, 11);
                    }
                    if (D_80077A94 >= 0x4C) {
                        if (D_80077A94 == 0x4C) {
                            func_8004F5F4(0x53, 0x3FFF, 0x40, 1);
                        }
                        if (obj->unk2CC.unk24 < 0x12C000) {
                            obj->unk2CC.unk24 +=
                                ((obj->unk190.unkBE[0].unk2 - 0x400) >> 4)
                                << 12;
                            obj->unk190.unkBE[0].unk2 +=
                                (0x800 - obj->unk190.unkBE[0].unk2) >> 6;
                        } else {
                            if (D_80077924 == 0 &&
                                D_8007B350.vars.unk110 == 0) {
                                func_8004F5F4(0x43, 0x3FFF, 0x40, 1);
                                if (D_80077A44 == &D_8006F9A4) {
                                    func_8004F5F4(0x44, 0x3FFF, 0x40, 1);
                                }
                            }
                            if (D_8007B350.vars.unk110 == 0 &&
                                D_80077924 == 0) {
                                if (D_8007B350.vars.unkC == 0) {
                                    D_8007B350.vars.unk110 = 1;
                                    D_8007B350.vars.unk48 = 1;
                                } else {
                                    D_8007B350.vars.unk30 = -1;
                                    D_80077924 = 1;
                                    D_80077BAC++;
                                }
                            }
                        }
                    }
                }
            } else {
                s32 y = (D_80077C08[1] - 30) << 12;

                obj->unk2CC.unk24 = y;
                if (D_80077A44 == &D_8006FB84) {
                    obj->unk2CC.unk24 = y - 0x3C000;
                    if (D_80077824 > 0x40) {
                        D_80077824 = 0x40;
                    }
                    D_8007796C += 0x96;
                    obj->unk190.unkBE[1].unk2 += 0x100;
                    obj->unk2CC.unk28 += D_80077824 << 12;
                } else if (D_80077A44 == &D_8006F8B4) {
                    obj->unk2CC.unk24 = y - 0x6E000;
                    if (D_80077824 >= 0x10) {
                        D_80077824 = 0xF;
                    }
                    obj->unk190.unkBE[1].unk2 += 0xD;
                    obj->unk190.unkBE[0].unk2 += 0x1D;
                    obj->unk2CC.unk28 += D_80077824 << 12;
                } else {
                    obj->unk2CC.unk24 =
                        y - D_80077984 * D_8006FE08_HI(D_8007796C);
                    if (D_80077824 > 0x80) {
                        D_80077824 = 0x80;
                    } else if (D_80077824 >= 9) {
                        D_80077824 -= 8;
                    } else {
                        D_80077824 = 0;
                    }
                    D_8007BF40[0] += (D_80077AA4 * D_80077824) >> 12;
                    D_8007BF40[2] += (D_80077A9C * D_80077824) >> 12;
                }
                D_8007796C += 0x5C;
                if (D_8007796C >= 0x800) {
                    if (D_80077A44 == &D_8006F9A4) {
                        vel[0] = 0;
                        vel[1] = 0;
                        vel[2] = 0;
                        pos[0] = obj->unk2CC.unk20;
                        pos[1] = obj->unk2CC.unk24 + 0x64000;
                        pos[2] = obj->unk2CC.unk28;
                        part = func_80027B64(9, pos, vel, 5);
                        if (part != NULL) {
                            part->unk4C = func_8003D634;
                            part->unkC.c.r = 0x54;
                            part->unkC.c.g = 0x54;
                            part->unkC.c.b = 0x94;
                            part->unkC.c.step[0] = -4;
                            part->unkC.c.step[1] = -4;
                            part->unkC.c.step[2] = -10;
                            part->unk38 = 0x400;
                            part->unk44 = 2;
                            part->unk3A = -(s16)D_80077808;
                            part->sprite->unk4 = 25;
                        }
                    }
                    D_8007796C -= 0x800;
                    if (D_80077A44 == &D_8006F9A4) {
                        D_80077984 >>= 2;
                        if (D_80077984 == 0 && D_8007B350.vars.unk110 == 0 &&
                            D_80077924 == 0) {
                            if (D_8007B350.vars.unkC == 0) {
                                D_8007B350.vars.unk110 = 1;
                                D_8007B350.vars.unk48 = 1;
                            } else {
                                D_8007B350.vars.unk30 = -1;
                                D_80077924 = 1;
                            }
                        }
                    } else {
                        D_80077984 -= 20;
                        if (D_80077984 == 0 && D_8007B350.vars.unk110 == 0 &&
                            D_80077924 == 0) {
                            if (D_8007B350.vars.unkC == 0) {
                                D_8007B350.vars.unk110 = 1;
                                D_8007B350.vars.unk48 = 1;
                            } else {
                                D_8007B350.vars.unk30 = -1;
                                D_80077924 = 1;
                            }
                        }
                    }
                    if (D_80077984 < 30 && obj->unk190.unkB8 != 0) {
                        ENTITY_SET_UNKB8(obj, 0);
                    }
                }
            }
        } else {
            if (D_8007B350.vars.unk110 == 0) {
                if (D_80077A44->unk40 == 0) {
                    if (D_80077BF0 == 0) {
                        D_80077BF0 = func_8004F5F4(0x3A, 0x1FFF, 0x40, 1);
                    } else if (D_800779B8 > 0) {
                        func_80050024(D_80077BF0, 0x3A, 0x1FFF, 0x40,
                                      D_80077824 * 40 / D_800778B8 + 0x7F);
                    }
                } else {
                    if (D_80077858 == 0) {
                        D_80077858 = func_8004F5F4(0x72, 0x1FFF, 0x40, 1);
                    } else if (D_800779B8 > 0) {
                        func_80050024(D_80077858, 0x72, 0x1FFF, 0x40, 0x7F);
                    }
                }
            }
            if (obj->unk190.unk32 == 0 && D_80077A44->unk40 == 1) {
                if (((obj->unk1C & 0x80) && obj->unk190.unkB8 == 0x13) ||
                    obj->unk190.unkB8 == 3) {
                    ENTITY_SET_UNKB8(obj, 0x16);
                    func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                } else if (obj->unk190.unkB8 == 0x17 && D_80077BE8 == 0) {
                    D_80077BE8 = 1;
                    D_8007B350.vars.unkC--;
                }
            }
            if (D_80077BE8 == 0) {
                s32 d;

                if (D_800779B8 > 0 && D_80077A44->unk40 == 0) {
                    if (D_80077A44 == &D_8006FB84) {
                        d = D_8007C788[0].unkC * -2 - D_8007C788[0].unkC -
                            D_80077B88;
                        if (D_800777E8 < 0x3C000) {
                            D_80077B88 += d >> 1;
                        } else {
                            D_80077B88 += d >> 2;
                        }
                    } else {
                        d = -D_8007C788[0].unkC * 2 - D_80077B88;
                        if (D_800777E8 < 0x3C000) {
                            D_80077B88 += d >> 2;
                        } else {
                            D_80077B88 += d >> 4;
                        }
                    }
                    if (ABS(D_80077B88) > 0xDC) {
                        if (D_80077774 == 0) {
                            func_8004F5F4(0x55, 0x1FFF, 0x40, 1);
                            D_80077774 = 1;
                        }
                    } else {
                        D_80077774 = 0;
                    }
                    if (ABS(D_80077B88) > 0x12C) {
                        if (D_80077A44 == &D_8006FB84) {
                            if (D_80077AD8 == 0) {
                                D_80077AD8 =
                                    func_8004F5F4(0x76, 0x1FFF, 0x40, 1);
                            } else {
                                func_80050024(
                                    D_80077AD8, 0x76, 0x1FFF, 0x40, 0x7F);
                            }
                        }
                    } else {
                        D_80077AD8 = 0;
                    }
                } else if (D_800779B8 > 0 && D_80077964 == 0) {
                    d = -D_8007C788[0].unkC * 2 - D_80077B88;
                    if (D_800777E8 < 0x3C000) {
                        D_80077B88 += d >> 2;
                    } else {
                        D_80077B88 += d >> 4;
                    }
                } else {
                    D_80077B88 -= D_80077B88 >> 2;
                    if (ABS(D_80077B88) < 4) {
                        D_80077B88 = 0;
                    }
                }
                if (D_8007C788[0].unkC > 0 && D_800779B8 > 0) {
                    mode = 2;
                } else if (D_8007C788[0].unkC < 0 && D_800779B8 > 0) {
                    mode = 1;
                } else if (ABS(D_80077B88) >= 5) {
                    D_80077B88 -= D_80077B88 >> 2;
                } else {
                    D_80077B88 = 0;
                }
                if ((obj->unk190.unkB8 >= 0x11 && obj->unk190.unkB8 <= 0x13) ||
                    obj->unk190.unk32 <= 0) {
                    D_80077964 = 5;
                }
                if (D_80077964 == 0 &&
                    ((D_8007C788[0].unk4 & 0x40) || D_8007C788[0].unkA < 0) &&
                    D_800779B8 > 0) {
                    if (D_80077A44->unk40 == 1) {
                        mode = 6;
                    } else if (
                        D_80077824 == D_80077A44->unk28 && D_80077A00 < 0x65) {
                        D_80077A00 = 0x64;
                        D_800779F8 = 10;
                    }
                    if (D_80077824 < D_800778B8) {
                        if (D_8007C788[0].unkA < 0) {
                            D_80077824 = D_80077A44->unk28 +
                                         (((D_800778B8 - D_80077A44->unk28) *
                                           -D_8007C788[0].unkA) >>
                                          7);
                        } else if (D_800778B8 - 20 >= D_80077824) {
                            D_80077824 += 20;
                        }
                    } else if (D_800778B8 + 16 < D_80077824) {
                        D_80077824 -= 16;
                    } else {
                        D_80077824 = D_800778B8;
                    }
                } else {
                    if (D_80077964 != 0) {
                        D_80077964--;
                    }
                    if (D_80077A44->unk40 == 1) {
                        mode = 0;
                        if (obj->unk190.unkB8 == 0x11) {
                            D_800779C0++;
                            if (D_800779C0 == 20) {
                                if (D_800779FC < 0x9C) {
                                    D_800779FC = 0x9B;
                                    D_800779F4 = 20;
                                }
                                if (D_80077A00 < 0xC9) {
                                    D_80077A00 = 0xC8;
                                    D_800779F8 = 20;
                                }
                                func_8004F5F4(0x73, 0x3FFF, 0x40, 1);
                            }
                        } else {
                            D_800779C0 = 0;
                        }
                    }
                    if (D_800779B8 > 0) {
                        if (D_80077A44->unk40 == 1 && D_80077964 != 0) {
                            if (D_80077824 < 5) {
                                D_80077824 = 0;
                            } else {
                                D_80077824 -= 4;
                            }
                        } else {
                            if (D_80077A44->unk28 + 4 < D_80077824) {
                                D_80077824 -= 4;
                            } else {
                                D_80077824 = D_80077A44->unk28;
                            }
                        }
                    }
                }
                if (D_800779B8 > 0) {
                    if (D_80077A44->unk14 == 1) {
                        if (!(D_8007C788[0].unk4 & 0x8080)) {
                            D_80077BCC = 0;
                        } else if (D_8007B350.vars.unk30C > 0 ||
                                   D_8007B350.vars.unk310 > 0) {
                            D_80077BCC = 1;
                            if (D_80077984 < 50) {
                                i = -1;
                                if (D_8007BD18[0].unk14 == 0 &&
                                    (D_8007BD18[1].unk14 == 0 ||
                                     D_8007BD18[1].unk14 == 3)) {
                                    i = 0;
                                } else if (D_8007BD18[1].unk14 == 0 &&
                                           (D_8007BD18[0].unk14 == 0 ||
                                            D_8007BD18[0].unk14 == 3)) {
                                    i = 1;
                                }
                                if (i >= 0) {
                                    func_8002D0A4(ctx);
                                    if (D_80077760 != NULL) {
                                        EntityData* other = D_80077760->data;
                                        other->unk160 = i;
                                        if (other->unkA == 0x11 &&
                                            D_80077A8C >= 16) {
                                            D_8007BD18[i].unk1C = 1;
                                            D_800777FC++;
                                        } else {
                                            D_8007BD18[i].unk1C = 0;
                                        }
                                        D_8007BD18[i].unk4 =
                                            D_8007BF40[1] - 0xA0;
                                        D_8007BD18[i].unk14 = 1;
                                        func_8004F5F4(0x35, 0x3FFF, 0x40, 1);
                                    }
                                }
                            }
                        } else if (D_80077BCC == 0) {
                            func_8004F5F4(0x5A, 0x3FFF, 0x40, 1);
                            D_80077BCC = 1;
                        }
                    } else {
                        if (D_80077984 != 0) {
                            switch (obj->unk190.unkB8) {
                            case 5:
                            case 10:
                                if (D_8007796C < 0x470) {
                                    mode = 3;
                                }
                                break;
                            case 7:
                            case 12:
                                if (D_8007796C < 0x800) {
                                    mode = 3;
                                }
                                break;
                            }
                        } else if (
                            obj->unk190.unkB8 == 7 || obj->unk190.unkB8 == 12) {
                            if (D_800779FC < 0xC9) {
                                D_800779FC = 0xC8;
                                D_800779F4 = 5;
                            }
                            if (D_80077A00 < 0xC9) {
                                D_80077A00 = 0xC8;
                                D_800779F8 = 5;
                            }
                            func_8004F5F4(0x88, 0x3FFF, 0x40, 1);
                        }
                        base = obj->unk190.unkB8;
                        if (!(base >= 0x11 && base <= 0x12) &&
                            obj->unk190.unk32 != 0 &&
                            (D_8007C788[0].unk4 & 0x8080) && D_80077984 == 0) {
                            if (base == 0) {
                                ENTITY_SET_UNKB8(obj, 4);
                            } else {
                                ENTITY_SET_UNKB8(obj, 9);
                            }
                            D_8007796C = 0;
                            D_80077984 = 200;
                        }
                    }
                }
                if (D_80077A44->unk40 == 0) {
                    pos[0] = -0x42 - (D_80077BC8 >> 5);
                    pos[1] = (ABS(D_80077BC8) >> 8) + 1;
                    pos[2] = pos[1] * 2 - 0xA2;
                    if (D_80077A38 < 3) {
                        func_8003DFE8(ent, pos);
                        if (D_80077A44->unk3C == 1) {
                            pos[0] += D_80077B88 >> 4;
                            func_8003E46C(
                                ent, pos,
                                (D_80077B88 >= -0xFF ? (D_80077B88 + 0xFF) >> 3
                                                     : 0) >>
                                    (D_800777E8 >> 14));
                        }
                    } else {
                        func_80022780(pos, -D_80077BC8);
                        func_8003DE34(ent, pos, 1, -1);
                        pos[1] = (ABS(D_80077BC8) >> 8) + 1;
                        pos[2] = pos[1] * 2 - 0xA2;
                    }
                    pos[0] = 0x42 - (D_80077BC8 >> 5);
                    if (D_80077B90 < 3) {
                        func_8003DFE8(ent, pos);
                        if (D_80077A44->unk3C == 1) {
                            pos[0] += D_80077B88 >> 4;
                            func_8003E46C(ent, pos,
                                          (D_80077B88 < 0x100
                                               ? -((D_80077B88 - 0xFF) >> 3)
                                               : 0) >>
                                              (D_800777E8 >> 14));
                        }
                    } else {
                        func_80022780(pos, -D_80077BC8);
                        func_8003DE34(ent, pos, 0, -1);
                    }
                }
            } else if (D_80077A44->unk40 == 1) {
                D_80077B88 = 0;
                D_80077964--;
                if (obj->unk190.unkB8 == 0x11) {
                    D_800779C0++;
                    if (D_800779C0 == 20) {
                        func_8004F5F4(0x73, 0x3FFF, 0x40, 1);
                        if (D_800779FC < 0x9C) {
                            D_800779FC = 0x9B;
                            D_800779F4 = 20;
                        }
                        if (D_80077A00 < 0xC9) {
                            D_80077A00 = 0xC8;
                            D_800779F8 = 20;
                        }
                    }
                } else {
                    D_800779C0 = 0;
                }
                if (D_80077824 >= 5) {
                    D_80077824 -= 4;
                } else {
                    D_80077824 = 0;
                    if (D_80077964 < -30 && D_8007B350.vars.unk110 == 0 &&
                        D_80077924 == 0) {
                        if (D_8007B350.vars.unkC == 0) {
                            D_8007B350.vars.unk110 = 1;
                            D_8007B350.vars.unk48 = 1;
                        } else {
                            D_8007B350.vars.unk30 = -1;
                            D_80077924 = 1;
                        }
                    }
                }
            }
            if (D_80077984 < 40) {
                D_800777E8 = 0;
                D_80077984 = 0;
            } else {
                if (D_800779BC != 0 && D_80077A44->unk40 == 0) {
                    mode = D_800779BC;
                }
                D_800777E8 = D_80077984 * D_8006FE08_HI(D_8007796C);
                if (D_80077A44->unk40 == 0) {
                    D_8007796C += 0x40 + ((D_800778B8 - D_80077824) >> 3);
                } else {
                    D_8007796C += 0x40 + (D_800778B8 >> 3);
                }
                if (D_800779EC == 0 && D_8007796C >= 0x6A5) {
                    D_800779EC = 1;
                    func_8004F5F4(0x4E, 0x3FFF, 0x40, 1);
                }
                if (D_8007796C >= 0x800) {
                    D_8007796C -= 0x800;
                    if (D_80077A44->unk40 == 0) {
                        D_80077984 >>= 1;
                    } else {
                        D_80077984 = 0;
                    }
                }
            }
            if (ABS(D_80077B88) > 0x40 && (D_800778B8 >> 1) < D_80077824) {
                D_80077BC8 += (D_80077B88 * 2 - D_80077BC8) >> 4;
            } else {
                D_80077BC8 -= D_80077BC8 >> 3;
            }
            obj->unk2CC.unk20 = D_80077C08[0] << 12;
            obj->unk2CC.unk24 =
                ((D_80077C08[1] - 0xA0 + D_80077A44->unk34) << 12) - D_800777E8;
            obj->unk2CC.unk28 = (D_80077C08[2] + D_80077BDC) << 12;
            D_80077BEC = (D_80077BEC + 0x80) & 0xFFF;
            obj->unk190.unkBE[0].unk2 = D_80077A44->unk38;
            obj->unk190.unkBE[1].unk2 = 0x800;
            obj->unk190.unkBE[2].unk2 = D_80077B88 + D_800777F0;
            if (D_80077A44->unk40 == 0) {
                obj->unk2CC.unk24 += D_8006FE08[D_80077BEC] >> 13;
                obj->unk190.unkBE[0].unk2 += D_800777E8 >> 12;
                obj->unk190.unkBE[1].unk2 -= D_80077BC8;
            } else {
                for (i = 0, pt = obj->unk334; i < obj->unk30C[5]; i++, pt++) {
                    if (pt->unk0 == 8 || pt->unk0 == 9) {
                        if (obj->unk190.unkB8 == 3) {
                            if (D_800779FC < 0xC9) {
                                D_800779FC = 0xC8;
                                D_800779F4 = 2;
                            }
                            if (D_80077A00 < 0xC9) {
                                D_80077A00 = 0xC8;
                                D_800779F8 = 2;
                            }
                        }
                        switch (func_8001F7B4() & 3) {
                        case 0:
                            j = 0x82;
                            break;
                        case 1:
                            j = 0x83;
                            break;
                        case 2:
                            j = 0x84;
                            break;
                        default:
                            j = 0x85;
                            break;
                        }
                        func_8004F5F4(j, 0x3FFF, 0x40, 1);
                        part = func_80027AD8(0);
                        if (part != NULL) {
                            func_800278E0(part->sprite, 0x35);
                            part->unkC.c.r = 0x40;
                            part->unkC.c.g = 0x40;
                            part->unkC.c.b = 0x40;
                            part->unk38 = 0x400;
                            part->unk28 = -D_80077824 << 10;
                            part->unk20 = D_80077B88 << 9;
                            part->sprite->unk4 = 0xB3;
                            part->unk14 = pt->unk4[0];
                            part->unk18 = pt->unk4[1] - 0xA000;
                            part->unk1C = pt->unk4[2];
                        }
                    }
                }
            }
            if (D_800779B8 <= 0) {
                if (D_80077A44->unk40 == 1) {
                    obj->unk190.unkBE[2].unk2 = 0;
                    D_80077824 = D_80077A44->unk28;
                    D_80077B88 = 0;
                    D_80077BC8 = 0;
                    D_800777F0 = 0;
                    D_8007BF40[0] += (D_8007D410[0] - D_8007BF40[0]) >> 4;
                    D_8007BF40[2] += (D_8007D410[2] - D_8007BF40[2]) >> 4;
                    if (ABS(D_8007D410[0] - D_8007BF40[0]) < 0x40) {
                        if (ABS(D_8007D410[2] - D_8007BF40[2]) < 0x40) {
                            if (!(obj->unk190.unkB8 >= 0xE &&
                                  obj->unk190.unkB8 <= 0xF)) {
                                ENTITY_SET_UNKB8(obj, 0xF);
                            }
                            if ((obj->unk1C & 0x80) &&
                                obj->unk190.unkB8 == 0xF) {
                                func_8004F5F4(0x87, 0x3FFF, 0x40, 1);
                            }
                            if (D_80077A44->unk40 == 1 &&
                                obj->unk190.unkB8 == 0xF &&
                                (obj->unk24 >> 8) == 0xF) {
                                pos[0] = ent->unk18.t[0];
                                pos[1] = ent->unk18.t[1];
                                pos[2] = ent->unk18.t[2];
                                for (i = 0; i < 12; i++) {
                                    vel[0] = func_8001F820(-15, 15) << 12;
                                    vel[1] = func_8001F820(-0x42, 0) << 12;
                                    vel[2] = func_8001F820(-15, 15) << 12;
                                    part = func_80027B64(0x11, pos, vel, 0);
                                    if (part != NULL) {
                                        part->unkC.c.g = 0x46;
                                        part->unk30 = 0x3000;
                                        part->unkC.c.r = 0;
                                        part->unkC.c.b = 0;
                                        part->sprite->unk4 = 25;
                                    }
                                }
                            }
                            if (D_800779B8 < -0x1450 &&
                                D_8007B350.vars.unk110 == 0) {
                                D_8007B350.vars.unk110 = 1;
                                D_8007B350.vars.unk48 = 0;
                            }
                        }
                    }
                } else {
                    obj->unk190.unk0 &= ~0x40;
                    D_80077BDC -= D_800778B8 >> 3;
                    D_8007BF40[0] += (D_8007B2D0[0] - D_8007BF40[0]) >> 4;
                    D_8007BF40[2] += (D_8007B2D0[2] - D_8007BF40[2]) >> 4;
                    if (D_80077BDC < -0xDAC) {
                        func_8003C104(ent);
                    }
                    if (ABS(D_8007B2D0[2] - D_8007BF40[2]) < 0x10 ||
                        D_800779B8 < -0x141E) {
                        if (D_8007B350.vars.unk110 == 0) {
                            D_8007B350.vars.unk110 = 1;
                            D_8007B350.vars.unk48 = 0;
                        }
                    }
                }
            } else {
                D_8007BF40[0] += (D_80077AA4 * D_80077824) >> 12;
                D_8007BF40[2] += (D_80077A9C * D_80077824) >> 12;
            }
            if (D_8007BF40[0] > 0x7FFF) {
                func_8003C1E4(-0x8000);
            } else if (D_8007BF40[0] < 0) {
                func_8003C1E4(0x8000);
            }
            if (D_8007BF40[2] > 0x7FFF) {
                func_8003C2B4(-0x8000);
            } else if (D_8007BF40[2] < 0) {
                func_8003C2B4(0x8000);
            }
            if (D_80077A38 == 3 && D_80077B90 == 3 && D_80077A94 == 0) {
                if (D_80077BE8 == 0) {
                    D_80077BE8 = 60;
                } else if (D_80077BE8 == 2) {
                    D_8007B350.vars.unkC--;
                    if (D_80077A44 == &D_8006F9A4) {
                        ENTITY_SET_UNKB8(obj, 7);
                    }
                    D_80077A94 = 1;
                    D_80077984 = 220;
                    D_8007796C = 0x400;
                    func_8003C174(ent, -1, 0);
                    func_8003C174(ent, -1, 2);
                    func_8003C174(ent, -1, 3);
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    func_8003DB94(ent, pos);
                    D_80077828 = 10;
                    if (D_80077A44 == &D_8006F8B4) {
                        func_8004F5F4(0x5B, 0x3FFF, 0x40, 1);
                    }
                }
            }
            if (D_80077BE8 >= 2) {
                D_80077BE8--;
            }
            {
                s32 spin = (D_80077B88 + D_800777F0) >> 5;

                D_8007B350.vars.unk334[1].unk1C += spin;
                D_8007B350.vars.unk334[1].unk20 = D_80077A44->unkC;
                D_8007B350.vars.unk334[0].unk1C += spin;
                D_8007B350.vars.unk334[0].unk20 = D_80077A44->unkC;
            }
        }
        if (D_80077828 != 0) {
            D_80077828--;
            D_8007BF40[1] = 0x40 - (func_8001F7B4() & 0x7F);
            obj->unk2CC.unk24 += D_8007BF40[1] << 10;
            D_8007B350.vars.unk334[0].unk20 += D_8007BF40[1] >> 5;
        } else {
            D_8007BF40[1] = 0;
        }
        if (D_80077A44->unk40 == 0) {
            if ((D_800778D8 != mode && D_800779BC != 0) ||
                (obj->unk1C & 0x80)) {
                ENTITY_SET_UNKB8(
                    obj, D_80077A44->unk88[obj->unk190.unkB8 * 8 + mode]);
            }
        } else {
            if (obj->unk190.unkB8 == 6 || obj->unk190.unkB8 == 11) {
                if (D_80077BB8 == 0) {
                    func_8004F5F4(
                        (func_8001F7B4() & 1) ? 0x78 : 0x77, 0x3FFF, 0x40, 1);
                    D_80077BB8 = 1;
                }
            } else {
                D_80077BB8 = 0;
            }
            if ((obj->unk1C & 0x80) &&
                (obj->unk190.unkB8 != 0x17 || obj->unk190.unk32 > 0)) {
                if (obj->unk190.unkB8 == 0x10) {
                    ENTITY_SET_UNKB8(obj, 0x14);
                    func_8004F5F4(
                        (func_8001F7B4() & 1) ? 0x5C : 0x5D, 0x3FFF, 0x40, 1);
                }
                if (obj->unk190.unkB8 == 0x16) {
                    func_8004F5F4(0x85, 0x3FFF, 0x40, 1);
                }
                ENTITY_SET_UNKB8(
                    obj, D_80077A44->unk88[obj->unk190.unkB8 * 8 + mode]);
            }
        }
        D_800778D8 = mode;
        D_80077808 = (D_80077808 - ((D_80077B88 + D_800777F0) >> 4)) & 0xFFF;
        D_80077AA4 = D_8006FE08_HI(D_80077808);
        D_80077A9C = D_8006FE08_HI((D_80077808 + 0x400) & 0xFFF);
        if (ABS(D_800777F0) > 0x10) {
            D_800777F0 -= D_800777F0 >> 3;
        } else {
            D_800777F0 = 0;
        }
        D_8007C1F0.t[0] = D_80077C08[0];
        D_8007C1F0.t[1] = D_80077C08[1];
        D_8007C1F0.t[2] = D_80077C08[2];
        {
            s32 sc = D_8006FE08[-D_80077808 & 0xFFF];
            s32 c;
            s32 sn;

            D_8007C1F0.m[1][0] = 0;
            D_8007C1F0.m[0][1] = 0;
            D_8007C1F0.m[1][1] = 0x1000;
            D_8007C1F0.m[2][1] = 0;
            D_8007C1F0.m[1][2] = 0;
            c = (sc << 16) >> 16;
            sn = sc >> 16;
            D_8007C1F0.m[0][0] = c;
            D_8007C1F0.m[2][0] = -sn;
            D_8007C1F0.m[0][2] = sn;
            D_8007C1F0.m[2][2] = c;
        }
        gte_SetRotMatrix(&D_8007C1F0);
        gte_SetTransMatrix(&D_8007C1F0);
        func_8003EBBC();
        if (D_80077A44->unk20 == 1) {
            func_8003C460();
        }
        if (D_80077A44->unk10 == 1) {
            func_8003C860();
        }
        D_80077A28 += D_80077824;
        if (D_80077A44->unk90 == 1) {
            func_8003D864();
        } else if (D_80077A44->unk40 == 1) {
            func_8003CD38();
        }
        for (j = 0, slot = D_8007BD18; j < 2; j++, slot++) {
            for (i = 0; i < 20; i++) {
                part = slot->unkC4[i];
                if (part != NULL && (part->sprite->unk0 >> 8) ==
                                        part->sprite->unk18->unk4 - 1) {
                    func_80027C48(part);
                    slot->unkC4[i] = NULL;
                }
            }
        }
        if (D_80077A44->unk40 == 0 &&
            (D_80077A60 != 0 || (D_800778BC == -1 && --D_80077990 < 0))) {
            if (D_800778BC == -1) {
                D_80077990 = 10;
                if (D_80077A44 == &D_8006FB84 && D_80077824 == D_800778B8 &&
                    D_8007B350.vars.unk310 < 2 &&
                    (func_8001F7B4() & 0xFFF) >= 0xF3D) {
                    D_800778BC = 1;
                } else if ((func_8001F7B4() & 0xFFF) >= 0xF3D &&
                           D_8007B350.vars.unk310 < 2 && D_800777FC < 3) {
                    D_800778BC = 1;
                } else if (D_8007B350.vars.unk30C < 2) {
                    D_800778BC = 0;
                }
                if (D_800778BC != -1) {
                    func_8003D398();
                }
            } else {
                func_8003D398();
            }
        }
        if (D_80077888 != 0) {
            D_80077888++;
            if (D_80077888 == 10) {
                D_80077888 = 0;
            }
        }
        D_80077B24 = 0;
    } else {
        obj->unk2CC.unk20 = D_80077C08[0] << 12;
        obj->unk2CC.unk24 = ((D_80077C08[1] - 0x46) << 12) + D_800777E8;
        obj->unk2CC.unk28 = (D_80077C08[2] + D_80077BDC) << 12;
        obj->unk190.unkBE[0].unk2 = D_800777E8 >> 13;
        obj->unk190.unkBE[1].unk2 = 0x800;
        if (D_80077A44->unk40 == 0) {
            obj->unk2CC.unk24 -= D_8006FE08[D_80077BEC] >> 13;
            obj->unk190.unkBE[1].unk2 -= D_80077BC8;
            if (D_80077A94 != 0) {
                obj->unk4.half[0] |= 4;
            }
            if (D_80077B90 == 3) {
                func_8003C174(ent, -1, 0x15);
            }
            if (D_80077A38 == 3) {
                func_8003C174(ent, -1, 0x14);
            }
            if (D_80077BE8 != 0) {
                func_8003C174(ent, -1, 0x13);
            }
        }
    }
    D_800779BC = 0;
}
