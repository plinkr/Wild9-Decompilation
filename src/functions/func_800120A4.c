// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_800120A4(void) {
    s32 value;
    s32 mode;

    if (D_8007B350.vars.unk110 == 0 && D_8007B350.vars.unk5C == 0 &&
        D_8007B350.vars.unk30 == 0) {
        if (D_8007B350.vars.unk304 == 1 || D_8007B350.vars.unk304 < 0) {
            func_80011F2C();
            D_8007B350.vars.unk304 *= 2;
            goto check_state;
        }
    } else if (D_8007B350.vars.unk304 < 0) {
        goto check_state;
    }
    value = D_8007B350.vars.unk304;
    if (value >= 2 && !(D_8007B350.vars.unk308 & 1) &&
        (D_8007C788[0].unk4 & 0x500000)) {
        if ((D_8007B350.vars.unk304 = value - 2) == 0) {
            func_80011F94();
        }
    }

check_state:
    if ((u32)(D_8007B350.vars.unk44 - 2) < 2) {
        D_80077478 = 1;
    }
    if (D_80077478 > 0 && D_8007B350.vars.unk5C == 0 &&
        D_8007B350.vars.unk110 == 0 && D_8007B350.vars.unk30 == 0) {
        D_80077478--;
        if (D_80077478 != 0) {
            return;
        }
        D_800776DC = 0;
        D_800776D0 = 0;
        D_800776D4 = 0;
        D_800776D8 = 0;
        func_80011FDC();
    } else if (
        D_80077478 != 0 && !(D_8007B350.vars.unkC8 & 0x10) &&
        (D_8007C788[0].unk4 & 0x20000000) && D_8007B350.vars.unk110 == 0 &&
        D_8007B350.vars.unk5C == 0 && D_8007B350.vars.unk30 == 0) {
        D_80077478 = 2;
    }
    if (D_80077478 != 0) {
        return;
    }

    mode = D_8007B350.vars.unk44;
    if (mode == 2) {
        func_80032120(0x19, 0x3C, 0x10E, 0x42, 2);
        switch (D_8007B350.vars.unk64) {
        case 0:
            func_80025E3C(D_80068450, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_80068474, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068490, 0x23, 0x70, 8, 0x56);
            break;
        case 1:
            func_80025E3C(D_800684AC, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_800684CC, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_800684E8, 0x23, 0x70, 8, 0x56);
            break;
        case 3:
            func_80025E3C(D_80068504, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_8006852C, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068540, 0x23, 0x62, 8, 0x56);
            func_80025E3C(D_80068560, 0x23, 0x70, 8, 0x56);
            break;
        case 4:
            func_80025E3C(D_80068570, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_80068594, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_800685B0, 0x23, 0x70, 8, 0x56);
            break;
        default:
            func_80025E3C(D_800685D8, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_800685F4, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068618, 0x23, 0x70, 8, 0x56);
            break;
        }
    } else if (mode == 3) {
        func_80032120(0x19, 0x3C, 0x10E, 0x42, 2);
        switch (D_8007B350.vars.unk64) {
        case 0:
            func_80025E3C(D_80068640, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_80068474, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068490, 0x23, 0x70, 8, 0x56);
            break;
        case 1:
            func_80025E3C(D_8006865C, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_800684CC, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_800684E8, 0x23, 0x70, 8, 0x56);
            break;
        case 3:
            func_80025E3C(D_8006867C, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_8006869C, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068540, 0x23, 0x62, 8, 0x56);
            func_80025E3C(D_80068560, 0x23, 0x70, 8, 0x56);
            break;
        case 4:
            func_80025E3C(D_800686AC, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_800686D0, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_800685B0, 0x23, 0x70, 8, 0x56);
            break;
        default:
            func_80025E3C(D_800686E0, 0x23, 0x46, 8, 0x56);
            func_80025E3C(D_80068704, 0x23, 0x54, 8, 0x56);
            func_80025E3C(D_80068618, 0x23, 0x70, 8, 0x56);
            break;
        }
    } else {
        if (D_8007B350.vars.unkC8 & 0x10) {
            goto quit;
        }
        if (D_800776DC != 0) {
            D_800776DC--;
            if (D_800776DC == 0) {
                func_80012F28();
            }
        }
        if (D_800776DC == 0) {
            func_80032120(0x78, 0x28, 0x5A, 0x64, 2);
        }
        switch (D_800776D4) {
        case 0:
            if (D_800776DC == 0) {
                func_800150B0(0x82, 0x32, 0x26, D_8007B350.vars.unk64);
                func_800150B0(0x96, 0x5A, 0x26, 0xF);
            }
            if (D_8007C788[0].unk4 & 0x10000000) {
                func_8004F5F4(0x2E, 0x3FFF, 0x40, 1);
                D_800776D4 = 1;
            }
            break;
        case 1:
            if (D_8007C788[0].unk4 & 0x30000) {
                func_8004F5F4(0x2D, 0x3FFF, 0x40, 1);
            }
            if (D_8007C788[0].unk4 & 0x10000) {
                D_800776D8--;
                if (D_800776D8 < 0) {
                    D_800776D8 = 1;
                }
            }
            if (D_8007C788[0].unk4 & 0x20000) {
                D_800776D8++;
                if (D_800776D8 >= 2) {
                    D_800776D8 = 0;
                }
            }
            if (D_8007C788[0].unk4 & 0x400000) {
                func_8004F5F4(0x2E, 0x3FFF, 0x40, 1);
                if (D_800776D8 != 1) {
                    goto quit;
                }
                D_800776D4 = 2;
            }
            if (D_800776DC == 0) {
                if (!(D_800776D0 & 8)) {
                    if (D_800776D8 == 0) {
                        func_800150B0(0x87, 0x44, 0x26, 0x10);
                    } else if (D_800776D8 == 1) {
                        func_800150B0(0x88, 0x50, 0x26, 0x10);
                    }
                }
                func_800150B0(0x82, 0x32, 0x26, D_8007B350.vars.unk64 + 5);
                func_800150B0(0x96, 0x5A, 0x26, 0xF);
            }
            break;
        case 2:
            if (D_8007B350.vars.unk110 == 0) {
                if (D_8007C788[0].unk4 & 0x30000) {
                    func_8004F5F4(0x2D, 0x3FFF, 0x40, 1);
                    D_800776D8 ^= 1;
                }
                if (D_8007B350.vars.unk110 == 0 &&
                    (D_8007C788[0].unk4 & 0x400000)) {
                    func_8004F5F4(0x2E, 0x3FFF, 0x40, 1);
                    if (D_800776D8 != 0) {
                        goto quit;
                    }
                    D_8007B350.vars.unk50 = -1;
                    D_8007B350.vars.unk110 = 1;
                    D_8007B350.vars.unk4 = 0x29;
                    D_8007B350.vars.unk48 = 0;
                }
            }
            if (D_800776DC == 0) {
                if (!(D_800776D0 & 8) || D_8007B350.vars.unk110 != 0) {
                    if (D_800776D8 == 0) {
                        func_800150B0(0x87, 0x44, 0x26, 0x10);
                    } else if (D_800776D8 == 1) {
                        func_800150B0(0x88, 0x50, 0x26, 0x10);
                    }
                }
                func_800150B0(0x82, 0x32, 0x26, D_8007B350.vars.unk64 + 10);
                func_800150B0(0x96, 0x5A, 0x26, 0xF);
            }
            break;
        }
        D_800776D0++;
        if (D_8007B350.vars.unk110 == 0 && (D_8007C788[0].unk4 & 0x20000000)) {
            goto quit;
        }
    }
    return;

quit:
    func_80012048();
    D_80077478 = -1;
}
