// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

typedef struct {
    u8 pad0[0xC];
    u8 r; /* 0x0C */
    u8 g; /* 0x0D */
    u8 b; /* 0x0E */
    u8 padF[5];
    s32 x; /* 0x14 */
    s32 y; /* 0x18 */
    s32 z; /* 0x1C */
    u8 pad20[0x28];
    D_800278E0_Sprite* sprite; /* 0x48 */
} func_800451E8_Part;

// One of the 0x114-byte entries of D_8007BD18.
typedef struct {
    s32 x;                         /* 0x00 */
    s32 y;                         /* 0x04 */
    s32 z;                         /* 0x08 */
    u8 padC[4];                    /* 0x0C */
    s32 angle;                     /* 0x10 */
    s32 state;                     /* 0x14 */
    s32 speed;                     /* 0x18 */
    s32 type;                      /* 0x1C */
    s32 index;                     /* 0x20 */
    s16 trail[20][4];              /* 0x24 */
    func_800451E8_Part* parts[20]; /* 0xC4 */
} func_800451E8_Slot;

typedef struct {
    u8 pad0[4];
    u16 flags; /* 0x004 */
    u8 pad6[0x15A];
    s32 unk160; /* 0x160 */
    u8 pad164[0xFA];
    s16 unk25E; /* 0x25E */
    u8 pad260[0x8C];
    s32 unk2EC; /* 0x2EC */
    s32 unk2F0; /* 0x2F0 */
    s32 unk2F4; /* 0x2F4 */
} func_800451E8_Obj;

// !FAKE: gte_stlvl as four asm statements (as the DMPSX-era macros emitted
// it) makes the final loop big enough that GCC keeps the &out computation
// inside it instead of hoisting it into $t2.
#define FUNC_800451E8_stlvl(r0)                                                \
    {                                                                          \
        __asm__ volatile("move $12,%0" : : "r"(r0) : "$12");                   \
        __asm__ volatile("swc2 $9,0($12)" : : : "memory");                     \
        __asm__ volatile("swc2 $10,4($12)" : : : "memory");                    \
        __asm__ volatile("swc2 $11,8($12)" : : : "memory");                    \
    }

#define FUNC_800451E8_COS(i) (D_8006FE08[i] >> 16)

void func_800451E8(void* arg0) {
    s16 sv[4];
    s32 out[4];
    s32 pos[3];
    func_800451E8_Obj* data;
    func_800451E8_Slot* slot;
    func_800451E8_Part* part;
    s32 sound;
    s32 diff;
    s32 target;
    s32 angle;
    s32 i;

    data = M2C_FIELD(M2C_FIELD(arg0, void**, 0x44), func_800451E8_Obj**, 0x10);
    slot = &((func_800451E8_Slot*)D_8007BD18)[data->unk160];
    if (D_80077924 >= 20) {
        data->flags |= 0x10;
    }
    switch (slot->state) {
    case 1:
        if (slot->y < D_8007BF44 - 0x60) {
            slot->y += 8;
        } else {
            slot->state = 2;
        }
        // fall through
    case 2:
        slot->x = D_8007BF40[0];
        slot->z = D_8007BF40[2];
        // D_80077808 is a u16, but the original loads it with lw.
        slot->angle = *(s32*)&D_80077808 - D_80077BC8;
        if (D_80077984 != 0 || !(D_8007C78C[0] & 0x8080)) {
            D_80077984 = 30;
            D_8007796C = 0x200;
            slot->state = 3;
            slot->speed = D_80077824;
            if (slot->type == 1) {
                if (D_800779FC < 0xFB) {
                    D_800779FC = 0xFA;
                    D_800779F4 = 1;
                }
                if (D_80077A00 < 0xFB) {
                    D_80077A00 = 0xFA;
                    D_800779F8 = 1;
                }
                sound = 0x56;
            } else {
                if (D_800779FC < 0xC9) {
                    D_800779FC = 0xC8;
                    D_800779F4 = 1;
                }
                if (D_80077A00 < 0xC9) {
                    D_80077A00 = 0xC8;
                    D_800779F8 = 1;
                }
                sound = 0x40;
            }
            func_8004F5F4(sound, 0x3FFF, 0x40, 1);
        }
        // fall through
    case 3:
        // !FAKE: an int temporary stops the s16 store from narrowing the
        // slot->angle load to lhu.
        angle = (slot->angle + 0x800) & 0xFFF;
        data->unk25E = angle - D_80077808;
        if (slot->state == 3) {
            if (slot->type == 1) {
                slot->angle = D_800777A4 & 0xFFF;
                diff = D_8007B2D0[0] - slot->x;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->x = D_8007B2D0[0];
                } else {
                    slot->x += diff >> 3;
                }
                diff = D_8007B2D0[1] - slot->y;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->y = D_8007B2D0[1];
                } else {
                    slot->y += diff >> 3;
                }
                diff = D_8007B2D0[2] - slot->z;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->z = D_8007B2D0[2];
                } else {
                    slot->z += diff >> 3;
                }
                slot->x += (FUNC_800451E8_COS(slot->angle) * D_800777C0) >> 12;
                slot->z += (FUNC_800451E8_COS((slot->angle + 0x400) & 0xFFF) *
                            D_800777C0) >>
                           12;
            } else {
                if (D_80077A44 == &D_8006FB84) {
                    slot->speed += (D_80077824 + 0x104 - slot->speed) >> 2;
                } else {
                    slot->speed += (D_80077824 + 0xA0 - slot->speed) >> 2;
                }
                slot->angle = (*(s32*)&D_80077808 - D_80077BC8 -
                               ((D_80077B88 + D_800777F0) >> 6)) &
                              0xFFF;
                slot->x += (slot->speed * FUNC_800451E8_COS(slot->angle)) >> 12;
                slot->z += (slot->speed *
                            FUNC_800451E8_COS((slot->angle + 0x400) & 0xFFF)) >>
                           12;
            }
            pos[0] = 0;
            pos[1] = 0;
            pos[2] = 0;
            if (slot->parts[slot->index] == NULL) {
                part = func_80027B64(7, pos, pos, 1);
                if (part != NULL) {
                    part->r = 0x40;
                    part->g = 0x40;
                    part->b = 0x40;
                    part->sprite->unk4 = 0x33;
                }
                slot->trail[slot->index][0] = slot->x - D_8007BF40[0];
                slot->trail[slot->index][1] = slot->y - D_8007BF40[1];
                slot->trail[slot->index][2] = slot->z - D_8007BF40[2];
                slot->parts[slot->index] = part;
            }
            slot->index++;
            if (slot->index == 20) {
                slot->index = 0;
            }
        }
        sv[0] = slot->x - D_8007BF40[0];
        sv[1] = slot->y - D_8007BF40[1];
        sv[2] = slot->z - D_8007BF40[2];
        gte_ldv0(sv);
        gte_rtv0tr();
        FUNC_800451E8_stlvl(out);
        data->unk2EC = out[0] << 12;
        data->unk2F0 = out[1] << 12;
        data->unk2F4 = out[2] << 12;
        if (out[2] < -6000 || out[2] > 8192) {
            D_80077A08 = 1;
            data->flags |= 0x10;
            slot->state = 0;
        }
        break;
    }
    for (i = 0; i < 20; i++) {
        part = slot->parts[i];
        if (part != NULL) {
            slot->trail[i][0] -=
                (slot->speed * FUNC_800451E8_COS(slot->angle)) >> 14;
            slot->trail[i][2] -=
                (slot->speed *
                 FUNC_800451E8_COS((slot->angle + 0x400) & 0xFFF)) >>
                14;
            gte_ldv0(slot->trail[i]);
            gte_rtv0tr();
            FUNC_800451E8_stlvl(out);
            part->x = (out[0] - 10) << 12;
            part->y = out[1] << 12;
            part->z = out[2] << 12;
        }
    }
}

#undef FUNC_800451E8_COS
#undef FUNC_800451E8_stlvl
