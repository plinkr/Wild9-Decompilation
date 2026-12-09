// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "music.h"

void func_80031CC4(ScriptCtx* ctx) {
    s32 temp_a0;

    temp_a0 = ctx->unk8[4];
    if (temp_a0 < 0) {
        CdMusicStop();
        return;
    }
    CdMusicPlayTrack(temp_a0);
}
