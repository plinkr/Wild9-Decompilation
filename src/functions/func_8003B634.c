// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "script.h"

s32 func_8003B634(ScriptCtx* ctx) {
    D_8006F0B4_Save header;
    s32 mode;
    s32 index;
    s32 blocks;
    // One local for the card state and every counter: the ROM keeps them all
    // in $v1, and only their merged references outrank the file size.
    s32 i;

    mode = func_8003BE8C_inline();
    index = func_8003BE8C_inline();
    switch (mode) {
    case 0:
        if (D_80077674 == 3) {
            i = 3;
        } else {
            i = func_80055B98();
        }
        switch (i) {
        case 3:
            D_80077674 = func_800559A4(D_80077678, D_8007767C, &header, 8);
            if (D_80077674 == 0) {
                if (header.unk4 != 0) {
                    D_80077674 = 5;
                }
            } else if (D_80077674 == 1 || D_80077674 == 5) {
                i = func_8005663C(D_80077688, D_80080F40);
                blocks = 0;
                for (i--; i >= 0; i--) {
                    blocks += (D_80080F40[i].size + 0x1FFF) / 0x2000;
                }
                if (blocks >= 15) {
                    D_80077674 = 8;
                } else {
                    D_80077674 = 9;
                }
            }
            break;
        case 2:
            D_80077674 = i;
            func_80055B6C(D_8007767C);
            break;
        case 7:
            break;
        default:
            func_80055B6C(D_8007767C);
            break;
        }
        ctx->unk8[index] = D_80077674;
        break;
    case 1:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_800559A4(D_80077678, D_8007767C, &D_8006F0B4, 0x40);
        if (D_80077674 == 0) {
            if (D_8006F0B4.unk4 != 0) {
                D_80077674 = 5;
            } else {
                for (i = 0; i < 12; i++) {
                    D_8007B350.words[i] = D_8006F0B4.unkC[i];
                }
            }
        }
        ctx->unk8[index] = D_80077674;
        break;
    case 2:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_800559A4(D_80077678, D_8007767C, &header, 8);
        if (D_80077674 == 5) {
            D_80077674 = func_80055694(D_80077678, D_8007767C, 0x40);
        } else if (header.unk8 > D_8006F0B4.unk8) {
            D_8006F0B4.unk8 = header.unk8;
        }
        if (D_80077674 != 0) {
            ctx->unk8[index] = D_80077674;
            return 1;
        }
        for (i = 0; i < 12; i++) {
            D_8006F0B4.unkC[i] = D_8007B350.words[i];
        }
        ctx->unk8[index] = D_80077674 =
            func_80055724(D_80077678, D_8007767C, &D_8006F0B4, 0x40);
        break;
    case 3:
        while (func_80055B98() != 6) {
        }
        D_80077674 = func_80055580(D_80077688);
        ctx->unk8[index] = D_80077674 = func_800566BC(D_8007767C);
    case 4:
        D_80077674 = 3;
        break;
    }
    return 1;
}
