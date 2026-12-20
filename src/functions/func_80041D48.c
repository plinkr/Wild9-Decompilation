// SPDX-License-Identifier: AGPL-3.0-or-later

#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "particle.h"
#include "actor.h"
#include "entity_event.h"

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
    Particle* fx;

    ent = ctx->unk44;
    obj = ent->data;
    other = obj->contact;
    flag = obj->contactBox->type;
    target = other->data;
    if (flag == 1 && D_80077A94 == 0 && D_80077888 == 0) {
        state = target->classId;
        D_80077888 = flag;
        dx = (obj->pathState.x - target->pathState.x) >> 12;
        dist = ABS(dx);
        if (state == 0x10) {
            if (D_80077A44->unk40 == flag) {
                if (target->props.unkB8 == 0xF) {
                    D_80077964 = 0x1E;
                    ENTITY_SET_UNKB8(obj, 0x15);
                    func_8004F5F4(0x79, 0x3FFF, 0x40, 1);
                    if (D_800779FC < 0xC9) {
                        D_800779FC = 0xC8;
                        D_800779F4 = 3;
                    }
                    if (D_80077A00 < 0xC9) {
                        D_80077A00 = 0xC8;
                        D_800779F8 = 3;
                    }
                    EntityApplyDamage(obj, -0x96);
                    if (obj->props.hitPoints == 0) {
                        ENTITY_SET_UNKB8(obj, 0x11);
                        func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                    }
                } else {
                    func_8004F5F4(0x7B, 0x3FFF, 0x40, 1);
                    func_8004F5F4(0x81, 0x3FFF, 0x40, 1);
                    obj->animFlags &= 0x7F;
                    obj->props.unkB8 = state;
                    obj->props.unkBA = state;
                    obj->props.unkBC = state;
                    obj->animTime = 0;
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
        idx = target->unk160[0];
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
                        kind2 = D_80077A0C[target->unk160[0]];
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
                EntityApplyDamage(obj, -0x96);
                D_80077964 = 0x3C;
                obj->animTime = 0;
                obj->animFlags &= 0x7F;
                obj->props.unkB8 = 0x11;
                obj->props.unkBA = 0x11;
                obj->props.unkBC = 0x11;
                if (D_800779FC < 0xC9) {
                    D_800779FC = 0xC8;
                    D_800779F4 = 3;
                }
                if (D_80077A00 < 0xC9) {
                    D_80077A00 = 0xC8;
                    D_800779F8 = 3;
                }
                func_8004F5F4(0x74, 0x3FFF, 0x40, 1);
                func_8004F5F4(RngNext() != 0 ? 0x79 : 0x7A, 0x3FFF, 0x40, 1);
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
                        (D_8007B350.vars.difficulty == DIFFICULTY_EASY
                             ? dist < 0x32
                             : dist < 0x78) &&
                        (D_80077984 == 0 || D_80077910 == target->unk160[0]) &&
                        D_800779B8 > 0) {
                        D_80077910 = target->unk160[0];
                        if (D_80077A94 == 0) {
                            D_8007B350.vars.unkC--;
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
                            ent = ActorCreate(0xE, 0);
                            obj = ent->data;
                            obj->unk160[0] = target->unk160[0];
                            obj->unk160[1] = -1;
                            obj->unk160[2] = 2;
                            obj->flags.half[0] |= 0x100;
                            obj->props.flags &= ~0x80;
                            obj->pathState.x =
                                D_8007792C[target->unk160[0]].vx << 12;
                            obj->pathState.y =
                                D_8007792C[target->unk160[0]].vy << 12;
                            obj->pathState.z =
                                D_8007792C[target->unk160[0]].vz << 12;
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
                        switch (RngNext() & 3) {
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
                    func_8004F5F4(RngNext() & 1 ? 0x38 : 0x39, 0x3FFF, 0x40, 1);
                    ENTITY_SET_UNKB8(obj, 1);
                }
            } else if (target->unk160[2] != 0 || kind != 0x100) {
                if (kind == 0x200) {
                    if (D_800779FC < 0x33) {
                        D_800779FC = 0x32;
                        D_800779F4 = 3;
                    }
                    if (D_80077A00 < 0x33) {
                        D_80077A00 = 0x32;
                        D_800779F8 = 3;
                    }
                    func_8004F5F4(RngNext() & 1 ? 0x89 : 0x8A, 0x3FFF, 0x40, 1);
                    D_80077A0C[target->unk160[0]] = 0;
                    target->flags.half[0] |= ENTITY_REMOVE;
                    pos[0] = other->matrix.t[0];
                    pos[1] = other->matrix.t[1];
                    D_800777C4--;
                    pos[2] = other->matrix.t[2];
                    for (i = 0; i < 0xC; i++) {
                        vel[0] = RngRange(-0x32, 0x32) << 12;
                        vel[1] = RngRange(-0x20, 0x20) << 12;
                        vel[2] = RngRange(-0x32, 0x32) << 12;
                        fx = ParticleSpawn(0x11, pos, vel, 0);
                        if (fx != NULL) {
                            fx->color.c.g = 0x96;
                            fx->color.c.r = 0;
                            fx->color.c.b = 0;
                            fx->accelY = 0x4000;
                            fx->sprite->scale = RngRange(2, 0x4C);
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
                        func_8004F5F4(
                            RngNext() != 0 ? 0x79 : 0x7A, 0x3FFF, 0x40, 1);
                        if (D_80077964 == 0) {
                            EntityApplyDamage(obj, -0x96);
                            D_80077964 = 0x3C;
                            ENTITY_SET_UNKB8(obj, 0x11);
                            func_8004F5F4(0x86, 0x3FFF, 0x40, 1);
                        }
                    }
                    // `i` is reused for the index: it crosses the calls in $s1.
                    i = target->unk160[0];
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
