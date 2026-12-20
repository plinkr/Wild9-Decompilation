// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "entity_event.h"

void func_800485E8(ScriptCtx* ctx) {
    EntityData* obj;
    EntityData* other;
    D_8007C828_Type* lo;
    D_8007C828_Type* hi;
    s32* hiVel;
    s32* loVel;
    s32 dist;
    s32 near;
    s32 far;
    s32 c828Hi;
    s32 sound;

    obj = ctx->unk44->data;
    other = obj->contact->data;
    if (D_8007C828.unk6C > 0 || D_8007F630.unk6C > 0) {
        return;
    }
    if (obj->contactBox->type != BOX_ATTACK) {
        return;
    }
    if (other->contactBox->type == BOX_HURT) {
        D_8007C828.unk3C |= 1 << (obj->contactBox->unk5 - 1);
        D_8007C828.unk20 = other;
        if (D_80077A00 < 0x100) {
            D_80077A00 = 0xFF;
            D_800779F8 = 3;
        }
        D_80077AE8 = 0xFF;
        return;
    }
    if (other->contactBox->type != BOX_TOUCH || D_80077B28 != 0 ||
        D_8007C828.unk68 != 0 || D_8007F630.unk68 != 0) {
        return;
    }
    if (D_8007C828.unk24 > 300 && D_8007F630.unk24 > 300 &&
        (D_80077854 & 0x1F) == 0) {
        switch (RngNext() & 7) {
        case 0:
            sound = 0xA3;
            break;
        case 1:
            sound = 0xA4;
            break;
        case 2:
            sound = 0xA5;
            break;
        case 3:
            sound = 0xA6;
            break;
        case 4:
            sound = 0xA7;
            break;
        default:
            sound = 0xA8;
            break;
        }
        func_8004F5F4(sound, 0x3FFF, 0x40, 1);
    }
    if (ABS(D_8007F630.unk8 - D_8007C828.unk8) < 20) {
        dist = ABS(D_8007F630.unk0 - D_8007C828.unk0);
        if (D_8007F630.unk0 < D_8007C828.unk0) {
            if (D_80077A44 == &D_8007B0A8 && D_8007F630.unk7C == 2) {
                switch (RngNext() & 3) {
                case 0:
                    sound = 0xAD;
                    break;
                case 1:
                    sound = 0xAE;
                    break;
                case 2:
                    sound = 0xAF;
                    break;
                default:
                    sound = 0xB0;
                    break;
                }
                if (D_80077A00 < 0xC9) {
                    D_80077A00 = 0xC8;
                    D_800779F8 = 3;
                }
                func_8004F5F4(sound, 0x3FFF, 0x40, 1);
                EntityApplyDamage(obj, -0x4B);
                D_8007C828.unk10 = 0x190;
                D_8007C828.unk6C = 100;
                return;
            }
            if (dist > 50 && dist < 160) {
                hi = &D_8007C828;
                hiVel = &D_8007C828.unk10;
                lo = &D_8007F630;
                loVel = &D_8007F630.unk10;
                goto push;
            }
            if (dist < 50) {
                D_80077768 = 1;
                if (D_80077A00 < 0xC9) {
                    D_80077A00 = 0xC8;
                    D_800779F8 = 3;
                }
                D_8007C828.unk10 = 0x40;
                D_8007F630.unk10 = -0x40;
            }
            return;
        }
        if (dist > 50 && dist < 160) {
            lo = &D_8007C828;
            loVel = &D_8007C828.unk10;
            hi = &D_8007F630;
            hiVel = &D_8007F630.unk10;
            goto push;
        }
        if (dist < 50) {
            D_80077768 = 1;
            if (D_80077A00 < 0xC9) {
                D_80077A00 = 0xC8;
                D_800779F8 = 3;
            }
            D_8007F630.unk10 = 0x40;
            D_8007C828.unk10 = -0x40;
        }
        return;
    push:
        near = ABS(D_8007F630.unk4 - D_8007C828.unk4) < 75;
        far = ABS(D_8007F630.unk4 - D_8007C828.unk4) < 160;
        if (far != 1) {
            return;
        }
        c828Hi = D_8007C828.unk0 > D_8007F630.unk0;
        if (near == 1 && D_80077AF4 < 200 &&
            ((c828Hi == 1 && D_8007C828.unk7C == 1) ||
             (c828Hi == 0 && D_8007C828.unk7C == 2))) {
            D_8007C828.unk10 = 0;
            D_8007C828.unk14 = 0;
            D_8007F630.unk10 = 0;
            D_8007F630.unk14 = 0;
            D_80077B28 = 2;
            D_80077768 = 1;
            D_80077AF4 = 0;
            D_80080F08[0] = D_8007F630.unk0 - D_8007C828.unk0;
            D_80080F08[1] = D_8007F630.unk4 - D_8007C828.unk4;
            D_80080F08[2] = D_8007F630.unk8 - D_8007C828.unk8;
            func_8004F5F4(0xB7, 0x3FFF, 0x40, 1);
            return;
        }
        if (near == 1 && ((c828Hi == 1 && D_8007F630.unk7C == 2) ||
                          (c828Hi == 0 && D_8007F630.unk7C == 1))) {
            D_8007C828.unk10 = 0;
            D_8007C828.unk14 = 0;
            D_8007F630.unk10 = 0;
            D_8007F630.unk14 = 0;
            D_80077B28 = 3;
            D_80077768 = 1;
            D_80077AF4 = 0;
            D_80080F08[0] = D_8007C828.unk0 - D_8007F630.unk0;
            D_80080F08[1] = D_8007C828.unk4 - D_8007F630.unk4;
            D_80080F08[2] = D_8007C828.unk8 - D_8007F630.unk8;
            if (D_800779FC < 0xA1) {
                D_800779FC = 0xA0;
                D_800779F4 = 5;
            }
            if (D_80077A00 < 0xA1) {
                D_80077A00 = 0xA0;
                D_800779F8 = 5;
            }
            func_8004F5F4(0xB8, 0x3FFF, 0x40, 1);
            return;
        }
        if (hi->unk0 - lo->unk0 < 0x80) {
            D_80077768 = 1;
            if (D_80077A00 < 0xC9) {
                D_80077A00 = 0xC8;
                D_800779F8 = 3;
            }
            *hiVel = 0x40;
            *loVel = -0x40;
        }
        return;
    }
    if (D_8007F630.unk70 == 0 && D_8007C828.unk70 == 0) {
        if (obj->props.unkB8 == 8 &&
            ABS(D_8007C828.unk0 - D_8007F630.unk0) < 100 &&
            ABS(D_8007C828.unk4 - D_8007F630.unk4) < 100) {
            func_8004F5F4(0x37, 0x3FFF, 0x40, 1);
            ENTITY_SET_UNKB8(obj, 0x13);
            D_80077B28 = 1;
            D_80080F08[0] = 0;
            D_80080F08[1] = 0;
            D_80080F08[2] = 0;
            D_80077BEC = 0;
            return;
        }
        if (D_8007C828.unk0 > D_8007F630.unk0) {
            D_8007C828.unk0 += 5;
        } else {
            D_8007C828.unk0 -= 5;
        }
        return;
    }
    D_80077768 = 1;
    if (D_8007F630.unk0 > D_8007C828.unk0) {
        D_8007F630.unk0 += 5;
    } else {
        D_8007F630.unk0 -= 5;
    }
}
