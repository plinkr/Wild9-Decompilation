// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8004AC80(ScriptCtx* ctx) {
    EntityData* data;
    EntityData* other;
    func_80027E24_Box* box;
    s32 dir;

    data = ctx->unk44->data;
    other = data->unk3D8->data;
    if (D_8007F630.unk64 != 0 || D_8007F630.unk68 != 0) {
        return;
    }
    box = data->unk3DC;
    if (box->unk4 != 1 || other->unk3DC->unk4 != 3) {
        return;
    }
    if (box->unk5 != 4) {
        D_8007F630.unk3C |= 1 << (box->unk5 - 1);
        D_8007F630.unk20 = other;
        return;
    }
    D_80077944 = 1;
    // !FAKE: `dir` first holds the other box's x, which puts both in $v1.
    dir = other->unk3DC->unk8.min[0];
    if (dir > 0) {
        if (dir >= data->unk3DC->unk8.min[0]) {
            dir = 1;
        } else {
            dir = 2;
        }
    } else {
        if (data->unk3DC->unk8.min[0] >= dir) {
            dir = 2;
        } else {
            dir = 1;
        }
    }
    if (other->unk3DC->unk8.min[1] > 0) {
        if (other->unk3DC->unk8.min[1] < data->unk3DC->unk8.min[1]) {
            dir |= 8;
        } else {
            dir |= 4;
        }
    } else if (data->unk3DC->unk8.min[1] < other->unk3DC->unk8.min[1]) {
        dir |= 4;
    } else {
        dir |= 8;
    }
    if (dir & 2) {
        if (D_8007F630.unk10 < 0x40) {
            D_8007F630.unk10 += 0x18;
        }
    } else if (dir & 1) {
        if (D_8007F630.unk10 > -0x40) {
            D_8007F630.unk10 -= 0x18;
        }
    }
    if (dir & 8) {
        if (D_8007F630.unk14 < 0x40) {
            D_8007F630.unk14 += 0x18;
        }
    } else if (dir & 4) {
        if (D_8007F630.unk14 > -0x40) {
            D_8007F630.unk14 -= 0x18;
        }
    }
}
