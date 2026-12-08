// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "main.h"
#include "tiles.h"

s32 func_80016128(void) {
    Entity* obj;
    EntityData* objData;
    D_8007768C_Node* spawn;
    Entity* actor;
    EntityData* actorData;
    EntityData* player;
    Entity* found;
    func_80019718_Out* cam;
    D_800779AC_Data* state;
    s32 flags;
    s32 value;

    if (D_8007B350.vars.unk308 == 0) {
        if (D_8006A444[0] == 0) {
            D_8006A444[0] = 1;
            if (D_8007B350.vars.unk104 != 0) {
                D_8007B350.vars.unk104 = 0;
            } else {
                D_8007B350.vars.unk104 = 1;
            }
        }
        if (D_8006A468[0] == 0) {
            D_8006A468[0] = 1;
            obj = func_80028F50(D_80077938, 0x25, 1);
            if (obj != NULL) {
                D_8007B350.vars.unkF4 += 10;
                objData = obj->data;
                objData->unk2CC.unk24 -= 0x320000;
            }
        }
        if (D_8006A48C[0] == 0) {
            D_8006A48C[0] = 1;
            obj = func_80028F50(D_80077938, 0x25, 2);
            if (obj != NULL) {
                D_8007B350.vars.unkF8 += 10;
                objData = obj->data;
                objData->unk2CC.unk24 -= 0x320000;
            }
        }
        if (D_8006A4B0[0] == 0 && D_800777E0 != 0) {
            D_8006A4B0[0] = 1;
            D_800777E0->unk190.unk32 += 999;
        }
        if (D_8006A4D4[0] == 0) {
            D_8006A4D4[0] = 1;
            func_800522A4(10000);
        }
        if (D_8006A4F8[0] == 0) {
            D_8006A4F8[0] = 1;
            if (D_800777E0 != NULL) {
                actor = func_8002AA08(5, 100, 0);
                if (actor == NULL) {
                    spawn = func_8004C414(100);
                    if (spawn != NULL) {
                        actor = func_80028B98(spawn->unkC, spawn->unkE);
                        if (actor != NULL) {
                            spawn->unk8 = actor;
                            actorData = actor->data;
                            actorData->unk3E0 = spawn;
                            actorData->unk4.half[0] |= 0x80;
                            actorData->unk3E8 = spawn->unk18;
                            actorData->unk3EA = spawn->unk1A;
                            actorData->unk3EC = spawn->unk1C;
                            actorData->unk3EE = spawn->unk1E;
                            if ((spawn->unk10 & 1) && spawn->unk12 >= 0) {
                                actorData->unk190.unk0 |= 0x80;
                                func_800188E8(&actorData->unk2CC, spawn->unk12,
                                              spawn->unk14, spawn->unk16);
                                actor->unk18.t[0] = actorData->unk2CC.unk20;
                                actor->unk18.t[2] = actorData->unk2CC.unk28;
                            } else {
                                actorData->unk190.unk0 &= ~0x80;
                                value = spawn->unk20 << 12;
                                actor->unk18.t[0] = value;
                                actorData->unk2CC.unk20 = value;
                                value = spawn->unk28 << 12;
                                actor->unk18.t[2] = value;
                                actorData->unk2CC.unk28 = value;
                            }
                        }
                    }
                }
                if (actor != NULL) {
                    func_8001BD14(D_80077938, actor, 0);
                }
            }
        }
        if (D_8006A51C[0] == 0) {
            D_8006A51C[0] = 1;
            D_8007B350.vars.unk18 = 0xFF;
        }
        if (D_8007B350.vars.unkC8 & 2) {
            func_8002211C();
        }
        if (D_8007B350.vars.unkC8 & 0x4000) {
            func_80022210();
        }
        player = NULL;
        D_8007795C = func_80055194();
        found = func_80039B08();
        if (found != NULL) {
            player = found->data;
            if (player != NULL) {
                D_8007748C = &player->unk2CC;
                if (D_8007B350.vars.unk308 == 0) {
                    func_80019718(player, &D_8007F6B0, D_800778A8 | 2);
                }
                state = D_800779AC->data;
                flags = D_8007F6B0.unk0;
                state->unk0 = flags;
                if (player->unk4.half[0] & 0x20) {
                    state->unk0 = flags | 1;
                }
                state->unkC = D_8007F6B0.unk4 << 12;
                state->unk10 = D_8007F6B0.unk8 << 12;
                state->unk14 = D_8007F6B0.unkC << 12;
                if (state->unk0 & 4) {
                    state->unk18 = 0;
                    state->unk1C = 0;
                    state->unk20 = 0;
                } else {
                    state->unk18 = D_8007F6B0.unk10 << 12;
                    state->unk1C = D_8007F6B0.unk14 << 12;
                    state->unk20 = D_8007F6B0.unk18 << 12;
                }
                cam = &D_8007F6B0;
                state->unk4 = cam->unk1C;
                state->unk6 = cam->unk1E;
                state->unkA = cam->unk3C;
            }
        }
        func_80021520(D_800779AC);
        D_8007795C = func_800551B8(D_8007795C);
        D_800777E4 = func_80055194();
        func_8004BB54(D_8007768C);
        D_800777E4 = func_800551B8(D_800777E4);
        D_8007B350.vars.unkE8 = D_80077864;
        D_80077878 = func_80055194();
        func_80024CFC();
        D_80077878 = func_800551B8(D_80077878);
        D_80077A30 = func_80055194();
        func_80018CB4();
        D_80077A30 = func_800551B8(D_80077A30);
        D_80077A10 = func_80055194();
        func_8004B0F4();
        D_80077A10 = func_800551B8(D_80077A10);
        D_80077AB8 = func_80055194();
        func_8001712C();
        D_80077AB8 = func_800551B8(D_80077AB8);
        D_80077778 = func_80055194();
        func_80017BB0();
        D_80077778 = func_800551B8(D_80077778);
        D_80077780 = func_80055194();
        func_80018554();
        D_80077780 = func_800551B8(D_80077780);
        D_80077A4C = func_80055194();
        func_80024C8C();
        D_80077A4C = func_800551B8(D_80077A4C);
        D_80077988 = func_80055194();
        func_80024FD0();
        D_80077988 = func_800551B8(D_80077988);
        D_80077BE4 = func_80055194();
        func_8004E9A8();
        D_80077BE4 = func_800551B8(D_80077BE4);
        D_8007781C = func_80055194();
        func_800291EC();
        D_8007781C = func_800551B8(D_8007781C);
        D_80077874 = func_80055194();
        if (!(D_8007B350.vars.unkC8 & 0x20)) {
            func_80053C40();
            func_80053B28();
        }
        D_80077874 = func_800551B8(D_80077874);
    } else {
        player = NULL;
        found = func_80039B08();
        if (found != NULL) {
            player = found->data;
        }
        func_8004B1BC();
        func_8001608C();
    }
    if (D_8007754C == 6 && (g_LogicFrameCount & 0x10)) {
        func_800150B0(200, 40, 91, D_8007B350.vars.unk64);
    }
    func_80015DC8();
    if (!(D_8007B350.vars.unkC8 & 0x20)) {
        func_80052604();
        func_80052C68();
    }
    if (D_8007B350.vars.unkC8 & 0x200) {
        func_8003BFE8();
        func_80053B28();
        func_80052C68();
    }
    D_800778B4 = func_80055194();
    BgLayersDraw();
    if (D_8007B350.vars.unk308 == 0 && g_ScreenFeedbackBlend != -2) {
        ScreenFeedbackPulseDraw();
    }
    D_800778B4 = func_800551B8(D_800778B4);
    D_800778B0 = func_80055194();
    if (player != NULL) {
        D_80077800 = 0;
        func_8001A120(&player->unk2CC);
        D_80077B64 = D_80077800;
    }
    D_800778B0 = func_800551B8(D_800778B0);
    D_800779D8 = func_80055194();
    D_80077800 = 0;
    func_8001B59C();
    func_8002639C();
    D_80077B30 = D_80077800;
    D_800779D8 = func_800551B8(D_800779D8);
    if (D_8007B350.vars.unk308 == 0) {
        D_80077BD4 = func_80055194();
        if (D_8007B350.vars.unkC8 & 1) {
            func_80052000();
        }
        if (D_8007B350.vars.unkC8 & 0x40) {
            func_80052108();
        }
        D_80077BD4 = func_800551B8(D_80077BD4);
    }
    return 1;
}
