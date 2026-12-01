// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

typedef struct {
    u8 type;   /* 0x0 */
    u8 pad[3]; /* 0x1 */
    s32 x;     /* 0x4 */
    s32 y;     /* 0x8 */
    s32 z;     /* 0xC */
} func_80043764_Spot;

typedef struct {
    u8 pad0[4];
    u16 flags; /* 0x004 */
    u8 pad6[0x16];
    u8 unk1C; /* 0x01C */
    u8 pad1D[7];
    s32 unk24; /* 0x024 */
    u8 pad28[0x138];
    s32 unk160; /* 0x160 */
    u8 pad164[0x2C];
    s32 unk190; /* 0x190 */
    u8 pad194[0xB4];
    s16 unk248; /* 0x248 */
    u16 unk24A; /* 0x24A */
    u16 unk24C; /* 0x24C */
    u8 pad24E[2];
    u16 unk250; /* 0x250 */
    u8 pad252[0xC];
    s16 unk25E; /* 0x25E */
    u8 pad260[0xC];
    s16 unk26C; /* 0x26C */
    u8 pad26E[0xC];
    u16 unk27A; /* 0x27A */
    u16 unk27C; /* 0x27C */
    u16 unk27E; /* 0x27E */
    u8 pad280[0x6C];
    s32 unk2EC; /* 0x2EC */
    s32 unk2F0; /* 0x2F0 */
    s32 unk2F4; /* 0x2F4 */
    u8 pad2F8[0x19];
    s8 spotCount; /* 0x311 */
    u8 pad312[0x22];
    func_80043764_Spot spots[1]; /* 0x334 */
} func_80043764_Obj;

typedef struct {
    u8 pad0[0xC];
    u8 r;  /* 0x0C */
    u8 g;  /* 0x0D */
    u8 b;  /* 0x0E */
    s8 dr; /* 0x0F */
    s8 dg; /* 0x10 */
    s8 db; /* 0x11 */
    u8 pad12[2];
    s32 x; /* 0x14 */
    s32 y; /* 0x18 */
    s32 z; /* 0x1C */
    u8 pad20[8];
    s32 unk28; /* 0x28 */
    u8 pad2C[4];
    s32 unk30; /* 0x30 */
    u8 pad34[4];
    s16 unk38; /* 0x38 */
    u8 pad3A[0xA];
    s32 unk44;                 /* 0x44 */
    D_800278E0_Sprite* sprite; /* 0x48 */
} func_80043764_Part;

#define LEVEL_FIELD(type, offset) M2C_FIELD(D_80077A44, type*, offset)
// !FAKE: plain braces, a do { } while (0) changes the generated code.
#define SET_ANIM(obj, n)                                                       \
    {                                                                          \
        (obj)->unk248 = (n);                                                   \
        (obj)->unk24A = (n);                                                   \
        (obj)->unk24C = (n);                                                   \
        (obj)->unk24 = 0;                                                      \
        (obj)->unk1C &= 0x7F;                                                  \
    }
#define COS(i) (D_8006FE08[i] >> 16)

void func_80043764(void* arg0) {
    s16 sv[4];
    s32 out[4];
    s32 pos[4];
    s32 vel[4];
    void* obj;
    func_80043764_Obj* data;
    s32 angle;
    s32 anim;
    s32 speed;
    s32 i;
    func_80043764_Part* part;
    func_80043764_Spot* spot;
    s32 dz;
    s32 adx;
    s32 target;
    s32 diff;
    s32 color;
    s32 half;
    s32 quarter;

    obj = M2C_FIELD(arg0, void**, 0x44);
    anim = 0;
    data = M2C_FIELD(obj, func_80043764_Obj**, 0x10);
    angle = D_800777A4 & 0xFFF;
    if (data->unk160 == 0) {
        if (D_80077A18 > 0) {
            D_80077A18--;
            func_8003F3C0(obj, D_80077A18);
        }
        if (D_800779B8 > 0) {
            func_800539C0(
                D_8007BF50, (D_800779B8 * 999) / LEVEL_FIELD(s32, 0x48));
            if (D_80077A44 == &D_8006FA94) {
                spot = data->spots;
                for (i = 0; i < data->spotCount; i++, spot++) {
                    if (spot->type == 0x18 || spot->type == 0x19) {
                        s32 sound;

                        switch (func_8001F7B4() & 3) {
                        case 0:
                            sound = 0x7C;
                            break;

                        case 1:
                            sound = 0x7D;
                            break;

                        case 2:
                            sound = 0x7E;
                            break;

                        default:
                            sound = 0x7F;
                            break;
                        }
                        func_8004F5F4(sound, D_800779CC, 0x40, 1);
                        part = func_80027AD8(0);
                        if (part != NULL) {
                            func_800278E0(part->sprite, 0x35);
                            part->r = 0x40;
                            part->g = 0x40;
                            part->b = 0x40;
                            part->unk38 = 0x400;
                            part->unk28 = -D_80077824 * 0x400;
                            part->sprite->unk4 = 0xB3;
                            part->x = spot->x;
                            part->y = spot->y - 0xA000;
                            part->z = spot->z;
                        }
                    }
                }
            }
            if (D_800779B8 <= LEVEL_FIELD(s32, 0x48) - 2) {
                if (D_80077AEC == 0) {
                    if (D_80077870 == 0) {
                        pos[0] = 0;
                        pos[1] = 0;
                        pos[2] = 0;
                        if (D_80077A44->unk40 == 1) {
                            pos[1] = -0x96;
                        }
                        func_8003DE34(obj, pos, 2, 0);
                    }
                    D_80077AEC = func_8001F820(0x10, 0x40);
                }
                D_80077AEC--;
            }
            if (D_80077A44->unk40 == 0 &&
                D_800779B8 <= LEVEL_FIELD(s32, 0x48) - 1 && !(D_80077838 & 1)) {
                pos[0] = M2C_FIELD(obj, s32*, 0x2C);
                pos[1] = M2C_FIELD(obj, s32*, 0x30);
                pos[2] = M2C_FIELD(obj, s32*, 0x34);
                vel[0] = func_8001F820(-0x10, 0x10) << 12;
                vel[1] = func_8001F820(-0x10, 0x10) << 12;
                vel[2] = -0x10000;
                part = func_80027B64(7, pos, vel, 0);
                if (part != NULL) {
                    half = LEVEL_FIELD(s32, 0x48) >> 1;
                    quarter = LEVEL_FIELD(s32, 0x48) >> 2;
                    if (D_800779B8 <= half - quarter) {
                        color = 0x70;
                    } else if (D_800779B8 <= half) {
                        color = 0x5F;
                    } else if (D_800779B8 <= half + quarter) {
                        color = 0x48;
                    } else {
                        color = 0x30;
                    }
                    part->dr = -3;
                    part->dg = -3;
                    part->db = -3;
                    part->r = color;
                    part->g = color;
                    part->b = color;
                    part->unk44 = -5;
                    part->sprite->unk4 = func_8001F820(0x64, 0x96);
                }
            }
            if (D_800779B8 <= LEVEL_FIELD(s32, 0x48) - 3 && !(D_80077838 & 7)) {
                pos[0] = M2C_FIELD(obj, s32*, 0x2C);
                pos[1] = M2C_FIELD(obj, s32*, 0x30) + 0xC8000;
                if (D_80077A44->unk40 == 1) {
                    pos[1] -= 0x96000;
                }
                pos[2] = M2C_FIELD(obj, s32*, 0x34);
                vel[0] = func_8001F820(-4, 4);
                vel[1] = func_8001F820(-4, 4);
                vel[2] = 0;
                part = func_80027B64(1, pos, vel, 0);
                if (part != NULL) {
                    color = func_8001F820(0x40, 0x80);
                    part->r = color;
                    part->g = color;
                    part->b = color;
                    part->dr = -3;
                    part->dg = -3;
                    part->db = -3;
                    part->sprite->unk4 = func_8001F820(0x64, 0x96);
                }
            }
            D_800777A4 = (D_800777A4 - (D_80077870 >> 5)) & 0xFFF;
            if (D_80077994 != 0) {
                if (D_80077B98 == 0) {
                    if (D_80077870 < 0x400) {
                        D_80077870 += 0x12C;
                    }
                } else if (D_80077870 >= -0x3FF) {
                    D_80077870 -= 0x12C;
                }
            } else {
                D_80077B50++;
                if (D_80077B50 >= 0) {
                    if (D_80077B50 == 0) {
                        D_80077B98 = func_8001F7B4() & 1;
                    } else if (D_80077B50 > 0x20) {
                        D_80077B50 = -0xC8;
                    }
                    if (D_80077B98 == 0) {
                        if (D_80077870 < 0x100) {
                            D_80077870 += 0x20;
                        }
                    } else if (D_80077870 >= -0xFF) {
                        D_80077870 -= 0x20;
                    }
                } else if (D_80077870 > 0x200) {
                    D_80077870 -= 0x200;
                } else if (D_80077870 < -0x200) {
                    D_80077870 += 0x200;
                } else {
                    D_80077870 = 0;
                }
            }
            sv[0] = (data->unk2EC >> 12) - D_80077C08;
            sv[2] = (data->unk2F4 >> 12) - D_80077C0C[0];
            dz = sv[2];
            if (dz >= 0x47D1 || (adx = sv[0] >= 0 ? sv[0] : -sv[0]) >= 0x2711 ||
                D_80077BBC > 0x80) {
                // D_80077808 is a u16, but the original loads it with lw.
                D_800777A4 = *(s32*)&D_80077808;
                data->flags |= 4;
                data->unk190 &= ~0x40;
                D_80077BBC = 0;
                D_80077A8C = 0;
                D_80077870 = 0;
                angle = D_800777A4;
                D_8007B2D0[0] = D_8007BF40[0] + ((COS(angle) * 0x21EF) >> 11);
                D_8007B2D0[2] = D_8007BF40[2] +
                                ((COS((angle + 0x400) & 0xFFF) * 0x43E8) >> 12);
                speed = D_80077824 - 2;
                if (D_80077A44->unk40 == 0) {
                    speed = D_80077824 - 0xC;
                }
                if (D_80077A38 >= 3 || D_80077B90 >= 3) {
                    speed += 3;
                }
            } else if (adx > dz + LEVEL_FIELD(s32, 0x84)) {
                D_80077BBC++;
                // D_80077808 is a u16, but the original loads it with lw.
                D_800777A4 = *(s32*)&D_80077808;
                data->flags |= 4;
                data->unk190 &= ~0x40;
                D_80077A8C = 0;
                D_80077870 = 0;
                angle = D_800777A4;
                speed = D_800778B8 + 0x28;
                if (D_80077A44->unk40 == 0) {
                    speed = D_800778B8 + 0x78;
                }
                sv[2] = 0x1000;
            } else if (dz < LEVEL_FIELD(s32, 0x44)) {
                speed = D_800778B8;
                if (adx >= 0x5DD) {
                    D_80077A8C = 0;
                    D_80077BBC++;
                } else {
                    D_80077BBC = 0;
                    D_80077A8C++;
                    data->flags &= ~4;
                    data->unk190 |= 0x40;
                    if (data->unk248 == 0 && D_80077A08 != 0 &&
                        D_80077B70 == 0) {
                        D_80077A08 = 0;
                        if (D_80077A44->unk40 == 0) {
                            s32 sound;

                            if (D_80077A44 == &D_8006F8B4) {
                                if (func_8001F7B4() & 1) {
                                    sound = 0x6C;
                                } else {
                                    sound = 0x68;
                                }
                            } else if (D_80077A44 == &D_8006F9A4) {
                                switch (func_8001F7B4() & 3) {
                                case 0:
                                    sound = 0x61;
                                    break;

                                case 2:
                                    sound = 0x5E;
                                    break;

                                case 1:
                                default:
                                    sound = 0x60;
                                    break;
                                }
                            } else {
                                sound = 0x4D;
                            }
                            func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                        }
                        if (func_8001F7B4() & 1) {
                            SET_ANIM(data, 7);
                        } else {
                            SET_ANIM(data, 0xA);
                        }
                    }
                }
            } else {
                if (dz > 0x4000) {
                    data->flags |= 4;
                    data->unk190 &= ~0x40;
                } else {
                    data->flags &= ~4;
                    data->unk190 |= 0x40;
                }
                D_80077BBC = 0;
                D_80077A8C++;
                if (D_80077A44 == &D_8006FB84) {
                    speed = D_800778B8 - 0x50;
                } else if (D_80077A44->unk40 == 0) {
                    speed = D_800778B8 - 0x28;
                } else {
                    speed = D_800778B8 - 0x14;
                }
            }
            if (D_8007B374[0] == 0) {
                D_800778B8 = LEVEL_FIELD(s32, 0x30);
            } else {
                D_800778B8 = LEVEL_FIELD(s32, 0x2C);
            }
            if (D_80077A44->unk40 == 0 && sv[2] < 0x1000) {
                D_800778B8 += (0x1000 - sv[2]) >> 5;
            }
            if (sv[0] < 0) {
                sv[0] = -sv[0];
            }
            data->unk27A = D_800777B0;
            if (sv[0] > 0x1F4 && sv[2] < 0x1000) {
                data->unk27A =
                    D_800777B0 +
                    ((((sv[0] - 0x1F4) >> 7) * (0x1000 - sv[0])) >> 12);
            }
            data->unk27C = data->unk27A;
            data->unk27E = data->unk27A;
            if (D_80077788 == 0) {
                D_800777C0 = speed;
            } else {
                if (D_80077788 == 0x50) {
                    SET_ANIM(data, 0xE);
                    pos[0] = M2C_FIELD(obj, s32*, 0x2C);
                    pos[1] = M2C_FIELD(obj, s32*, 0x30);
                    pos[2] = M2C_FIELD(obj, s32*, 0x34);
                    for (i = 0; i < 0xC; i++) {
                        vel[0] = func_8001F820(-0x32, 0x32) << 12;
                        vel[1] = func_8001F820(-0x40, 0) << 12;
                        vel[2] = func_8001F820(-0x32, 0x32) << 12;
                        part = func_80027B64(0x11, pos, vel, 0);
                        if (part != NULL) {
                            part->g = 0x64;
                            part->r = 0;
                            part->b = 0;
                            part->unk30 = 0x4000;
                            part->sprite->unk4 = func_8001F820(2, 0x4C);
                        }
                    }
                }
                D_800777C0 = speed + (speed >> 1);
                D_80077788--;
            }
            if (D_80077924 == 0) {
                D_8007B2D0[0] += (COS(angle) * D_800777C0) >> 12;
                D_8007B2D0[2] +=
                    (COS((angle + 0x400) & 0xFFF) * D_800777C0) >> 12;
            }
            if ((D_80077870 < 0 ? -D_80077870 : D_80077870) > 0x40 &&
                (D_800778B8 >> 1) < D_800777C0) {
                D_80077898 += (D_80077870 - D_80077898) >> 4;
            } else {
                D_80077898 -= D_80077898 >> 3;
            }
            if (LEVEL_FIELD(s32, 0x50) != 0) {
                if (D_80077838 >= 0x1F) {
                    target = data->unk2F4;
                    if (target < 0x320) {
                        target = (((-target + 0x320) >> 12) * 0x1FFF) >> 12;
                    } else {
                        target = 0;
                    }
                    diff = D_800779CC - target;
                    if (diff < 0) {
                        diff = -diff;
                    }
                    if (diff < 0x10) {
                        D_800779CC = target;
                    } else {
                        D_800779CC += (target - D_800779CC) >> 4;
                    }
                }
                if (D_800778D4 == 0) {
                    D_800778D4 = func_8004F5F4(0x3B, D_800779CC, 0x40, 1);
                } else {
                    // !FAKE: the pan reuses the loop counter's register (s1).
                    if ((data->unk2EC < 0 ? -data->unk2EC : data->unk2EC) <=
                        0x7FFFFF) {
                        i = (data->unk2EC >> 17) + 0x40;
                    } else {
                        i = 0x7F;
                        if (data->unk2EC < 0) {
                            i = 0;
                        }
                    }
                    func_80050024(D_800778D4, 0x3B, D_800779CC, i, 0x7F);
                }
            }
            if (D_80077A44->unk40 == 1) {
                if (D_80077838 >= 0x1F) {
                    target = data->unk2F4;
                    if (target < 0x320) {
                        target = (((-target + 0x320) >> 12) * 0x1FFF) >> 12;
                    } else {
                        target = 0;
                    }
                    diff = D_800779CC - target;
                    if (diff < 0) {
                        diff = -diff;
                    }
                    if (diff < 0x10) {
                        D_800779CC = target;
                    } else {
                        D_800779CC += (target - D_800779CC) >> 4;
                    }
                }
                if (D_800778D4 == 0) {
                    D_800778D4 = func_8004F5F4(0x6D, D_800779CC, 0x40, 1);
                } else {
                    // !FAKE: the pan reuses the loop counter's register (s1).
                    if ((data->unk2EC < 0 ? -data->unk2EC : data->unk2EC) <=
                        0x7FFFFF) {
                        i = (data->unk2EC >> 17) + 0x40;
                    } else {
                        i = 0x7F;
                        if (data->unk2EC < 0) {
                            i = 0;
                        }
                    }
                    func_80050024(D_800778D4, 0x6D, D_800779CC, i, 0x7F);
                }
            }
        } else {
            func_800539C0(D_8007BF50, 0);
            if (D_800779B8 >= -0x1387) {
                s16 c;

                D_80077A18 = 0x64;
                D_8007B2D0[0] += (D_80077AA4 * D_80077824) >> 11;
                D_8007B2D0[2] += (D_80077A9C * D_80077824) >> 11;
                if (D_800779B8 != -0xBB8) {
                    D_800777A4 = 0;
                    D_80077828 = 0xA;
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    func_8003DE34(obj, pos, 0, 0x1E);
                    func_8003DE34(obj, pos, 1, 0x1E);
                    pos[0] = -0x14;
                    func_8003DE34(obj, pos, 0, 0x1E);
                    func_8003DE34(obj, pos, 1, 0x1E);
                    pos[0] = 0x14;
                    func_8003DE34(obj, pos, 0, 0x1E);
                    func_8003DE34(obj, pos, 1, 0x1E);
                    if (D_80077A44 != &D_8006F8B4 || D_800779B8 >= -0xF9F) {
                        func_8004F5F4(0, 0x3FFF, 0x40, 1);
                        func_8003DB94(obj, pos);
                        func_8003DB94(obj, pos);
                    }
                    if (D_800779B8 == -0xFA0) {
                        s32 sound;

                        if (func_8001F7B4() & 1) {
                            sound = 0x5C;
                        } else {
                            sound = 0x5D;
                        }
                        func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                        if (D_80077A44 == &D_8006F9A4) {
                            func_8004F5F4(0x43, 0x3FFF, 0x40, 1);
                        }
                        D_800779B8 = -0x1388;
                        D_80077A18 = 0;
                    } else {
                        s32 sound;

                        D_800777A4 = 0x100;
                        SET_ANIM(data, 0xD);
                        D_800779B8 = -0xBB8;
                        if (D_80077A44 != &D_8006FA94) {
                            func_8003C174(obj, -1, 0);
                        }
                        if (D_80077A44 == &D_8006FB84) {
                            func_8003C174(obj, -1, 1);
                        }
                        if (D_80077A44 == &D_8006F8B4) {
                            sound = 0x69;
                        } else if (D_80077A44 == &D_8006F9A4) {
                            sound = 0x64;
                        } else {
                            sound = 0x4B;
                        }
                        func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                    }
                } else {
                    c = COS(D_800777A4);
                    D_8007B2D0[0] += (D_80077AA4 * D_80077824) >> 11;
                    D_8007B2D0[2] += (D_80077A9C * D_80077824) >> 11;
                    D_800777A4 = (D_800777A4 + 0x40) & 0xFFF;
                    D_8007B2D0[1] = D_8007BF40[1] + (-(c * 1000) >> 12);
                    if (D_800777A4 > 0x800) {
                        D_800777A4 = 0;
                        D_800779B8 = -0xFA0;
                        D_80077824 = 0;
                    }
                }
            } else {
                D_800779B8--;
                if (D_80077A44 == &D_8006F8B4) {
                    D_800777A4 += 0xD;
                    data->unk250 += 0x1D;
                    D_8007B2D0[0] += (D_80077AA4 << 5) >> 11;
                    D_8007B2D0[2] += (D_80077A9C << 5) >> 11;
                } else if (D_80077A44 == &D_8006F9A4 && D_800779B8 == -0x13B5) {
                    func_8004F5F4(0x65, 0x3FFF, 0x40, 1);
                } else if (D_80077A44->unk40 == 1 && D_800779B8 == -0x13CE) {
                    SET_ANIM(data, 0x10);
                }
                if (!(D_80077838 & 7)) {
                    pos[0] = 0;
                    pos[1] = 0;
                    pos[2] = 0;
                    func_8003DE34(obj, pos, 0, 0x1E);
                }
            }
            D_8007D410[0] = D_8007B2D0[0] - ((D_80077AA4 * 0x190) >> 12);
            D_8007D410[2] = D_8007B2D0[2] - ((D_80077A9C * 0x190) >> 12);
        }
        if (D_80077B70 >= 0x97) {
            anim = 3;
        } else if (D_80077870 > 0) {
            anim = 1;
        } else if (D_80077870 < 0) {
            anim = 2;
        }
        if (data->unk1C & 0x80) {
            if (D_80077A44->unk40 == 1) {
                if ((D_8007B374[0] == 0 && D_800777B8 != 3) ||
                    (data->unk2F4 >> 12) - D_80077C0C[0] > 0x7D0 ||
                    data->unk248 == 0xF || D_800779B8 <= 0) {
                    D_800777B8++;
                    if (D_800777B8 >= 4) {
                        D_800777B8 = 0;
                    }
                    data->unk248 =
                        LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                    data->unk24A =
                        LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                    data->unk24C =
                        LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                    data->unk1C &= 0x7F;
                    data->unk24 = 0;
                } else {
                    D_800777B8 = 0;
                    data->unk1C &= 0x7F;
                    data->unk248 = 0xF;
                    data->unk24A = 0xF;
                    data->unk24C = 0xF;
                    data->unk24 = 0;
                    func_8004F5F4(0x80, D_800779CC, 0x40, 1);
                }
            } else {
                data->unk248 = LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                data->unk24A = LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                data->unk24C = LEVEL_FIELD(u16*, 0x8C)[data->unk248 * 8 + anim];
                data->unk1C &= 0x7F;
                data->unk24 = 0;
            }
        }
        if (D_80077B70 < 0x28) {
            D_80077998 = 0;
            D_80077B70 = 0;
        } else {
            D_80077998 = D_80077B70 * COS(D_80077B2C);
            D_80077B2C += 0x80 + ((D_800777C0 - D_80077824) >> 1);
            if (D_80077B2C >= 0x800) {
                D_80077B2C -= 0x800;
                D_80077B70 >>= 1;
            }
        }
        if (D_800779B8 > 0 && LEVEL_FIELD(s32, 0x50) != 0) {
            for (i = 0; i < LEVEL_FIELD(s32, 0x50); i++) {
                func_8003E218(obj, (u8*)D_80077A44 + 0x60 + i * 0xC);
            }
        }
    }
    sv[0] = D_8007B2D0[0] - D_8007BF40[0];
    sv[1] = D_8007B2D0[1];
    sv[2] = D_8007B2D0[2] - D_8007BF40[2];
    if (data->unk160 == 1) {
        sv[1] = D_8007B2D0[1] + 0x12C;
        if (D_800779B8 <= 0) {
            func_8003C104(obj);
        }
        data->unk26C = 0;
    } else {
        data->unk26C = D_80077870 >> 2;
    }
    gte_ldv0(sv);
    gte_rtv0tr();
    gte_stlvl(out);
    data->unk25E = angle - D_80077808 - (s16)(D_80077898 - 0x800);
    data->unk2EC = out[0] << 12;
    data->unk2F4 = out[2] << 12;
    if (data->unk160 == 1) {
        data->unk2F0 = (out[1] << 12) + D_80077998;
    } else {
        data->unk2F0 = (out[1] << 12) - D_80077998;
        D_8007D3D0[0] = data->unk2EC;
        D_8007D3D0[1] = data->unk2F0;
        D_8007D3D0[2] = data->unk2F4;
    }
    D_80077994 = 0;
}
