// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "tiles.h"
#include "actor.h"

void func_8003E950(ScriptCtx* ctx) {
    Entity* ent;
    EntityData* data;

    ent = ctx->unk44;
    data = ent->data;
    if (data->classId == ACTOR_CLASS_WEX) {
        D_80077BF8 = ent;
        switch (D_8007B350.vars.unk300) {
        case 1:
            D_80077A44 = &D_8006F8B4;
            SetFogNearFar(10000, 0x4844, 0x105);
            break;
        case 2:
            D_80077A44 = &D_8006F9A4;
            SetFogNearFar(10000, 0x7530, 0x105);
            break;
        case 3:
            D_80077A44 = &D_8006FA94;
            SetFogNearFar(10000, 0x5C30, 0x105);
            break;
        case 4:
            D_80077A44 = &D_8006FB84;
            SetFogNearFar(0x47E0, 0x7404, 0x105);
            break;
        }
        SetFarColor(0, 0, 0);
        BgColorSet(D_80077A44->unk0, D_80077A44->unk4, D_80077A44->unk8);
        D_80077BAC = 0;
        if (D_80077A44->unk3C == 1) {
            D_80077758 = ActorCreate(0x39, 0);
            if (D_80077A44->unk40 == 0) {
                func_8003C104(D_80077758);
                func_8003C174(D_80077758, 0x13, -1);
                func_8003C174(D_80077758, 0x14, -1);
                func_8003C174(D_80077758, 0x15, -1);
            }
        }
        D_800778E4 = ActorCreate(0x10, 0);
        if (D_80077A44->unk4C == 1) {
            D_80077928 = ActorCreate(0x10, 0);
        }
        func_8003D1C4();
        if (D_80077A44->unk20 == 1) {
            func_8003C67C();
        }
        if (D_80077A44->unk10 == 1) {
            func_8003C7D4();
        }
        if (D_80077A44->unk90 == 1) {
            func_8003D9F8();
        }
        func_8003E5C0();
        D_80077C00 = ActorCreate(0xB6, 2);
        data = D_80077C00->data;
        data->props.flags &= ~0xC0;
        data->flags.half[0] |= 0x100;
    } else {
        data->props.flags &= ~0xC0;
    }
}
