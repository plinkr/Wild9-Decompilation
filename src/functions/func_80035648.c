// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Tests the object's target (EntityData.target) against the operand and
// skips the next instruction when the test fails; op 0 holds when there is no
// valid target.
s32 func_80035648(ScriptCtx* ctx) {
    u8 op = func_8003BE8C_inline();
    s32 value = func_8003BF24_inline();
    EntityData* data = ctx->unk44->data;
    EntityData* other;
    s32 result = 0;

    if (data->target.entity != NULL &&
        (other = data->target.entity->data)->generation ==
            data->target.generation) {
        switch (op) {
        case 0:
            if (data->target.entity == NULL) {
                result = 1;
            }
            break;
        case 1:
            if (data->target.entity != NULL) {
                result = 1;
            }
            break;
        case 10:
            if (data->target.side == -1) {
                result = 1;
            }
            break;
        case 11:
            if (data->target.side == 1) {
                result = 1;
            }
            break;
        case 24:
            if (data->props.unk45 == data->target.side) {
                result = 1;
            }
            break;
        case 25:
            if (data->props.unk45 != data->target.side) {
                result = 1;
            }
            break;
        case 12:
            if ((data->target.heightDiff >> 12) < value) {
                result = 1;
            }
            break;
        case 13:
            if ((data->target.heightDiff >> 12) > value) {
                result = 1;
            }
            break;
        case 14:
            if (other->list == value) {
                result = 1;
            }
            break;
        case 22:
            if (other->list != value) {
                result = 1;
            }
            break;
        case 15:
            if (other->classId == value) {
                result = 1;
            }
            break;
        case 23:
            if (other->classId != value) {
                result = 1;
            }
            break;
        case 27:
            if (other->variant == value) {
                result = 1;
            }
            break;
        case 28:
            if (other->variant != value) {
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
