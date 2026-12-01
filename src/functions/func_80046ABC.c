// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

#define FUNC_80046ABC_SET_ANIM(obj, anim)                                      \
    (obj)->unk248 = (anim);                                                    \
    (obj)->unk24A = (anim);                                                    \
    (obj)->unk24C = (anim);                                                    \
    (obj)->unk24 = 0;                                                          \
    (obj)->unk1C &= 0x7F

void func_80046ABC(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* obj;
    s32 dir;
    s32 delta;
    s32 sound;
    s32 index;

    ent = ctx->unk44;
    obj = ent->data;
    if (D_80077924 > 0 && D_8007B350.unk0[12] == 0) {
        D_80077924++;
        if (D_80077924 >= 21) {
            if (D_80077C00 != NULL) {
                // !FAKE: reusing obj and reloading it keeps it in $s1.
                obj = D_80077C00->data;
                obj->unk4 |= 0x10;
                obj = ent->data;
            }
            func_8004EC68();
            func_8004637C();
            D_8007B350.unk0[12] = 1;
            D_80077924 = 0;
        }
    }
    D_80077838++;
    D_80077854++;
    func_800538C8(
        D_8007D3C0, D_8007B350.unk0[3] - (D_8007B350.unk0[3] != 0), 5);
    func_800539C0(D_8007F618, obj->unk190.unk32);

    if (D_80077A2C >= 15) {
        D_80077930 = 1;
        D_8007C828.unk74 = 500;
        D_8007F630.unk74 = 500;
    } else if (
        D_80077B28 == 0 && D_8007C828.unk70 == 0 && D_8007F630.unk70 == 0 &&
        D_8007C828.unk6C == 0 && D_8007F630.unk6C == 0) {
        D_80077930 = 2;
        if (obj->unk248 == 8) {
            D_8007F630.unk74 = 1000;
            D_8007C828.unk74 = 1000;
        } else {
            D_8007C828.unk74 = 200;
            D_8007F630.unk74 = 1400;
        }
        D_80077868 = D_8007B350.unk0[9] == 0 ? 0x80 : 0x40;
    }

    if (D_8007C828.unk64 == 0) {
        switch (D_80077B28) {
        case 1:
            break;

        case 2:
            D_80077AF4++;
            if (!(D_8007C78C[0] & 0x80) || D_8007C828.unk24 < 300) {
                D_80077B28 = 0;
                if (D_8007C828.unk24 > 300) {
                    D_8007C828.unk10 = -D_8007C828.unk10 >> 2;
                    if (D_80077AF4 < 300) {
                        D_8007F630.unk6C = 100;
                        if (D_800779FC < 0x80) {
                            D_800779FC = 0x7F;
                            D_800779F4 = 1;
                        }
                        if (D_80077A00 < 0x79) {
                            D_80077A00 = 0x78;
                            D_800779F8 = 1;
                        }
                    }
                } else {
                    D_80077AF4 = 1000;
                }
                if (D_8007C828.unk7C == 1) {
                    if (D_80077AF4 < 300) {
                        D_8007F630.unk10 = 0x400;
                    }
                    FUNC_80046ABC_SET_ANIM(obj, 0x1E);
                    D_8007C828.unk7C = 0;
                } else if (D_8007C828.unk7C == 2) {
                    if (D_80077AF4 < 300) {
                        D_8007F630.unk10 = -0x400;
                    }
                    FUNC_80046ABC_SET_ANIM(obj, 0x21);
                    D_8007C828.unk7C = 0;
                }
            } else if (D_80077AF4 > 200) {
                D_80077B28 = 0;
                D_8007C828.unk10 = -D_8007C828.unk10 >> 2;
                if (D_8007C828.unk7C == 1) {
                    FUNC_80046ABC_SET_ANIM(obj, 0x1E);
                    D_8007C828.unk7C = 0;
                }
                if (D_8007C828.unk7C == 2) {
                    FUNC_80046ABC_SET_ANIM(obj, 0x21);
                    D_8007C828.unk7C = 0;
                }
            } else if (obj->unk248 == 0x23) {
                FUNC_80046ABC_SET_ANIM(obj, 0x20);
            } else if (obj->unk248 == 0x22) {
                FUNC_80046ABC_SET_ANIM(obj, 0x1D);
            }
            break;

        case 3:
            D_80077AF4++;
            if (D_8007F630.unk24 < 300) {
                D_80077868 = D_8007B350.unk0[9] == 0 ? 0x80 : 0x40;
                D_80077B28 = 0;
                D_80077AF4 = 1000;
            } else if (D_80077AF4 >= 36) {
                D_80077868 = D_8007B350.unk0[9] == 0 ? 0x80 : 0x40;
                D_8007C828.unk6C = 100;
                D_80077B28 = 0;
                D_8007F630.unk10 = -D_8007F630.unk10 >> 2;
                if (!(D_8007C78C[0] & 0x80)) {
                    D_80077AF4 = 0;
                }
                if (D_8007F630.unk0 > D_8007C828.unk0) {
                    D_8007C828.unk10 = 0x400;
                } else {
                    D_8007C828.unk10 = -0x400;
                }
            }
            break;

        default:
            if ((D_8007C78C[0] & 0x80) && D_80077AF4 < 50) {
                if (D_8007C828.unk7C == 0) {
                    D_80077AF4 = 0;
                    if (D_8007C828.unk0 > D_8007F630.unk0) {
                        FUNC_80046ABC_SET_ANIM(obj, 0x1C);
                        D_8007C828.unk7C = 1;
                    } else {
                        FUNC_80046ABC_SET_ANIM(obj, 0x1F);
                        D_8007C828.unk7C = 2;
                    }
                }
                D_80077AF4++;
            } else if (D_8007C828.unk7C == 1) {
                FUNC_80046ABC_SET_ANIM(obj, 0x1E);
                D_8007C828.unk7C = 0;
            } else if (D_8007C828.unk7C == 2) {
                FUNC_80046ABC_SET_ANIM(obj, 0x21);
                D_8007C828.unk7C = 0;
            } else if (obj->unk248 == 0x24 || obj->unk248 == 0x13) {
                FUNC_80046ABC_SET_ANIM(obj, 0);
            }
            if (!(D_8007C78C[0] & 0x80)) {
                D_80077AF4 = 0;
            }
            break;
        }
    }

    if (obj->unk190.unk32 >= 1000) {
        obj->unk190.unk32 = 999;
    }

    if (D_80077B28 == 1 || D_80077B28 == 2) {
        if (D_8007F630.unk78 & 2) {
            D_8007C828.unk0 = D_8007F630.unk0 - D_80080F08[0];
            D_8007C828.unk4 = D_8007F630.unk4 - D_80080F08[1];
            D_8007C828.unk8 = D_8007F630.unk8 - D_80080F08[2];
        } else {
            D_8007F630.unk0 = D_8007C828.unk0 + D_80080F08[0];
            D_8007F630.unk4 = D_8007C828.unk4 + D_80080F08[1];
            D_8007F630.unk8 = D_8007C828.unk8 + D_80080F08[2];
        }
        D_8007F630.unk10 = D_8007C828.unk10;
        D_8007F630.unk14 = D_8007C828.unk14;
        D_8007F630.unk18 = D_8007C828.unk18;
    } else if (D_80077B28 == 3) {
        if (D_8007C828.unk78 & 2) {
            D_8007F630.unk0 = D_8007C828.unk0 - D_80080F08[0];
            D_8007F630.unk4 = D_8007C828.unk4 - D_80080F08[1];
            D_8007F630.unk8 = D_8007C828.unk8 - D_80080F08[2];
        } else {
            D_8007C828.unk0 = D_8007F630.unk0 + D_80080F08[0];
            D_8007C828.unk4 = D_8007F630.unk4 + D_80080F08[1];
            D_8007C828.unk8 = D_8007F630.unk8 + D_80080F08[2];
        }
        D_8007C828.unk10 = D_8007F630.unk10;
        D_8007C828.unk14 = D_8007F630.unk14;
        D_8007C828.unk18 = D_8007F630.unk18;
    }

    if (D_8007C828.unk68 == 0) {
        if (D_8007C828.unk64 == 0 && obj->unk190.unk32 <= 0) {
            func_8004F5F4(0xCE, 0x3FFF, 0x40, 1);
            D_80077B28 = 0;
            D_80077AE8 = 0;
            D_8007B350.unk0[3]--;
            obj->unk190.unk0 &= ~0x40;
            D_8007C828.unk68 = 1;
            D_8007F630.unk70 = 0;
        } else {
            delta = ((s16)(obj->unk190.unk32 / 10) - D_800778D0) >> 3;
            D_800778D0 += delta;
            if (delta > 0) {
                D_800777F8 = 60;
            }
            if (D_800777F8 > 0) {
                D_800777F8--;
            }
        }
    }

    if (D_80077914 > 0) {
        D_80077914--;
    }
    if (D_80077AE8 != 0 && D_80077AE8 >= D_80077A00) {
        D_80077A00 = D_80077AE8;
        D_800779F8 = 2;
    }
    if (D_800779F4 == 0) {
        func_8001D96C(0, 0);
        D_800779FC = 0;
    } else {
        func_8001D96C(0, (u8)D_800779FC);
        D_800779F4--;
    }
    if (D_800779F8 == 0) {
        func_8001D9B8(0, 0);
        D_80077A00 = 0;
    } else {
        func_8001D9B8(0, (u8)D_80077A00);
        D_800779F8--;
    }
    D_8007B350.unk350 = (-D_8007C828.unk0 >> 5) - 30;
    D_8007B350.unk354 = (-D_8007C828.unk4 >> 5) - 20;

    if (D_8007780C == 0 || D_80077880 != D_80077834[D_80077764]->unk4) {
        D_80077880 = D_80077834[D_80077764]->unk4;
        D_8007780C = func_8004F5F4(D_80077880, D_80077790, 0x40, 1);
    } else {
        func_80050024(D_8007780C, D_80077880, D_80077790, 0x40, 0x7F);
    }

    dir = 0;
    if (D_8007C828.unk64 == 0 && D_8007C828.unk68 == 0 && D_80077A98 != 0) {
        if (obj->unk248 != 8 && obj->unk248 != 0x13) {
            if (D_8007C78C[0] & 4) {
                dir = 1;
            } else if (D_8007C78C[0] & 8) {
                dir = 2;
            }
            if (D_8007C78C[0] & 1) {
                dir = 4;
            } else if (D_8007C78C[0] & 2) {
                dir = 3;
            }
        }
        if ((D_8007C78C[0] & 0x40) &&
            ((D_80077B28 == 0 && D_8007C828.unk58 == 0 &&
              D_8007C828.unk60 == 0 && D_80077B20 < 100) ||
             (D_80077B28 == 1 && D_80077B20 < 300))) {
            dir = 5;
            D_80077B20++;
        } else {
            if (D_80077B28 == 1) {
                D_80077B28 = 0;
                D_8007F630.unk70 = 20;
                D_80077868 = D_8007B350.unk0[9] == 0 ? 0x80 : 0x40;
            }
            if (!(D_8007C78C[0] & 0x40)) {
                D_80077B20 = 0;
            } else {
                D_80077B20 = 1000;
            }
        }
    }
    if (D_80077B28 == 1) {
        dir = 1;
    } else if (D_80077B28 == 3) {
        dir = 0;
        if (obj->unk248 != 0x24) {
            FUNC_80046ABC_SET_ANIM(obj, 0x24);
        }
    }

    if (D_8007F630.unk68 == 0 &&
        ((obj->unk248 == 0 && D_800778D8 != dir) || (obj->unk1C & 0x80))) {
        if (D_8007C828.unk4 > 500) {
            FUNC_80046ABC_SET_ANIM(obj, 0x11);
        } else {
            obj->unk248 = D_8006F0F4[obj->unk248 * 8 + dir];
            obj->unk24A = D_8006F0F4[obj->unk248 * 8 + dir];
            obj->unk24C = D_8006F0F4[obj->unk248 * 8 + dir];
            obj->unk1C &= 0x7F;
            obj->unk24 = 0;
            if (obj->unk248 == 0x12) {
                D_8007C828.unk64 = 0;
            } else if (obj->unk248 == 0x10) {
                func_8004F5F4(0xB1, 0x3FFF, 0x40, 1);
            }
        }
    }
    D_800778D8 = dir;

    if (obj->unk248 == 0x10 && (obj->unk24 >> 8) == (obj->unk14[1] >> 1)) {
        func_8004F5F4(0xA2, 0x3FFF, 0x40, 1);
    }

    if (D_8007C828.unk64 == 0 && D_8007C828.unk68 == 0 &&
        D_8007F630.unk68 == 0) {
        if (D_80077790 < 0x3FFF) {
            D_80077790 += 0x100;
        } else {
            D_80077790 = 0x3FFF;
        }
        if (D_80077824 >= -0xAF) {
            D_80077824 -= 4;
        }
        if (obj->unk25E > 0) {
            obj->unk25E -= 4;
        }
    } else if (D_8007C828.unk68 == 0 && D_8007F630.unk68 == 0) {
        D_8007C828.unk10 = 0x18;
        D_8007C828.unk14 = -0x40;
    }

    D_8007BF40[0] = -((D_8007C828.unk0 >> 1) + (D_8007C828.unk0 >> 3));
    D_8007BF40[1] = -0x190 - ((D_8007C828.unk4 >> 1) + (D_8007C828.unk4 >> 3));
    if (D_80077B00 < 0) {
        D_8007BF40[2] += D_80077824;
    }
    if (D_80077768 == 1) {
        if (D_80077AE8 < 0xFE) {
            D_80077AE8 += 0x20;
        } else {
            D_80077AE8 = 0xFE;
        }
    } else {
        D_80077AE8 = 0;
    }
    if (D_80077768 == 0 && D_80077B28 == 0 && D_800779D4 == 0) {
        D_80077BEC = (D_80077BEC + 0x20) & 0xFFF;
    }

    func_8004672C(&D_8007C828, D_800779C4 == 0);

    if (D_8007C828.unk78 & 2) {
        if ((D_8007F630.unk44 == 0 || D_80077768 == 0) &&
            D_8007F630.unk68 == 0) {
            if (D_8007C828.unk24 > 300) {
                if (D_80077B28 == 0 || D_80077B28 == 3) {
                    if (D_8007C828.unk6C > 0 || D_8007C828.unk48 >= 25) {
                        if (D_8007C828.unk6C > 0) {
                            func_8002A0A8(obj, -150);
                            func_80045A68(ent, &D_8007C828);
                            func_8004F5F4(0xB9, 0x3FFF, 0x40, 1);
                            func_8004F5F4(0xBA, 0x3FFF, 0x40, 1);
                            func_8004F5F4(0xC1, 0x3FFF, 0x40, 1);
                            func_8004F5F4(0xC2, 0x3FFF, 0x40, 1);
                            func_8004F5F4(0xC0, 0x3FFF, 0x40, 1);
                            func_8004F5F4(0xAC, 0x3FFF, 0x40, 1);
                        }
                        if (D_80077B28 == 3) {
                            D_80077B28 = 0;
                            D_80077AF4 = 1000;
                        }
                        D_8007C828.unk6C = 0;
                        D_8007C828.unk48 = 0;
                        D_8007C828.unk70 = 20;
                        if (D_8007C828.unk0 > 0) {
                            D_8007C828.unk50 = 2;
                            D_8007C828.unk60 = -0x100;
                        } else {
                            D_8007C828.unk50 = 2;
                            D_8007C828.unk60 = 0x100;
                        }
                    } else {
                        if (D_80077B28 == 3 && D_8007C828.unk68 == 0) {
                            func_8002A0A8(obj, -5);
                            if (!(D_80077838 & 7)) {
                                func_80045A68(ent, &D_8007C828);
                            }
                            if (D_80077A00 < 201) {
                                D_80077A00 = 200;
                                D_800779F8 = 3;
                            }
                        }
                        if (D_8007C828.unk44 == 0) {
                            D_8007C828.unk44 =
                                func_8004F5F4(0x8B, 0x3FFF, 0x40, 1);
                            if (D_80077A00 < 201) {
                                D_80077A00 = 200;
                                D_800779F8 = 3;
                            }
                        } else {
                            D_8007C828.unk48++;
                            func_80050024(
                                D_8007C828.unk44, 0x8B, 0x1FFF, 0x40, 0x7F);
                        }
                        if (D_80077768 == 1 && obj->unk248 < 0x1A) {
                            if (D_8007C828.unk0 > 0) {
                                FUNC_80046ABC_SET_ANIM(obj, 0x19);
                            } else {
                                FUNC_80046ABC_SET_ANIM(obj, 0x16);
                            }
                        }
                    }
                }
            }
            if (D_80077B28 != 3) {
                if (D_8007C828.unk24 > 300) {
                    sound = 0;
                    switch (func_8001F7B4() & 3) {
                    case 0:
                        sound = 0xAD;
                        break;

                    case 1:
                        sound = 0xAE;
                        break;

                    case 2:
                        sound = 0xAF;
                        break;

                    case 3:
                        sound = 0xB0;
                        break;
                    }
                    func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                    D_8007C828.unk10 = -D_8007C828.unk0 >> 3;
                    D_8007C828.unk14 = -D_8007C828.unk4 >> 3;
                }
            }
        }
    } else if (D_8007C828.unk78 & 1) {
        if (D_80077B28 != 1) {
            if (D_80077B28 != 0) {
                D_8007F630.unk70 = 20;
                D_80077B28 = 0;
                D_80077AF4 = 1000;
            }
            if (D_8007C828.unk68 == 0 && D_8007F630.unk68 == 0) {
                func_8002A0A8(obj, -150);
            }
        } else {
            FUNC_80046ABC_SET_ANIM(obj, 9);
            D_8007F630.unk70 = 20;
            D_80077B28 = 0;
            D_8007C828.unk3C = 0;
            D_80077AF4 = 1000;
            D_80077B20 = 1000;
            D_8007C828.unk50 = 0;
            D_8007C828.unk60 = 0;
            D_8007C828.unk5C = 0;
            D_8007C828.unk4C = 0;
            D_8007C828.unk58 = 0;
            D_8007C828.unk54 = 0;
        }
    } else {
        if (obj->unk248 == 0x1A) {
            FUNC_80046ABC_SET_ANIM(obj, 0x1B);
        } else if (obj->unk248 == 0x17) {
            FUNC_80046ABC_SET_ANIM(obj, 0x18);
        }
        D_8007C828.unk44 = 0;
        D_8007C828.unk48 = 0;
    }

    if (D_8007C828.unk68 == 1 || D_8007F630.unk68 == 1) {
        if (D_80077A98 == 0) {
            D_8007C828.unk10 = 0;
            D_8007C828.unk14 = 0;
        }
        D_80077B20 = 1000;
        D_80077AF4 = 1000;
        if (D_8007F630.unk68 == 1) {
            if (D_80077BC0 == 0 && obj->unk248 != 2) {
                if (D_80077A98 == 0) {
                    if (obj->unk248 != 1) {
                        FUNC_80046ABC_SET_ANIM(obj, 1);
                    } else if (obj->unk1C & 0x80) {
                        FUNC_80046ABC_SET_ANIM(obj, 2);
                    }
                } else if (obj->unk248 != 0) {
                    FUNC_80046ABC_SET_ANIM(obj, 0);
                }
            } else if (D_80077BC0 == 2 && obj->unk248 < 0x25) {
                FUNC_80046ABC_SET_ANIM(obj, 0x25);
            } else if (obj->unk248 == 0x25 && (obj->unk1C & 0x80)) {
                obj->unk24 = 0;
                obj->unk1C &= 0x7F;
                obj->unk248 = 0x26;
                obj->unk24A = 0x26;
                obj->unk24C = 0x26;
                if (D_800779FC < 0x41) {
                    D_800779FC = 0x40;
                    D_800779F4 = 1;
                }
                if (D_80077A00 < 0x41) {
                    D_80077A00 = 0x40;
                    D_800779F8 = 1;
                }
            } else if (obj->unk248 == 0x26 && (obj->unk1C & 0x80)) {
                FUNC_80046ABC_SET_ANIM(obj, 0x27);
                if (D_8007B350.unk110 == 0) {
                    if (D_8007C828.unk68 == 1) {
                        if (D_80077924 == 0) {
                            if (D_8007B350.unk0[3] == 0) {
                                D_8007B350.unk110 = 1;
                                D_8007B350.unk0[18] = 1;
                            } else {
                                D_8007B350.unk0[12] = -1;
                                D_80077924 = 1;
                            }
                        }
                    } else {
                        D_8007B350.unk110 = 1;
                        D_8007B350.unk0[18] = 0;
                    }
                }
            }
            if (D_80077840 == 1) {
                D_8007C828.unk0 += (-0xD2 - D_8007C828.unk0) >> 5;
                D_8007C828.unk4 += (0x172 - D_8007C828.unk4) >> 5;
            }
        } else {
            if (obj->unk248 != 0x28 && obj->unk248 != 0x29) {
                FUNC_80046ABC_SET_ANIM(obj, 0x28);
            }
            D_8007C828.unk0 += -D_8007C828.unk0 >> 5;
            D_8007C828.unk4 += -D_8007C828.unk4 >> 5;
            D_8007C828.unk8 += 0x4B;
            if (D_8007C828.unk8 > 10000) {
                D_800779D4 = 1;
                D_8007C828.unk8 = 10000;
                func_8003C104(ent);
            }
        }
    }

    if (D_8007C828.unk78 & 1) {
        index = D_8007C828.unk20->unk160;
        D_800779C4 = 10;
        func_80045CF8(ent, D_80077834[index]->unk16, D_80077834[index]->unk18,
                      D_80077834[index]->unk1A);
        D_8007C828.unk20->unk16C = D_80077834[index]->unk16;
        D_8007C828.unk20->unk170 = D_80077834[index]->unk18;
        D_8007C828.unk20->unk174 = D_80077834[index]->unk1A;
    }
    if (D_800779C4 != 0) {
        D_80077A6C = func_8001F820(-15, 15);
        D_80077A70 = func_8001F820(-15, 15);
        D_800779C4--;
    } else {
        D_80077A6C = 0;
        D_80077A70 = 0;
    }

    obj->unk2CC.unk20 = ((D_80077C08 + D_8007BF40[0] + D_8007C828.unk0) << 12) +
                        (D_8006FE08[D_80077BEC] >> 12);
    // !FAKE: a struct field store lets GCC hoist the D_80077C0C load above it.
    obj->unk2CC.unk24 = ((D_80077C0A + D_8007BF40[1] + D_8007C828.unk4) << 12) +
                        (D_8006FE08[(D_80077BEC * 2) & 0xFFE] >> 11);
    obj->unk2CC.unk28 = (D_80077C0C[0] + D_8007C828.unk8) << 12;
    obj->unk250 = D_8007C828.unk54 + 0x400;
    obj->unk26C = D_8007C828.unk5C;
    D_8007D2A0[0] = (D_80077AE0 - D_8007BF40[0]) << 12;
    D_8007D2A0[1] = (D_80077AE2 - D_8007BF40[1]) << 12;
    if (D_800779D4 == 0) {
        func_80045C04(D_8007D2A0);
    }
    D_80077AE0 = D_8007BF40[0];
    D_80077AE2 = D_8007BF40[1];
    D_80077AE4 = D_8007BF40[2];

    if (D_8007C828.unk64 == 0 && D_8007C828.unk68 == 0 && D_80077A98 != 0 &&
        obj->unk248 != 8 && obj->unk248 != 0x12) {
        if (D_8007C78C[0] & 4) {
            if (D_8007C828.unk10 >= -0x7F) {
                D_8007C828.unk10 -= 8;
            }
        } else if (D_8007C78C[0] & 8) {
            if (D_8007C828.unk10 < 0x80) {
                D_8007C828.unk10 += 8;
            }
        } else if (D_8007C828.unk10 > 8) {
            D_8007C828.unk10 -= 8;
        } else if (D_8007C828.unk10 < -8) {
            D_8007C828.unk10 += 8;
        } else {
            D_8007C828.unk10 = 0;
        }
        if (D_8007C78C[0] & 1) {
            if (D_8007C828.unk14 >= -0x7F) {
                D_8007C828.unk14 -= 0x10;
            }
        } else if (D_8007C78C[0] & 2) {
            if (D_8007C828.unk14 < 0x80) {
                D_8007C828.unk14 += 0x10;
            }
        } else if (D_8007C828.unk14 > 8) {
            D_8007C828.unk14 -= 8;
        } else if (D_8007C828.unk14 < -8) {
            D_8007C828.unk14 += 8;
        } else {
            D_8007C828.unk14 = 0;
        }
    } else {
        if (D_8007C828.unk10 > 0) {
            D_8007C828.unk10--;
        } else if (D_8007C828.unk10 < 0) {
            D_8007C828.unk10++;
        }
        if (D_8007C828.unk14 > 0) {
            D_8007C828.unk14--;
        } else if (D_8007C828.unk14 < 0) {
            D_8007C828.unk14++;
        }
    }
}

#undef FUNC_80046ABC_SET_ANIM
