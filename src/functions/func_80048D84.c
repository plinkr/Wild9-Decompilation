// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "rng.h"
#include "actor.h"

void func_80048D84(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* obj;
    Entity* other;
    EntityData* otherObj;
    Particle* node;
    func_80045DF0_Rec* entry;
    s32 idx;
    s32 z;
    s32 delta;
    s32 range;
    s16 val;
    s32 scaled;

    ent = ctx->unk44;
    obj = ent->data;
    idx = obj->unk160[0];
    z = D_8007BF48[0] + D_80077820[idx];
    while (z < -0x63F) {
        z += D_80077820[15];
    }
    if (z < D_8007F630.unk8 + 0xD20 && D_8007C828.unk8 + 0x7E0 < z) {
        D_80077804 = idx;
    }
    if (D_800778CC == 1 || (D_80077B58 == idx && D_80077820[14] - 0x640 < z)) {
        D_80077834[idx] = func_80045DF0();
        if (D_800779D4 == 1 && D_80077840 == D_800779D4 && D_80077B00 == -1) {
            D_80077B00 = idx;
        }
        other = D_80077750[idx];
        if (other != NULL) {
            otherObj = other->data;
            otherObj->flags.half[0] |= ENTITY_REMOVE;
            D_80077750[idx] = NULL;
        }
        if (D_80077834[idx]->unkC >= 0) {
            func_80046288(idx);
        }
        obj->props.rot[2].angle = D_80077834[idx]->unk6;
        if (D_800778CC == 0) {
            if (++D_80077B58 == 15) {
                D_80077B58 = 0;
                D_8007BF40[2] += D_80077820[15];
            }
        }
        if (D_800778CC == 1) {
            obj->props.rot[2].angle +=
                ((D_80077820[14] - D_80077820[idx]) / 48) *
                D_80077834[idx]->unk8;
            if (idx == 14) {
                D_800778CC = 0;
                D_80077B58 = 0;
            }
        } else {
            D_80077784--;
            if (D_80077930 == 1 && D_80077784 == 0) {
                entry = D_80077834[idx];
                if (entry->unkC < 0 && entry->unk0 > 300) {
                    other = ActorCreate(0x25, 0xF);
                    D_80077750[idx] = other;
                    if (other == NULL) {
                        D_80077784 = 15;
                        return;
                    }
                    range = D_80077834[idx]->unk0 - 100;
                    D_80077A04[idx * 4] = RngRange(-range, range);
                    D_80077A04[idx * 4 + 1] = RngRange(-range, range);
                    otherObj = D_80077750[idx]->data;
                    otherObj->props.scale = 0x30;
                    otherObj->props.axisScale[0] = 0x30;
                    otherObj->props.axisScale[1] = 0x30;
                    otherObj->props.axisScale[2] = 0x30;
                    otherObj->props.axisScaleTarget[0] = 0x30;
                    otherObj->props.axisScaleTarget[1] = 0x30;
                    otherObj->props.axisScaleTarget[2] = 0x30;
                    otherObj->flags.half[0] |= 0x100;
                    otherObj->props.flags &= ~0x80;
                }
            }
            if (D_80077784 == 0) {
                D_80077784 = (RngNext() & 0x10) + 0x10;
            }
        }
    }
    if (D_80077B00 == idx) {
        delta = (0x514 - z) >> 4;
        if (delta < D_80077824) {
            D_8007BF40[2] += D_80077824;
        } else {
            D_8007BF40[2] += delta;
            D_80077BC0 = (z < 0x5DC) ? 2 : 1;
        }
    }
    obj->props.rot[2].angle += D_80077834[idx]->unk8;
    obj->pathState.x = (D_80077C08[0] + D_8007BF40[0] + D_80077A6C) << 12;
    obj->pathState.y = (D_80077C08[1] + D_8007BF40[1] + D_80077A70) << 12;
    obj->pathState.z = (D_80077C08[2] + z) << 12;
    if (obj->pathState.z < (s32)0xFF000000) {
        D_80077764 = idx;
    }
    other = D_80077750[idx];
    if (other != NULL) {
        node = other->sprite;
        otherObj = other->data;
        if (node != NULL && (node->sprite->flags & SPRITE_SCREEN)) {
            otherObj->flags.half[0] |= ENTITY_REMOVE;
            D_80077750[idx] = NULL;
        } else {
            otherObj->pathState.x = (D_80077C08[0] + D_8007BF40[0] +
                                     D_80077A04[idx * 4] + D_80077A6C)
                                    << 12;
            otherObj->pathState.y = (D_80077C08[1] + D_8007BF40[1] +
                                     D_80077A04[idx * 4 + 1] + D_80077A70)
                                    << 12;
            otherObj->pathState.z = (D_80077C08[2] + z) << 12;
        }
    }
    if (z < D_8007C828.unk8 + 0x2A0 && D_8007C828.unk8 - 0x2A0 < z) {
        D_8007C828.unk38 = idx;
        val = D_80077834[idx]->unk0;
        if (D_8007C828.unk24 != val) {
            scaled = (val * 0xB5) >> 8;
            D_8007C828.unk24 = val;
            D_8007C828.unk28 = scaled;
            if (scaled > 0) {
                D_8007C828.unk2C = ((val - scaled) << 12) / scaled;
                D_8007C828.unk30 = (scaled << 12) / (val - scaled);
            }
        }
    }
    if (z < D_8007F630.unk8 + 0x2A0 && D_8007F630.unk8 - 0x2A0 < z) {
        D_8007F630.unk38 = idx;
        val = D_80077834[idx]->unk0;
        if (D_8007F630.unk24 != val) {
            scaled = (val * 0xB5) >> 8;
            D_8007F630.unk24 = val;
            D_8007F630.unk28 = scaled;
            if (scaled > 0) {
                D_8007F630.unk2C = ((val - scaled) << 12) / scaled;
                D_8007F630.unk30 = (scaled << 12) / (val - scaled);
            }
        }
    }
    if (D_80077AF0[idx] != D_80077834[idx]->unk2) {
        func_8003C174(ent, D_80077834[idx]->unk2, D_80077AF0[idx]);
        D_80077AF0[idx] = D_80077834[idx]->unk2;
    }
    if (D_80077834[idx]->unk2 < 0) {
        obj->flags.half[0] |= 4;
    } else {
        obj->flags.half[0] &= ~4;
    }
}
