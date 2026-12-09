// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "music.h"

s32 func_8003B9E8(ScriptCtx* ctx) {
    u8 index;

    SCRIPT_READ8(index);
    D_8007B350.vars.musicVolume = ctx->unk8[index];
    CdMusicApplyVolume();
    return 1;
}
