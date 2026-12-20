// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "entity_event.h"

void func_800498C0(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* obj;
    s32 dir;
    s32 moved;
    s32 sound;
    // One local for three values: dying in 4 places, it gets the ROM's $a0.
    s32 value;
    s32 x;
    s32 y;

    ent = ctx->unk44;
    obj = ent->data;
    func_800538C8(D_8007AFA8, D_80077A98 - 1, 5);
    func_800539C0(&D_8007BF50, obj->props.hitPoints);
    if (obj->props.hitPoints >= 1000) {
        obj->props.hitPoints = 999;
    }

    if (D_8007F630.unk68 == 0) {
        if (D_80077A44 == &D_8007B0A8 && D_8007F630.unk7C == 2) {
            if (D_80077AC8 == 0) {
                D_80077AC8 = func_8004F5F4(0xCF, 0x3FFF, 0x40, 1);
            } else {
                func_80050024(D_80077AC8, 0xCF, 0x3FFF, 0x40, 0x7F);
            }
        } else {
            D_80077AC8 = 0;
        }
        if (D_8007F630.unk64 == 0 && obj->props.hitPoints <= 0) {
            if (D_8007F630.unk68 == 0) {
                func_8004F5F4(0x9D, 0x3FFF, 0x40, 1);
            }
            D_8007F630.unk68 = 1;
            D_80077B28 = 0;
            D_80077AE8 = 0;
            obj->props.flags &= ~0x40;
            D_8007C828.unk70 = 0;
        } else {
            value = ((s16)(obj->props.hitPoints / 10) - D_800779D0) >> 3;
            D_800779D0 += value;
            if (value > 0) {
                D_80077914 = 60;
            }
        }
    }
    moved = 0;
    dir = 0;
    if (D_8007F630.unk8 > 0) {
        D_8007F630.unk64 = 0;
    }

    if (D_8007F630.unk64 == 0 && D_80077B28 == 0 && D_80077868 > 0) {
        if (D_8007F630.unk7C == 1) {
            ENTITY_SET_UNKB8(obj, 0x1B);
            D_8007F630.unk7C = 0;
        } else if (D_8007F630.unk7C == 2) {
            ENTITY_SET_UNKB8(obj, 0x18);
            D_8007F630.unk7C = 0;
        }
    }

    if (D_8007F630.unk68 == 1 || D_8007C828.unk68 == 1) {
        D_8007F630.unk10 = 0;
        D_8007F630.unk14 = 0;
        if (D_8007C828.unk68 == 1) {
            if (D_80077840 == 1) {
                if (obj->props.unkB8 != 1 && obj->props.unkB8 != 2) {
                    ENTITY_SET_UNKB8(obj, 1);
                    func_8004F5F4(0xBB, 0x3FFF, 0x40, 1);
                }
                D_8007F630.unk0 += (-0xBE - D_8007F630.unk0) >> 5;
                D_8007F630.unk4 += (0x172 - D_8007F630.unk4) >> 5;
                if (D_80077BC0 == 2 && D_8007B350.vars.unk110 == 0 &&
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
        } else {
            D_8007F630.unk0 += -D_8007F630.unk0 >> 5;
            D_8007F630.unk4 += -D_8007F630.unk4 >> 5;
            D_8007F630.unk8 += 150;
            if (D_8007F630.unk8 > 10000) {
                if (D_80077A98 > 0) {
                    value = (D_80077A44 == &D_8007B0A8 ? 5 : 3) - D_80077A98;
                    switch (value) {
                    case 0:
                        sound = 0xC8;
                        break;

                    case 1:
                        sound = 0xC9;
                        break;

                    case 2:
                        sound = 0xCA;
                        break;

                    case 3:
                        sound = 0x5C;
                        break;

                    default:
                        sound = 0x5D;
                        break;
                    }
                    func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                    D_80077A98--;
                }
                if (D_80077A98 != 0) {
                    func_8003C104(ent);
                    obj->props.rot[0].angle = 0x300;
                    obj->props.unk45 = 0;
                    obj->props.hitPoints = 999;
                    obj->props.flags |= 0x40;
                    D_80077944 = 0;
                    D_80077868 = D_8007B350.vars.difficulty == DIFFICULTY_EASY
                                     ? 0x80
                                     : 0x40;
                    D_80077804 = -1;
                    func_800460F4(&D_8007F630);
                    D_8007F630.unk34 = 1;
                    D_8007F630.unk8 = -1500;
                } else {
                    if (D_800779D4 == 0) {
                        obj->props.flags &= ~0x40;
                        func_8003C104(ent);
                        if (D_80077A44 == &D_8007AFB8) {
                            func_8003C174(D_8007776C, 0xD, -1);
                        } else {
                            func_8003C174(D_8007776C, 3, -1);
                        }
                        ENTITY_SET_UNKB8(obj, 1);
                        func_8004F5F4(0xBB, 0x3FFF, 0x40, 1);
                    }
                    D_800779D4 = 1;
                    D_8007F630.unk8 = 10000;
                }
            }
        }
    }

    if (D_80077B28 == 1 || D_80077B28 == 2) {
        if (obj->props.unkB8 != 0x15) {
            ENTITY_SET_UNKB8(obj, 0x15);
        }
    } else if (obj->props.unkB8 == 0x15) {
        ENTITY_SET_UNKB8(obj, 0);
    }

    func_8004672C(&D_8007F630, 1);

    if (D_8007F630.unk64 == 0 && D_8007F630.unk68 == 0) {
        if (D_8007F630.unk78 & 2) {
            if ((D_8007C828.unk44 == 0 || D_80077768 == 0) &&
                D_8007C828.unk68 == 0 && D_8007F630.unk24 > 300) {
                if (D_8007F630.unk6C > 0 || D_8007F630.unk48 >= 25) {
                    if (D_8007F630.unk6C > 0) {
                        EntityApplyDamage(obj, -150);
                        func_80045A68(ent, &D_8007F630);
                        switch (RngNext() & 3) {
                        case 1:
                            sound = 0x9A;
                            break;

                        case 2:
                            sound = 0x9B;
                            break;

                        case 0:
                        default:
                            sound = 0x99;
                            break;
                        }
                        func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0xB9, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0xBA, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0xC1, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0xC2, 0x3FFF, 0x40, 1);
                        func_8004F5F4(0xC0, 0x3FFF, 0x40, 1);
                    }
                    if (D_80077B28 == 2) {
                        D_80077B28 = 0;
                        D_80077AF4 = 1000;
                    }
                    D_8007F630.unk6C = 0;
                    D_8007F630.unk48 = 0;
                    D_8007F630.unk70 = 20;
                    D_80077868 = D_8007B350.vars.difficulty == DIFFICULTY_EASY
                                     ? 0x80
                                     : 0x40;
                    if (D_8007F630.unk0 > 0) {
                        D_8007F630.unk50 = 2;
                        D_8007F630.unk60 = -0x100;
                    } else {
                        D_8007F630.unk50 = 2;
                        D_8007F630.unk60 = 0x100;
                    }
                } else {
                    if (D_80077B28 == 2) {
                        EntityApplyDamage(obj, -5);
                        if (!(D_80077838 & 7)) {
                            func_80045A68(ent, &D_8007F630);
                        }
                        if (D_80077A00 < 201) {
                            D_80077A00 = 200;
                            D_800779F8 = 3;
                        }
                    }
                    if (D_8007F630.unk44 == 0) {
                        D_8007F630.unk44 = func_8004F5F4(0x8E, 0x3FFF, 0x40, 1);
                    } else {
                        D_8007F630.unk48++;
                        func_80050024(
                            D_8007F630.unk44, 0x8E, 0x1FFF, 0x40, 0x7F);
                    }
                    if ((RngNext() & 0xFF) > 240) {
                        func_8004F5F4(0x8F, 0x3FFF, 0x40, 1);
                    }
                    if (D_80077768 == 1 && obj->props.unkB8 < 0x10) {
                        dir = 1;
                        if (D_8007F630.unk0 > 0) {
                            ENTITY_SET_UNKB8(obj, 0xF);
                        } else {
                            ENTITY_SET_UNKB8(obj, 0x12);
                        }
                    }
                    if (D_80077768 == 0 && D_80077B28 == 0 &&
                        D_8007F630.unk24 > 300) {
                        if (D_8007F630.unk0 > 0) {
                            dir = 3;
                        } else if (D_8007F630.unk0 < 0) {
                            dir = 4;
                        }
                        D_8007F630.unk10 = -D_8007F630.unk0 >> 3;
                        D_8007F630.unk14 = -D_8007F630.unk4 >> 3;
                    }
                }
            }
        } else if (D_8007F630.unk78 & 1) {
            value = D_8007F630.unk20->unk160[0];
            func_80045CF8(ent, D_80077834[value]->unk16,
                          D_80077834[value]->unk18, D_80077834[value]->unk1A);
            if (D_8007C828.unk68 == 0 && D_8007F630.unk68 == 0) {
                EntityApplyDamage(obj, -150);
            }
            if (D_80077B28 != 0) {
                if (D_80077B28 == 1) {
                    D_8007C828.unk3C = 0;
                    D_80077B20 = 1000;
                    D_8007C828.unk50 = 0;
                    D_8007C828.unk60 = 0;
                    D_8007C828.unk5C = 0;
                    D_8007C828.unk4C = 0;
                    D_8007C828.unk58 = 0;
                    D_8007C828.unk54 = 0;
                }
                D_8007F630.unk70 = 20;
                D_80077B28 = 0;
                D_80077AF4 = 1000;
            }
        } else {
            if (obj->props.unkB8 == 0x10) {
                ENTITY_SET_UNKB8(obj, 0x11);
            } else if (obj->props.unkB8 == 0x13) {
                ENTITY_SET_UNKB8(obj, 0x14);
            }
            x = -99999;
            y = 0;
            D_8007F630.unk44 = 0;
            D_8007F630.unk48 = 0;
            if (D_80077B28 != 2 && D_8007F630.unk6C == 0 && D_80077944 == 0 &&
                D_8007F630.unk58 == 0 && D_8007F630.unk60 == 0) {
                if (ABS(D_8007F630.unk8 - D_8007C828.unk8) < 20) {
                    if (D_80077AF4 != 0 && D_80077B28 == 0 &&
                        ABS(D_8007F630.unk4 - D_8007C828.unk4) < 150) {
                        if (D_8007F630.unk4 < D_8007C828.unk4) {
                            moved = 1;
                            if (D_8007F630.unk4 > 0) {
                                D_8007F630.unk14 -= 0x20;
                            }
                        } else {
                            moved = 1;
                            if (D_8007F630.unk4 < 0) {
                                D_8007F630.unk14 += 0x20;
                            }
                        }
                    } else if (
                        D_80077804 > 0 && D_80077750[D_80077804] != NULL) {
                        x = D_80077A04[D_80077804 * 4] * 4;
                        y = D_80077A04[D_80077804 * 4 + 1] * 4;
                    } else if (D_80077868 <= 0) {
                        if (D_80077B28 == 3) {
                            x = 0;
                            y = 0;
                        } else {
                            D_80077868--;
                            if (D_80077868 < -0x40) {
                                D_80077868 = D_8007B350.vars.difficulty ==
                                                     DIFFICULTY_EASY
                                                 ? 0x80
                                                 : 0x40;
                            }
                            if (ABS(D_8007F630.unk4 - D_8007C828.unk4) < 150) {
                                if (D_8007F630.unk0 > D_8007C828.unk0) {
                                    if (D_8007F630.unk7C != 1) {
                                        if (D_8007F630.unk7C == 2) {
                                            D_80077868 =
                                                D_8007B350.vars.difficulty ==
                                                        DIFFICULTY_EASY
                                                    ? 0x80
                                                    : 0x40;
                                        } else {
                                            ENTITY_SET_UNKB8(obj, 0x19);
                                            D_8007F630.unk7C = 1;
                                        }
                                    }
                                    moved = 1;
                                    if (D_8007F630.unk10 >= -0x7F) {
                                        D_8007F630.unk10 -= 8;
                                    }
                                } else {
                                    if (D_8007F630.unk7C != 2) {
                                        if (D_8007F630.unk7C == 1) {
                                            D_80077868 =
                                                D_8007B350.vars.difficulty ==
                                                        DIFFICULTY_EASY
                                                    ? 0x80
                                                    : 0x40;
                                        } else {
                                            ENTITY_SET_UNKB8(obj, 0x16);
                                            D_8007F630.unk7C = 2;
                                        }
                                    }
                                    if (D_8007F630.unk10 < 0x80) {
                                        D_8007F630.unk10 += 8;
                                    }
                                    moved = 1;
                                }
                            } else if (D_8007C828.unk4 < D_8007F630.unk4) {
                                if (D_8007F630.unk14 >= -0x7F) {
                                    D_8007F630.unk14 -= 8;
                                }
                                moved = 1;
                            } else {
                                if (D_8007F630.unk14 < 0x80) {
                                    D_8007F630.unk14 += 8;
                                }
                                moved = 1;
                            }
                        }
                    } else {
                        D_80077868--;
                        if (D_8007C828.unk0 < D_8007F630.unk0) {
                            if (D_8007C828.unk0 < 0) {
                                x = D_8007F630.unk24 >> 1;
                                y = 0;
                            } else if (D_8007C828.unk4 > 0) {
                                x = 0;
                                y = -D_8007F630.unk24 >> 1;
                            } else {
                                x = 0;
                                y = D_8007F630.unk24 >> 1;
                            }
                        } else if (D_8007C828.unk0 > 0) {
                            x = -D_8007F630.unk24 >> 1;
                            y = 0;
                        } else if (D_8007C828.unk4 > 0) {
                            x = 0;
                            y = -D_8007F630.unk24 >> 1;
                        } else {
                            x = 0;
                            y = D_8007F630.unk24 >> 1;
                        }
                    }
                } else {
                    if (!(D_80077838 & 0xFF)) {
                        D_80077B40[0] =
                            RngRange(-D_8007F630.unk24, D_8007F630.unk24) >> 1;
                        D_80077B40[1] =
                            RngRange(-D_8007F630.unk24, D_8007F630.unk24) >> 1;
                    }
                    x = D_80077B40[0];
                    y = D_80077B40[1];
                }
                if (x != -99999) {
                    if (x < D_8007F630.unk0) {
                        dir = 3;
                    } else if (D_8007F630.unk0 < x) {
                        dir = 4;
                    }
                    if (ABS(D_8007F630.unk0 - x) > 32) {
                        D_8007F630.unk10 +=
                            (((x - D_8007F630.unk0) >> 2) - D_8007F630.unk10) >>
                            3;
                    } else {
                        D_8007F630.unk0 += (x - D_8007F630.unk0) >> 3;
                        D_8007F630.unk10 = 0;
                    }
                    if (ABS(D_8007F630.unk4 - y) > 32) {
                        D_8007F630.unk14 +=
                            (((y - D_8007F630.unk4) >> 2) - D_8007F630.unk14) >>
                            3;
                        moved = 1;
                    } else {
                        D_8007F630.unk4 += (y - D_8007F630.unk4) >> 3;
                        D_8007F630.unk14 = 0;
                        moved = 1;
                    }
                }
            }
        }
    } else {
        D_8007F630.unk8 += 15;
    }

    if (moved == 0 && D_80077944 == 0) {
        if (D_8007F630.unk10 > 4) {
            D_8007F630.unk10 -= 4;
        } else if (D_8007F630.unk10 < -4) {
            D_8007F630.unk10 += 4;
        } else {
            D_8007F630.unk10 = 0;
        }
        if (D_8007F630.unk14 > 4) {
            D_8007F630.unk14 -= 4;
        } else if (D_8007F630.unk14 < -4) {
            D_8007F630.unk14 += 4;
        } else {
            D_8007F630.unk14 = 0;
        }
    }
    if (D_8007F630.unk10 == 0 && D_80077944 == 0) {
        if (D_8007C828.unk0 + 150 < D_8007F630.unk0) {
            dir = 1;
        } else if (D_8007F630.unk0 < D_8007C828.unk0 - 150) {
            dir = 2;
        }
    }
    if (obj->animFlags & 0x80) {
        obj->props.unkB8 = D_8006F394[obj->props.unkB8 * 8 + dir];
        obj->props.unkBA = D_8006F394[obj->props.unkB8 * 8 + dir];
        obj->props.unkBC = D_8006F394[obj->props.unkB8 * 8 + dir];
        obj->animFlags &= 0x7F;
        obj->animTime = 0;
    }
    D_8007791C = dir;

    if (D_800779D4 == 1 && D_80077A98 == 0) {
        obj->pathState.x =
            ((D_80077C08[0] + D_8007BF40[0] + D_8007C828.unk0) << 12) +
            (D_8006FE08[D_80077BEC] >> 12);
        obj->pathState.y =
            ((D_80077C08[1] + D_8007BF40[1] + D_8007C828.unk4) << 12) +
            (D_8006FE08[(D_80077BEC * 2) & 0xFFE] >> 11);
        obj->pathState.z = (D_80077C08[2] + D_8007C828.unk8) << 12;
        obj->props.rot[0].angle = D_8007C828.unk54 + 0x400;
        obj->props.rot[2].angle = D_8007C828.unk5C;
        func_8003C104(ent);
        if (D_80077A44 == &D_8007AFB8) {
            func_8003C174(D_8007776C, 0xD, -1);
        } else {
            func_8003C174(D_8007776C, 3, -1);
        }
    } else {
        obj->pathState.x =
            ((D_80077C08[0] + D_8007BF40[0] + D_8007F630.unk0) << 12) -
            (D_8006FE08[D_80077BEC] >> 11);
        obj->pathState.y =
            ((D_80077C08[1] + D_8007BF40[1] + D_8007F630.unk4) << 12) -
            (D_8006FE08[(D_80077BEC * 2) & 0xFFE] >> 12);
        obj->pathState.z = (D_80077C08[2] + D_8007F630.unk8) << 12;
        obj->props.rot[0].angle = D_8007F630.unk54 + 0x400;
        obj->props.rot[2].angle = D_8007F630.unk5C;
    }
    D_80077944 = 0;
    D_80077768 = 0;
    D_80077804 = -1;
    if (D_8007F630.unk68 == 0 && D_8007F630.unk8 > -500) {
        func_8003C13C(ent);
        if (D_80077840 != 1) {
            if (D_80077A44 == &D_8007AFB8) {
                func_8003C174(D_8007776C, -1, 0xD);
            } else {
                func_8003C174(D_8007776C, -1, 3);
            }
        }
    }
}
