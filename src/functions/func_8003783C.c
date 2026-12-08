// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

s32 func_8003783C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    D_80077B14_Node* node = ent->sprite;
    u8 mode = func_8003BE8C_inline();
    s32 value = func_8003BF48_inline();
    func_80026B20_Sheet* sheet;

    // The ROM tests the node twice: once as read before the stream bytes,
    // once re-read after them (the stores make CSE keep both).
    if (node != NULL && ent->sprite != NULL) {
        if (mode & 0x80) {
            value = ctx->unk8[value];
        }
        switch (mode & 0x7F) {
        case 0:
            ent->sprite->sprite->unkC = value;
            break;
        case 1:
            ent->sprite->unk38 = value;
            break;
        case 2:
            ent->sprite->unk3A = value;
            break;
        case 3:
            ent->sprite->unk3C = value;
            break;
        case 4:
            ent->sprite->sprite->unk4 = value;
            break;
        case 5:
            ent->sprite->sprite->unk6 = value;
            break;
        case 6:
            ent->sprite->unkC.c.r = value;
            break;
        case 7:
            ent->sprite->unkC.c.g = value;
            break;
        case 8:
            ent->sprite->unkC.c.b = value;
            break;
        case 9:
            ent->sprite->sprite->unk2 = value;
            break;
        case 10:
            ent->sprite->unk14 = value << 12;
            break;
        case 11:
            ent->sprite->unk18 = value << 12;
            break;
        case 12:
            ent->sprite->unk1C = value << 12;
            break;
        case 13:
            sheet = ent->sprite->sprite->unk18;
            if (sheet != NULL && value >= sheet->unk4) {
                value = sheet->unk4 - 1;
            }
            ent->sprite->sprite->unkD = value;
            ent->sprite->sprite->unk0 = value << 8;
            break;
        }
    }
    return 1;
}
