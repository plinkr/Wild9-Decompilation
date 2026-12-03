// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "script.h"

// Restarts one of the object's three scripts at `offset` (0xFFFF stops it);
// if it is the calling script, the stream goes on from there. A macro: as an
// inline function GCC merges the three copies, which the ROM keeps apart.
#define RESTART(script, offset)                                                \
    if ((offset) != 0xFFFF) {                                                  \
        (script).pc = (script).unk4C + (offset);                               \
    } else {                                                                   \
        (script).pc = NULL;                                                    \
    }                                                                          \
    (script).unk58 = 1;                                                        \
    (script).unk5C = NULL;                                                     \
    (script).unk60 = NULL;                                                     \
    if (ctx == &(script)) {                                                    \
        D_8007782C = ctx->pc;                                                  \
    }

s32 func_8003689C(ScriptCtx* ctx) {
    u8 which;
    u16 offset;
    EntityData* data;

    D_8007782C_READ8(which);
    offset = func_8003BEA8_inline();
    data = ctx->unk44->data;
    switch (which) {
    case 0:
        RESTART(data->unk30, offset);
        break;
    case 1:
        RESTART(data->unk94, offset);
        break;
    case 2:
        RESTART(data->unkF8, offset);
        break;
    }
    return 1;
}
