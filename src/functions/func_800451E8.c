// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"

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

void func_800451E8(ScriptCtx* ctx) {
    s16 sv[4];
    s32 out[4];
    s32 pos[3];
    EntityData* data;
    D_8007BD18_Slot* slot;
    D_80077B14_Node* part;
    s32 sound;
    s32 diff;
    s32 angle;
    s32 i;

    data = ctx->unk44->data;
    slot = &D_8007BD18[data->unk160];
    if (D_80077924 >= 20) {
        data->unk4 |= 0x10;
    }
    switch (slot->unk14) {
    case 1:
        if (slot->unk4 < D_8007BF44 - 0x60) {
            slot->unk4 += 8;
        } else {
            slot->unk14 = 2;
        }
        // fall through
    case 2:
        slot->unk0 = D_8007BF40[0];
        slot->unk8 = D_8007BF40[2];
        // D_80077808 is a u16, but the original loads it with lw.
        slot->unk10 = *(s32*)&D_80077808 - D_80077BC8;
        if (D_80077984 != 0 || !(D_8007C788[0].unk4 & 0x8080)) {
            D_80077984 = 30;
            D_8007796C = 0x200;
            slot->unk14 = 3;
            slot->unk18 = D_80077824;
            if (slot->unk1C == 1) {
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
        // slot->unk10 load to lhu.
        angle = (slot->unk10 + 0x800) & 0xFFF;
        data->unk25E = angle - D_80077808;
        if (slot->unk14 == 3) {
            if (slot->unk1C == 1) {
                slot->unk10 = D_800777A4 & 0xFFF;
                diff = D_8007B2D0[0] - slot->unk0;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->unk0 = D_8007B2D0[0];
                } else {
                    slot->unk0 += diff >> 3;
                }
                diff = D_8007B2D0[1] - slot->unk4;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->unk4 = D_8007B2D0[1];
                } else {
                    slot->unk4 += diff >> 3;
                }
                diff = D_8007B2D0[2] - slot->unk8;
                if ((diff >= 0 ? diff : -diff) < 8) {
                    slot->unk8 = D_8007B2D0[2];
                } else {
                    slot->unk8 += diff >> 3;
                }
                slot->unk0 +=
                    (FUNC_800451E8_COS(slot->unk10) * D_800777C0) >> 12;
                slot->unk8 +=
                    (FUNC_800451E8_COS((slot->unk10 + 0x400) & 0xFFF) *
                     D_800777C0) >>
                    12;
            } else {
                if (D_80077A44 == &D_8006FB84) {
                    slot->unk18 += (D_80077824 + 0x104 - slot->unk18) >> 2;
                } else {
                    slot->unk18 += (D_80077824 + 0xA0 - slot->unk18) >> 2;
                }
                slot->unk10 = (*(s32*)&D_80077808 - D_80077BC8 -
                               ((D_80077B88 + D_800777F0) >> 6)) &
                              0xFFF;
                slot->unk0 +=
                    (slot->unk18 * FUNC_800451E8_COS(slot->unk10)) >> 12;
                slot->unk8 +=
                    (slot->unk18 *
                     FUNC_800451E8_COS((slot->unk10 + 0x400) & 0xFFF)) >>
                    12;
            }
            pos[0] = 0;
            pos[1] = 0;
            pos[2] = 0;
            if (slot->unkC4[slot->unk20] == NULL) {
                part = func_80027B64(7, pos, pos, 1);
                if (part != NULL) {
                    part->unkC.c.r = 0x40;
                    part->unkC.c.g = 0x40;
                    part->unkC.c.b = 0x40;
                    part->sprite->unk4 = 0x33;
                }
                slot->unk24[slot->unk20][0] = slot->unk0 - D_8007BF40[0];
                slot->unk24[slot->unk20][1] = slot->unk4 - D_8007BF40[1];
                slot->unk24[slot->unk20][2] = slot->unk8 - D_8007BF40[2];
                slot->unkC4[slot->unk20] = part;
            }
            slot->unk20++;
            if (slot->unk20 == 20) {
                slot->unk20 = 0;
            }
        }
        sv[0] = slot->unk0 - D_8007BF40[0];
        sv[1] = slot->unk4 - D_8007BF40[1];
        sv[2] = slot->unk8 - D_8007BF40[2];
        gte_ldv0(sv);
        gte_rtv0tr();
        FUNC_800451E8_stlvl(out);
        data->unk2CC.unk20 = out[0] << 12;
        data->unk2CC.unk24 = out[1] << 12;
        data->unk2CC.unk28 = out[2] << 12;
        if (out[2] < -6000 || out[2] > 8192) {
            D_80077A08 = 1;
            data->unk4 |= 0x10;
            slot->unk14 = 0;
        }
        break;
    }
    for (i = 0; i < 20; i++) {
        part = slot->unkC4[i];
        if (part != NULL) {
            slot->unk24[i][0] -=
                (slot->unk18 * FUNC_800451E8_COS(slot->unk10)) >> 14;
            slot->unk24[i][2] -=
                (slot->unk18 *
                 FUNC_800451E8_COS((slot->unk10 + 0x400) & 0xFFF)) >>
                14;
            gte_ldv0(slot->unk24[i]);
            gte_rtv0tr();
            FUNC_800451E8_stlvl(out);
            part->unk14 = (out[0] - 10) << 12;
            part->unk18 = out[1] << 12;
            part->unk1C = out[2] << 12;
        }
    }
}

#undef FUNC_800451E8_COS
#undef FUNC_800451E8_stlvl
