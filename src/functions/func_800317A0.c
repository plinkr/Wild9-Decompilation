// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_800317A0(ScriptCtx* ctx) {
    s32 pos[3];
    s32 vel[3];
    s32 origin[3];
    Entity* ent;
    EntityData* data;
    D_80077B14_Node* node;
    Entity* link;
    func_80043764_Spot* spot;
    func_800306DC_Desc* desc;
    s32* words;
    s32 i;
    s32 id;
    s32 j;
    s32 offset;
    s32 value;
    u8 n;

    ent = ctx->unk44;
    data = ent->data;
    switch ((u8)ctx->unk8[4]) {
    case 0:
        pos[0] = ent->matrix.t[0];
        pos[1] = ent->matrix.t[1];
        pos[2] = ent->matrix.t[2];
        {
            s32 radius;
            s32 angle1;
            s32 angle2;
            s32 value;
            s32 value2;
            s16 cos;
            s32 sin;

            radius = ctx->unk8[5];
            angle1 = ctx->unk8[6];
            angle2 = ctx->unk8[7];
            value = D_8006FE08[angle1 & 0xFFF];
            cos = value;
            sin = value >> 16;
            vel[1] = radius * cos;
            vel[2] = (radius * sin) >> 12;
            value2 = D_8006FE08[angle2 & 0xFFF];
            cos = value2;
            sin = value2 >> 16;
            vel[0] = vel[2] * cos;
            vel[2] = vel[2] * sin;
        }
        node = func_80027B64(7, pos, vel, 0);
        D_80077710 = node;
        if (node != NULL) {
            node->unkC.c.r = 0x80;
            node->unkC.c.unk6 = 0x1E;
            node->unk44 = 0;
            D_80077710->unkC.c.g = 0x80;
            D_80077710->unkC.c.b = 0x80;
            D_80077710->unkC.c.step[0] = 0;
            D_80077710->unkC.c.step[1] = 0;
            D_80077710->unkC.c.step[2] = 0;
            D_80077710->sprite->unk4 = 0x100;
        }
        break;
    case 1:
        if (D_80077710 != NULL) {
            func_80030278(ctx->unk8[5], ctx->unk8[6]);
        }
        break;
    case 2:
        if (D_80077710 != NULL) {
            ctx->unk8[ctx->unk8[6]] = func_8003045C(ctx->unk8[5]);
        }
        break;
    case 3:
        if (D_80077710 != NULL) {
            n = ctx->unk8[5];
            link = ent->parts;
            while (n-- != 0) {
                if (link->next == NULL) {
                    break;
                }
                link = link->next;
            }
            if (link != NULL) {
                D_80077710->unk14 =
                    (link->matrix.t[0] << 12) + data->pathState.x;
                D_80077710->unk18 =
                    (link->matrix.t[1] << 12) + data->pathState.y;
                D_80077710->unk1C =
                    (link->matrix.t[2] << 12) + data->pathState.z;
            }
        }
        break;
    case 4:
        if (D_80077710 != NULL) {
            spot = data->unk334;
            id = ctx->unk8[5];
            for (j = 0; j < data->unk30C[5]; j++, spot++) {
                if (spot->unk0 == id) {
                    D_80077710->unk14 = spot->unk4[0];
                    D_80077710->unk18 = spot->unk4[1];
                    D_80077710->unk1C = spot->unk4[2];
                    break;
                }
            }
        }
        break;
    case 5:
        origin[0] = ent->matrix.t[0];
        origin[1] = ent->matrix.t[1];
        origin[2] = ent->matrix.t[2];
        func_800306DC(
            (func_800306DC_Desc*)(ctx->unk4C + func_8003BEA8()), ent, origin,
            data->props.rot[1].angle + data->pathState.angle + 0x400);
        break;
    case 6:
        offset = func_8003BEA8();
        j = ctx->unk8[5];
        desc = (func_800306DC_Desc*)(ctx->unk4C + offset);
        value = ctx->unk8[6];
        i = j & 0xFF;
        if (i < 0x20) {
            words = desc->u.words;
            words[i * 3 + (j >> 24)] = value;
        } else {
            switch (i) {
            case 0x20:
                desc->unk180 = value;
                break;
            case 0x21:
                desc->unk184 = value;
                break;
            case 0x22:
                desc->unk186 = value;
                break;
            case 0x23:
                desc->unk187 = value;
                break;
            case 0x25:
                desc->unk18C = value;
                break;
            case 0x26:
                desc->unk190 = value;
                break;
            case 0x29:
                desc->unk194 = value;
                break;
            case 0x24:
                desc->unk188 = value;
                break;
            default:
                for (i = 0; i < 0x24; i++) {
                    if (i < 0x20) {
                        for (j = 0; j < 3; j++) {
                            // !FAKE: stands in for a compiled-out debug dump.
                            // A use of j keeps the j loop from being
                            // reversed; the dead compare with 32 leaves the
                            // ROM's hoisted `li v1,32`; empty cases leave no
                            // loop note, so the first beqz slot stays a nop.
                            switch (j) {
                            case 0x20:
                                break;
                            case 0x22:
                            case 0x23:
                                break;
                            }
                        }
                    }
                }
                break;
            }
        }
        break;
    case 7: {
        func_800306DC_Desc* desc2;
        s32 index2;
        s32 value2;

        desc2 = (func_800306DC_Desc*)(ctx->unk4C + func_8003BEA8());
        index2 = ctx->unk8[5];
        if ((index2 & 0xFF) < 0x20) {
            words = desc2->u.words;
            value2 = words[(index2 & 0xFF) * 3 + (index2 >> 24)];
        } else {
            switch (index2 & 0xFF) {
            case 0x20:
                value2 = desc2->unk180;
                break;
            case 0x21:
                value2 = desc2->unk184;
                break;
            case 0x22:
                value2 = desc2->unk186;
                break;
            case 0x23:
                value2 = desc2->unk187;
                break;
            case 0x25:
                value2 = desc2->unk18C;
                break;
            case 0x26:
                value2 = desc2->unk190;
                break;
            case 0x29:
                value2 = desc2->unk194;
                break;
            case 0x24:
                value2 = desc2->unk188;
                break;
            default:
                value2 = 0;
                break;
            }
        }
        ctx->unk8[ctx->unk8[6]] = value2;
        break;
    }
    }
}
