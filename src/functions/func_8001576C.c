// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001576C(void) {
    RECT rect;
    D_80069E1C_Entry* level;
    s32* offsets;
    s32 i;
    u8* buf;
    Entity* ent;

    D_8007B350.vars.unk34 = D_8007B350.vars.unk4;
    D_8007B350.vars.unk4 = 0x29;
    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    if (D_8007B350.vars.unk34 >= 45) {
        return 0;
    }
    level = &D_80069E1C[D_8007B350.vars.unk34];
    if (level->unk18 & 4) {
        D_8007B350.vars.unk48 = 2;
    }
    rect.x = 0x200;
    rect.y = 0;
    rect.w = 0x200;
    rect.h = 0x200;
    ClearImage(&rect, 0, 0, 0xFF);
    rect.x = 0;
    rect.y = 0xF0;
    rect.w = 0x200;
    rect.h = 0x10;
    ClearImage(&rect, 0, 0, 0xFF);
    rect.y += 0x100;
    ClearImage(&rect, 0, 0, 0xFF);
    func_8001ED9C((level->unk18 & 1) ? 0x200 : 0x140, 0xF0, 0x10);
    if (level->unk0[0] == 0) {
        return 0;
    }
    DrawSync(0);
    func_800131E8();
    func_8004EE24();
    func_8001E5BC();
    func_8001ED60();
    func_80020A20();
    func_80028840((level->unk18 & 0x20) ? 0x3C : 0x32);
    func_8001F0D4();
    func_8001F660();
    func_8001FB68();
    func_8002AA78();
    func_80018984();
    func_8004B250();
    func_80026150();
    func_80026338();
    func_80027944(0x100);
    offsets = func_8001CEE4(D_800688A0, NULL, 0);
    while ((i = func_8001D1B4()) == 0) {
    }
    if (i < 0) {
        goto fail;
    }
    for (i = 0; i < 6; i++) {
        if (level->unk0[i] == 0) {
            continue;
        }
        if (level->unk0[i] == 0x17) {
            switch (D_8007B350.vars.unk64) {
            case 2:
                func_8001FB98(D_800688AC, offsets, 0x17);
                break;
            case 4:
                func_8001FB98(D_800688AC, offsets, 0x18);
                break;
            case 3:
                func_8001FB98(D_800688AC, offsets, 0x19);
                break;
            case 0:
                func_8001FB98(D_800688AC, offsets, 0x1A);
                break;
            case 1:
                func_8001FB98(D_800688AC, offsets, 0x1B);
                break;
            }
        } else if (level->unk0[i] == -2) {
            switch (D_8007B350.vars.unk64) {
            case 2:
                func_8001FB98(D_800688AC, offsets, 0x7B);
                break;
            case 4:
                func_8001FB98(D_800688AC, offsets, 0x7C);
                break;
            case 3:
                func_8001FB98(D_800688AC, offsets, 0x7D);
                break;
            case 0:
                func_8001FB98(D_800688AC, offsets, 0x7E);
                break;
            case 1:
                func_8001FB98(D_800688AC, offsets, 0x7F);
                break;
            }
        } else if (func_8001FB98(D_800688AC, offsets, level->unk0[i]) == 0) {
            return 0;
        }
    }
    buf = NULL;
    if (D_8007754C == 2) {
        buf = func_8001D04C(D_800688AC, offsets, level->unkC[5]);
        if (buf == NULL) {
            goto clear;
        }
        while ((i = func_8001D1B4()) == 0) {
        }
        if (i < 0) {
        clear:
            D_8007754C = 0;
        fail:
            func_8001EA44(offsets);
            return 0;
        }
    }
    func_8001D878((D_80077B84_Entry*)buf);
    func_80025728(500);
    ent = func_80028B98(1, 0);
    if (ent != NULL) {
        func_8004B070(ent->data);
    }
    if (D_80077938 == NULL) {
        D_80077938 = func_80028B98(2, 0);
        if (D_80077938 != NULL) {
            D_800777E0 = D_80077938->data;
            func_800188E8(&D_800777E0->unk2CC, 0, 0, 0);
        }
    }
    if (D_800777E0 != NULL) {
        // The 12 words from unk160 on.
        for (i = 11; i >= 0; i--) {
            (&D_800777E0->unk160)[i] = 0;
        }
    }
    if (D_8007B350.vars.unkC8 & 1) {
        func_80051EC0();
    }
    if (D_8007B350.vars.unkC8 & 4) {
        func_80028B98(0x65, 0);
    }
    if (D_800777E0 != NULL) {
        u8 unkC;
        s16 unkE;
        s16 unk10;

        func_80019718(D_800777E0, &D_8007F6B0, 1);
        unkC = D_800777E0->unk2CC.unkC;
        unkE = D_800777E0->unk2CC.unkE;
        unk10 = D_800777E0->unk2CC.unk10;
        D_8007789C[0] = unkC;
        D_80077B10[0] = unkE;
        D_80077918[0] = unk10;
    }
    func_800521DC();
    D_800779AC = func_8002142C();
    D_8007F6B0.unk0 = D_8007B350.vars.unk328;
    D_80077510 = D_80081258.unk1C;
    D_8007F6B0.unk24 = 0;
    D_8007F6B0.unk28 = 0;
    D_8007F6B0.unk2C = 0;
    D_8007F6B0.unk30 = 0;
    D_8007F6B0.unk34 = 0;
    D_8007F6B0.unk38 = 0;
    SetFarColor(D_80069E10[0], D_80069E10[1], D_80069E10[2]);
    SetFogNearFar(D_80077508, D_8007750C, D_80077510);
    rect.x = 0;
    rect.y = 0;
    rect.w = D_80081258.unk0;
    rect.h = 0x1FF;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 0x1FF;
    rect.w = D_80081258.unk0;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
    PutDispEnv(&D_8007D2C0[0].disp);
    func_80055058();
    return 1;
}
