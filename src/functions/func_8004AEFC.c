// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_8004AEFC(ScriptCtx* src, ScriptCtx* dst) {
    dst->entity = src->entity;
    dst->pc = src->pc;
    dst->base = src->base;
    dst->unk50 = src->unk50;
    dst->record = src->record;
}
