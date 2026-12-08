// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"

// Edits the object's own spawn point; mode 10 gives it one (func_8004C334)
// and fills it as mode 0 does.
s32 func_8003947C(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    u8 mode;
    u16 value;
    EntityData* data;
    D_8007768C_Node* node;

    SCRIPT_READ8(mode);
    value = func_8003BF24_inline();
    data = ent->data;
    if (mode == 10) {
        if (data->unk3E0 != NULL) {
            return 1;
        }
        func_8004C334(ent);
        mode = 0;
    }
    node = data->unk3E0;
    if (node != NULL) {
        switch (mode) {
        case 0:
            node->unk12 = data->pathState.pathIndex;
            node->unk14 = data->pathState.point;
            node->unk16 = data->pathState.step;
            node->unk20 =
                (ent->matrix.t[0] - data->props.velocity[0].unk1C) >> 12;
            node->unk24 =
                (ent->matrix.t[1] - data->props.velocity[1].unk1C) >> 12;
            node->unk28 =
                (ent->matrix.t[2] - data->props.velocity[2].unk1C) >> 12;
            break;
        case 1:
            node->unkE = value;
            break;
        case 2:
            node->unkC = value;
            break;
        case 3:
            data->unk3E8 = value;
            node->unk18 = value;
            break;
        case 4:
            data->unk3EA = value;
            node->unk1A = value;
            break;
        case 5:
            data->unk3EC = value;
            node->unk1C = value;
            break;
        case 6:
            data->unk3EE = value;
            node->unk1E = value;
            break;
        case 7:
            node->unk2C = ctx->unk8[value];
            break;
        case 8:
            node->unk2E = ctx->unk8[value];
            break;
        case 9:
            node->unk10 |= 4;
            break;
        case 11:
            node->unk10 &= ~1;
            break;
        case 12:
            node->unk10 |= 1;
            break;
        case 13:
            node->unk10 |= 0x20;
            break;
        case 14:
            node->unk10 |= 0x40;
            break;
        }
    }
    return 1;
}
