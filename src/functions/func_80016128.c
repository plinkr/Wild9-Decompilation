// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_80016128(void) {
    u8* obj;
    u8* spawn;
    u8* actor;
    u8* actorData;
    u8* player;
    u8* found;
    u8* cam;
    u8* state;
    s32 flags;
    s32 value;

    if (D_8007B350[0x308 / 4] == 0) {
        if (D_8006A444[0] == 0) {
            D_8006A444[0] = 1;
            if (D_8007B350[0x104 / 4] != 0) {
                D_8007B350[0x104 / 4] = 0;
            } else {
                D_8007B350[0x104 / 4] = 1;
            }
        }
        if (D_8006A468[0] == 0) {
            D_8006A468[0] = 1;
            obj = func_80028F50(D_80077938, 0x25, 1);
            if (obj != NULL) {
                D_8007B350[0xF4 / 4] += 10;
                M2C_FIELD(M2C_FIELD(obj, u8**, 0x10), s32*, 0x2F0) +=
                    0xFFCE0000;
            }
        }
        if (D_8006A48C[0] == 0) {
            D_8006A48C[0] = 1;
            obj = func_80028F50(D_80077938, 0x25, 2);
            if (obj != NULL) {
                D_8007B350[0xF8 / 4] += 10;
                M2C_FIELD(M2C_FIELD(obj, u8**, 0x10), s32*, 0x2F0) +=
                    0xFFCE0000;
            }
        }
        if (D_8006A4B0[0] == 0 && D_800777E0 != 0) {
            D_8006A4B0[0] = 1;
            M2C_FIELD(D_800777E0, u16*, 0x1C2) += 999;
        }
        if (D_8006A4D4[0] == 0) {
            D_8006A4D4[0] = 1;
            func_800522A4(10000);
        }
        if (D_8006A4F8[0] == 0) {
            D_8006A4F8[0] = 1;
            if (D_800777E0 != 0) {
                actor = func_8002AA08(5, 100, 0);
                if (actor == NULL) {
                    spawn = func_8004C414(100);
                    if (spawn != NULL) {
                        actor = func_80028B98(M2C_FIELD(spawn, u16*, 0xC),
                                              M2C_FIELD(spawn, u16*, 0xE));
                        if (actor != NULL) {
                            M2C_FIELD(spawn, u8**, 0x8) = actor;
                            actorData = M2C_FIELD(actor, u8**, 0x10);
                            M2C_FIELD(actorData, u8**, 0x3E0) = spawn;
                            M2C_FIELD(actorData, u16*, 0x4) |= 0x80;
                            M2C_FIELD(actorData, u16*, 0x3E8) =
                                M2C_FIELD(spawn, u16*, 0x18);
                            M2C_FIELD(actorData, u16*, 0x3EA) =
                                M2C_FIELD(spawn, u16*, 0x1A);
                            M2C_FIELD(actorData, u16*, 0x3EC) =
                                M2C_FIELD(spawn, u16*, 0x1C);
                            M2C_FIELD(actorData, u16*, 0x3EE) =
                                M2C_FIELD(spawn, u16*, 0x1E);
                            if ((M2C_FIELD(spawn, u16*, 0x10) & 1) &&
                                M2C_FIELD(spawn, s16*, 0x12) >= 0) {
                                M2C_FIELD(actorData, s32*, 0x190) |= 0x80;
                                func_800188E8(actorData + 0x2CC,
                                              M2C_FIELD(spawn, s16*, 0x12),
                                              M2C_FIELD(spawn, s16*, 0x14),
                                              M2C_FIELD(spawn, s16*, 0x16));
                                M2C_FIELD(actor, s32*, 0x2C) =
                                    M2C_FIELD(actorData, s32*, 0x2EC);
                                M2C_FIELD(actor, s32*, 0x34) =
                                    M2C_FIELD(actorData, s32*, 0x2F4);
                            } else {
                                M2C_FIELD(actorData, s32*, 0x190) &= ~0x80;
                                value = M2C_FIELD(spawn, s32*, 0x20) << 12;
                                M2C_FIELD(actor, s32*, 0x2C) = value;
                                M2C_FIELD(actorData, s32*, 0x2EC) = value;
                                value = M2C_FIELD(spawn, s32*, 0x28) << 12;
                                M2C_FIELD(actor, s32*, 0x34) = value;
                                M2C_FIELD(actorData, s32*, 0x2F4) = value;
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
            D_8007B368[0] = 0xFF;
        }
        if (D_8007B350[0xC8 / 4] & 2) {
            func_8002211C();
        }
        if (D_8007B350[0xC8 / 4] & 0x4000) {
            func_80022210();
        }
        player = NULL;
        D_8007795C = func_80055194();
        found = func_80039B08();
        if (found != NULL) {
            player = M2C_FIELD(found, u8**, 0x10);
            if (player != NULL) {
                D_8007748C = player + 0x2CC;
                if (D_8007B350[0x308 / 4] == 0) {
                    func_80019718(player, D_8007F6B0, D_800778A8 | 2);
                }
                state = M2C_FIELD(D_800779AC, u8**, 0x10);
                flags = D_8007F6B0[0];
                M2C_FIELD(state, s32*, 0) = flags;
                if (M2C_FIELD(player, u16*, 4) & 0x20) {
                    M2C_FIELD(state, s32*, 0) = flags | 1;
                }
                M2C_FIELD(state, s32*, 0xC) = D_8007F6B0[1] << 12;
                M2C_FIELD(state, s32*, 0x10) = D_8007F6B0[2] << 12;
                M2C_FIELD(state, s32*, 0x14) = D_8007F6B0[3] << 12;
                if (M2C_FIELD(state, s32*, 0) & 4) {
                    M2C_FIELD(state, s32*, 0x18) = 0;
                    M2C_FIELD(state, s32*, 0x1C) = 0;
                    M2C_FIELD(state, s32*, 0x20) = 0;
                } else {
                    M2C_FIELD(state, s32*, 0x18) = D_8007F6B0[4] << 12;
                    M2C_FIELD(state, s32*, 0x1C) = D_8007F6B0[5] << 12;
                    M2C_FIELD(state, s32*, 0x20) = D_8007F6B0[6] << 12;
                }
                cam = (u8*)D_8007F6B0;
                M2C_FIELD(state, u16*, 4) = M2C_FIELD(cam, u16*, 0x1C);
                M2C_FIELD(state, u16*, 6) = M2C_FIELD(cam, u16*, 0x1E);
                M2C_FIELD(state, u16*, 0xA) = M2C_FIELD(cam, u16*, 0x3C);
            }
        }
        func_80021520(D_800779AC);
        D_8007795C = func_800551B8(D_8007795C);
        D_800777E4 = func_80055194();
        func_8004BB54(D_8007768C);
        D_800777E4 = func_800551B8(D_800777E4);
        D_8007B350[0xE8 / 4] = D_80077864;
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
        if (!(D_8007B350[0xC8 / 4] & 0x20)) {
            func_80053C40();
            func_80053B28();
        }
        D_80077874 = func_800551B8(D_80077874);
    } else {
        player = NULL;
        found = func_80039B08();
        if (found != NULL) {
            player = M2C_FIELD(found, u8**, 0x10);
        }
        func_8004B1BC();
        func_8001608C();
    }
    if (D_8007754C == 6 && (D_8007755C & 0x10)) {
        func_800150B0(200, 40, 91, D_8007B3B4[0]);
    }
    func_80015DC8();
    if (!(D_8007B350[0xC8 / 4] & 0x20)) {
        func_80052604();
        func_80052C68();
    }
    if (D_8007B350[0xC8 / 4] & 0x200) {
        func_8003BFE8();
        func_80053B28();
        func_80052C68();
    }
    D_800778B4 = func_80055194();
    func_80014CF0();
    if (D_8007B350[0x308 / 4] == 0 && D_80077A74 != -2) {
        func_80011B2C();
    }
    D_800778B4 = func_800551B8(D_800778B4);
    D_800778B0 = func_80055194();
    if (player != NULL) {
        D_80077800 = 0;
        func_8001A120(player + 0x2CC);
        D_80077B64 = D_80077800;
    }
    D_800778B0 = func_800551B8(D_800778B0);
    D_800779D8 = func_80055194();
    D_80077800 = 0;
    func_8001B59C();
    func_8002639C();
    D_80077B30 = D_80077800;
    D_800779D8 = func_800551B8(D_800779D8);
    if (D_8007B350[0x308 / 4] == 0) {
        D_80077BD4 = func_80055194();
        if (D_8007B350[0xC8 / 4] & 1) {
            func_80052000();
        }
        if (D_8007B350[0xC8 / 4] & 0x40) {
            func_80052108();
        }
        D_80077BD4 = func_800551B8(D_80077BD4);
    }
    return 1;
}
