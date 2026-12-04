// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Tests the object's target (EntityData.unk3B4) against the operand and
// skips the next instruction when the test fails; op 0 holds when there is no
// valid target.
s32 func_80035648(ScriptCtx* ctx) {
    u8 op = func_8003BE8C_inline();
    s32 value = func_8003BF24_inline();
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    s32 result = 0;

    if (data->unk3B4.unk0 != NULL &&
        (other = data->unk3B4.unk0->data)->unk0 == data->unk3B4.unk8) {
        switch (op) {
        case 0:
            if (data->unk3B4.unk0 == NULL) {
                result = 1;
            }
            break;
        case 1:
            if (data->unk3B4.unk0 != NULL) {
                result = 1;
            }
            break;
        case 10:
            if (data->unk3B4.unk18 == -1) {
                result = 1;
            }
            break;
        case 11:
            if (data->unk3B4.unk18 == 1) {
                result = 1;
            }
            break;
        case 24:
            if (data->unk190.unk45 == data->unk3B4.unk18) {
                result = 1;
            }
            break;
        case 25:
            if (data->unk190.unk45 != data->unk3B4.unk18) {
                result = 1;
            }
            break;
        case 12:
            if ((data->unk3B4.unk14 >> 12) < value) {
                result = 1;
            }
            break;
        case 13:
            if ((data->unk3B4.unk14 >> 12) > value) {
                result = 1;
            }
            break;
        case 14:
            if (other->unk8 == value) {
                result = 1;
            }
            break;
        case 22:
            if (other->unk8 != value) {
                result = 1;
            }
            break;
        case 15:
            if (other->unkA == value) {
                result = 1;
            }
            break;
        case 23:
            if (other->unkA != value) {
                result = 1;
            }
            break;
        case 27:
            if (other->unk9 == value) {
                result = 1;
            }
            break;
        case 28:
            if (other->unk9 != value) {
                result = 1;
            }
            break;
        }
    } else if (op == 0) {
        result = 1;
    }
    if (!result) {
        func_8003BF84_inline();
    }
    return 1;
}
