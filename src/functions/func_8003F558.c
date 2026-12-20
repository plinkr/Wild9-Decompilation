// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "gte.h"
#include "rng.h"
#include "sprite.h"
#include "particle.h"
#include "actor.h"
#include "entity_event.h"
#include "script_native.h"
#include "script.h"

void func_8003F558(ScriptCtx* ctx) {
    s32 pos[4];
    s32 vel[4];
    Entity* ent;
    EntityData* obj;
    Particle* part;
    EntityPoint* pt;
    D_8007BD18_Slot* slot;
    s32 mode;
    // i and j each hold several values: the sound id never crosses a call,
    // yet the ROM keeps it in j's $s2.
    s32 i;
    s32 j;
    u16 base;

    ent = ctx->unk44;
    obj = ent->data;
    if (obj->classId == ACTOR_CLASS_WEX) {
        if (obj->props.hitPoints >= 1000) {
            obj->props.hitPoints = 999;
        }
        if (D_80077A44->unk40 == 0 && D_80077A44 != &D_8006F8B4) {
            obj->props.hitPoints = 999 - (D_80077A38 + D_80077B90) * 166;
        }
        func_800538C8(
            D_8007D3C0, D_8007B350.vars.unkC - (D_8007B350.vars.unkC != 0), 5);
        func_800539C0(&D_8007F618, obj->props.hitPoints);
        if (D_80077924 > 0 && D_8007B350.vars.unk30 == 0) {
            D_80077924++;
            if (D_80077924 >= 51) {
                if (D_80077C00 != NULL) {
                    obj = D_80077C00->data;
                    obj->flags.half[0] |= ENTITY_REMOVE;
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
                EntityApplyDamage(obj, -3);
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
        if (obj->props.hitPoints <= 0 && D_80077A44 == &D_8006F8B4) {
            D_80077B74 = 0;
            D_80077A38 = 3;
            D_80077B90 = 3;
        }
        if (D_80077A94 != 0) {
            EntityApplyDamage(obj, -obj->props.hitPoints);
            D_80077B88 = 0;
            D_80077BC8 = 0;
            D_800777F0 = 0;
            obj->props.rot[2].angle = 0;
            if (D_80077BE8 == 0) {
                obj->props.rot[1].angle +=
                    (0x800 - obj->props.rot[1].angle) >> 3;
                D_8007BF40[0] += (D_8007D420[0] - D_8007BF40[0]) >> 2;
                D_8007BF40[2] += (D_8007D420[2] - D_8007BF40[2]) >> 2;
                pos[0] = ent->matrix.t[0];
                pos[1] = ent->matrix.t[1] - 0xA000;
                D_80077A94++;
                pos[2] = ent->matrix.t[2] - 0x47000;
                vel[0] = RngRange(-2, 2) << 12;
                vel[1] = RngRange(-1, -4) << 12;
                vel[2] = RngRange(-1, -4) << 12;
                part = ParticleSpawn(7, pos, vel, 0);
                if (part != NULL) {
                    part->color.c.r = 0x30;
                    part->color.c.g = 0x30;
                    part->color.c.b = 0x30;
                    part->scaleStep = -2;
                    part->sprite->scale = RngRange(20, 25);
                }
                if (obj->props.rot[0].angle < 0x3FC) {
                    if (obj->props.rot[0].angle < 0x2BC) {
                        pos[0] = 0;
                        pos[1] = 0xA0000;
                        pos[2] = 0;
                        func_8003DB94(ent, pos);
                        D_80077828 = 10;
                    }
                    obj->pathState.y += (D_8007BCB0[1] - obj->pathState.y) >> 2;
                    obj->pathState.z += (D_8007BCB0[2] - obj->pathState.z) >> 2;
                    obj->props.rot[0].angle +=
                        (0x400 - obj->props.rot[0].angle) >> 2;
                } else {
                    if (obj->props.unkB8 == 0) {
                        ENTITY_SET_UNKB8(obj, 11);
                    }
                    if (D_80077A94 >= 0x4C) {
                        if (D_80077A94 == 0x4C) {
                            func_8004F5F4(0x53, 0x3FFF, 0x40, 1);
                        }
                        if (obj->pathState.y < 0x12C000) {
                            obj->pathState.y +=
                                ((obj->props.rot[0].angle - 0x400) >> 4) << 12;
                            obj->props.rot[0].angle +=
                                (0x800 - obj->props.rot[0].angle) >> 6;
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

                obj->pathState.y = y;
                if (D_80077A44 == &D_8006FB84) {
                    obj->pathState.y = y - 0x3C000;
                    if (D_80077824 > 0x40) {
                        D_80077824 = 0x40;
                    }
                    D_8007796C += 0x96;
                    obj->props.rot[1].angle += 0x100;
                    obj->pathState.z += D_80077824 << 12;
                } else if (D_80077A44 == &D_8006F8B4) {
                    obj->pathState.y = y - 0x6E000;
                    if (D_80077824 >= 0x10) {
                        D_80077824 = 0xF;
                    }
                    obj->props.rot[1].angle += 0xD;
                    obj->props.rot[0].angle += 0x1D;
                    obj->pathState.z += D_80077824 << 12;
                } else {
                    obj->pathState.y =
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
                        pos[0] = obj->pathState.x;
                        pos[1] = obj->pathState.y + 0x64000;
                        pos[2] = obj->pathState.z;
                        part = ParticleSpawn(9, pos, vel, 5);
                        if (part != NULL) {
                            part->update = func_8003D634;
                            part->color.c.r = 0x54;
                            part->color.c.g = 0x54;
                            part->color.c.b = 0x94;
                            part->color.c.step[0] = -4;
                            part->color.c.step[1] = -4;
                            part->color.c.step[2] = -10;
                            part->rotX = 0x400;
                            part->scaleStep = 2;
                            part->rotY = -(s16)D_80077808;
                            part->sprite->scale = 25;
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
                    if (D_80077984 < 30 && obj->props.unkB8 != 0) {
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
            if (obj->props.hitPoints == 0 && D_80077A44->unk40 == 1) {
                if (((obj->animFlags & 0x80) && obj->props.unkB8 == 0x13) ||
                    obj->props.unkB8 == 3) {
                    ENTITY_SET_UNKB8(obj, 0x16);
                    func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                } else if (obj->props.unkB8 == 0x17 && D_80077BE8 == 0) {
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
                if ((obj->props.unkB8 >= 0x11 && obj->props.unkB8 <= 0x13) ||
                    obj->props.hitPoints <= 0) {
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
                        if (obj->props.unkB8 == 0x11) {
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
                                    WeaponFire(ctx);
                                    if (D_80077760 != NULL) {
                                        EntityData* other = D_80077760->data;
                                        other->unk160[0] = i;
                                        if (other->classId == 0x11 &&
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
                            switch (obj->props.unkB8) {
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
                            obj->props.unkB8 == 7 || obj->props.unkB8 == 12) {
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
                        base = obj->props.unkB8;
                        if (!(base >= 0x11 && base <= 0x12) &&
                            obj->props.hitPoints != 0 &&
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
                        VectorRotateY(pos, -D_80077BC8);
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
                        VectorRotateY(pos, -D_80077BC8);
                        func_8003DE34(ent, pos, 0, -1);
                    }
                }
            } else if (D_80077A44->unk40 == 1) {
                D_80077B88 = 0;
                D_80077964--;
                if (obj->props.unkB8 == 0x11) {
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
            obj->pathState.x = D_80077C08[0] << 12;
            obj->pathState.y =
                ((D_80077C08[1] - 0xA0 + D_80077A44->unk34) << 12) - D_800777E8;
            obj->pathState.z = (D_80077C08[2] + D_80077BDC) << 12;
            D_80077BEC = (D_80077BEC + 0x80) & 0xFFF;
            obj->props.rot[0].angle = D_80077A44->unk38;
            obj->props.rot[1].angle = 0x800;
            obj->props.rot[2].angle = D_80077B88 + D_800777F0;
            if (D_80077A44->unk40 == 0) {
                obj->pathState.y += D_8006FE08[D_80077BEC] >> 13;
                obj->props.rot[0].angle += D_800777E8 >> 12;
                obj->props.rot[1].angle -= D_80077BC8;
            } else {
                for (i = 0, pt = obj->points; i < obj->boxCounts[5]; i++,
                    pt++) {
                    if (pt->id == 8 || pt->id == 9) {
                        if (obj->props.unkB8 == 3) {
                            if (D_800779FC < 0xC9) {
                                D_800779FC = 0xC8;
                                D_800779F4 = 2;
                            }
                            if (D_80077A00 < 0xC9) {
                                D_80077A00 = 0xC8;
                                D_800779F8 = 2;
                            }
                        }
                        switch (RngNext() & 3) {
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
                        part = ParticleCreate(0);
                        if (part != NULL) {
                            SpriteInit(part->sprite, 0x35);
                            part->color.c.r = 0x40;
                            part->color.c.g = 0x40;
                            part->color.c.b = 0x40;
                            part->rotX = 0x400;
                            part->velZ = -D_80077824 << 10;
                            part->velX = D_80077B88 << 9;
                            part->sprite->scale = 0xB3;
                            part->x = pt->pos[0];
                            part->y = pt->pos[1] - 0xA000;
                            part->z = pt->pos[2];
                        }
                    }
                }
            }
            if (D_800779B8 <= 0) {
                if (D_80077A44->unk40 == 1) {
                    obj->props.rot[2].angle = 0;
                    D_80077824 = D_80077A44->unk28;
                    D_80077B88 = 0;
                    D_80077BC8 = 0;
                    D_800777F0 = 0;
                    D_8007BF40[0] += (D_8007D410[0] - D_8007BF40[0]) >> 4;
                    D_8007BF40[2] += (D_8007D410[2] - D_8007BF40[2]) >> 4;
                    if (ABS(D_8007D410[0] - D_8007BF40[0]) < 0x40) {
                        if (ABS(D_8007D410[2] - D_8007BF40[2]) < 0x40) {
                            if (!(obj->props.unkB8 >= 0xE &&
                                  obj->props.unkB8 <= 0xF)) {
                                ENTITY_SET_UNKB8(obj, 0xF);
                            }
                            if ((obj->animFlags & 0x80) &&
                                obj->props.unkB8 == 0xF) {
                                func_8004F5F4(0x87, 0x3FFF, 0x40, 1);
                            }
                            if (D_80077A44->unk40 == 1 &&
                                obj->props.unkB8 == 0xF &&
                                (obj->animTime >> 8) == 0xF) {
                                pos[0] = ent->matrix.t[0];
                                pos[1] = ent->matrix.t[1];
                                pos[2] = ent->matrix.t[2];
                                for (i = 0; i < 12; i++) {
                                    vel[0] = RngRange(-15, 15) << 12;
                                    vel[1] = RngRange(-0x42, 0) << 12;
                                    vel[2] = RngRange(-15, 15) << 12;
                                    part = ParticleSpawn(0x11, pos, vel, 0);
                                    if (part != NULL) {
                                        part->color.c.g = 0x46;
                                        part->accelY = 0x3000;
                                        part->color.c.r = 0;
                                        part->color.c.b = 0;
                                        part->sprite->scale = 25;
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
                    obj->props.flags &= ~0x40;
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

                D_8007B350.vars.bgLayers[1].originX += spin;
                D_8007B350.vars.bgLayers[1].originY = D_80077A44->unkC;
                D_8007B350.vars.bgLayers[0].originX += spin;
                D_8007B350.vars.bgLayers[0].originY = D_80077A44->unkC;
            }
        }
        if (D_80077828 != 0) {
            D_80077828--;
            D_8007BF40[1] = 0x40 - (RngNext() & 0x7F);
            obj->pathState.y += D_8007BF40[1] << 10;
            D_8007B350.vars.bgLayers[0].originY += D_8007BF40[1] >> 5;
        } else {
            D_8007BF40[1] = 0;
        }
        if (D_80077A44->unk40 == 0) {
            if ((D_800778D8 != mode && D_800779BC != 0) ||
                (obj->animFlags & 0x80)) {
                ENTITY_SET_UNKB8(
                    obj, D_80077A44->unk88[obj->props.unkB8 * 8 + mode]);
            }
        } else {
            if (obj->props.unkB8 == 6 || obj->props.unkB8 == 11) {
                if (D_80077BB8 == 0) {
                    func_8004F5F4(
                        (RngNext() & 1) ? 0x78 : 0x77, 0x3FFF, 0x40, 1);
                    D_80077BB8 = 1;
                }
            } else {
                D_80077BB8 = 0;
            }
            if ((obj->animFlags & 0x80) &&
                (obj->props.unkB8 != 0x17 || obj->props.hitPoints > 0)) {
                if (obj->props.unkB8 == 0x10) {
                    ENTITY_SET_UNKB8(obj, 0x14);
                    func_8004F5F4(
                        (RngNext() & 1) ? 0x5C : 0x5D, 0x3FFF, 0x40, 1);
                }
                if (obj->props.unkB8 == 0x16) {
                    func_8004F5F4(0x85, 0x3FFF, 0x40, 1);
                }
                ENTITY_SET_UNKB8(
                    obj, D_80077A44->unk88[obj->props.unkB8 * 8 + mode]);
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
                if (part != NULL && (part->sprite->framePos >> 8) ==
                                        part->sprite->sheet->frameCount - 1) {
                    ParticleFree(part);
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
                    (RngNext() & 0xFFF) >= 0xF3D) {
                    D_800778BC = 1;
                } else if ((RngNext() & 0xFFF) >= 0xF3D &&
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
        obj->pathState.x = D_80077C08[0] << 12;
        obj->pathState.y = ((D_80077C08[1] - 0x46) << 12) + D_800777E8;
        obj->pathState.z = (D_80077C08[2] + D_80077BDC) << 12;
        obj->props.rot[0].angle = D_800777E8 >> 13;
        obj->props.rot[1].angle = 0x800;
        if (D_80077A44->unk40 == 0) {
            obj->pathState.y -= D_8006FE08[D_80077BEC] >> 13;
            obj->props.rot[1].angle -= D_80077BC8;
            if (D_80077A94 != 0) {
                obj->flags.half[0] |= 4;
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
