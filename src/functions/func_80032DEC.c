// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Reads a byte index from the D_8007782C stream and copies the word it
// selects in the table at ctx + 8.
s32 func_80032DEC(ScriptCtx* ctx) {
    u8 index = *D_8007782C;
    u8* cursor;
    EntityData* target;
    s32 value;

    // !FAKE: storing the cursor back unchanged keeps `index` in a register,
    // so GCC emits the ROM's redundant `andi 0xFF` after the `lbu`.
    cursor = D_8007782C;
    D_8007782C = cursor;
    target = ctx->unk44->data;
    value = ctx->unk8[index];
    D_8007782C++;
    target->unk2C = value;
    return 1;
}
