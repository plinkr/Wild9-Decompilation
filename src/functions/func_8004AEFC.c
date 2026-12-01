// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Copies the five words at +0x44..+0x54 from `src` to `dst`.
void func_8004AEFC(ScriptCtx* src, ScriptCtx* dst) {
    dst->unk44 = src->unk44;
    dst->pc = src->pc;
    dst->unk4C = src->unk4C;
    dst->unk50 = src->unk50;
    dst->unk54 = src->unk54;
}
