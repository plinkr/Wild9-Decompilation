// SPDX-License-Identifier: AGPL-3.0-or-later
// https://decomp.me/scratch/9zTq0

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_80011E18(void) {
    DISPENV env;
    s32 buttons;

    env.disp.w = 0x140;
    env.disp.x = 0;
    env.disp.y = 0;
    env.disp.h = 0xF0;
    env.screen.x = 0;
    env.screen.y = 0;
    env.screen.w = 0x100;
    env.screen.h = 0xF0;
    env.isinter = 0;
    env.isrgb24 = 0;
    env.pad0 = 0;
    env.pad1 = 0;

    if (D_8007C788[0].unk4 & 0x80) {
        do {
            VSync(0);
            func_8001DF7C(0);

            buttons = D_8007C788[0].unk4;
            if (buttons & 4) {
                env.disp.x -= 8;
            }
            if (buttons & 8) {
                env.disp.x += 8;
            }
            if (buttons & 1) {
                env.disp.y -= 8;
            }
            if (buttons & 2) {
                env.disp.y += 8;
            }

            PutDispEnv(&env);
        } while (D_8007C788[0].unk4 & 0x80);
    }
}
