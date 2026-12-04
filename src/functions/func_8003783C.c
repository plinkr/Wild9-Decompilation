// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003783C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    D_80077B14_Node* node = ent->unk14;
    u8 mode = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();
    func_80026B20_Sheet* sheet;

    // The ROM tests the node twice: once as read before the stream bytes,
    // once re-read after them (the stores make CSE keep both).
    if (node != NULL && ent->unk14 != NULL) {
        if (mode & 0x80) {
            value = ctx->unk8[value];
        }
        switch (mode & 0x7F) {
        case 0:
            ent->unk14->sprite->unkC = value;
            break;
        case 1:
            ent->unk14->unk38 = value;
            break;
        case 2:
            ent->unk14->unk3A = value;
            break;
        case 3:
            ent->unk14->unk3C = value;
            break;
        case 4:
            ent->unk14->sprite->unk4 = value;
            break;
        case 5:
            ent->unk14->sprite->unk6 = value;
            break;
        case 6:
            ent->unk14->unkC.c.r = value;
            break;
        case 7:
            ent->unk14->unkC.c.g = value;
            break;
        case 8:
            ent->unk14->unkC.c.b = value;
            break;
        case 9:
            ent->unk14->sprite->unk2 = value;
            break;
        case 10:
            ent->unk14->unk14 = value << 12;
            break;
        case 11:
            ent->unk14->unk18 = value << 12;
            break;
        case 12:
            ent->unk14->unk1C = value << 12;
            break;
        case 13:
            sheet = ent->unk14->sprite->unk18;
            if (sheet != NULL && value >= sheet->unk4) {
                value = sheet->unk4 - 1;
            }
            ent->unk14->sprite->unkD = value;
            ent->unk14->sprite->unk0 = value << 8;
            break;
        }
    }
    return 1;
}
