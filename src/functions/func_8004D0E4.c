// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "rng.h"
#include "script.h"

void func_8004D0E4(Entity* ent, EntityData* data, EntityPoint* spot) {
    s32 index;
    s32 base;
    s32 sound;

    index = RngNext() & 3;
    if (index == D_80077694) {
        index = (index + 1) & 3;
    }
    D_80077694 = index;
    // A separate `base`: the ROM adds 3 to the index before the level offset.
    base = index + 3;
    func_8004F5F4(index + 0x82, 0x3FFF, SfxPanFromEntity(&data->mainThread), 1);
    sound = base + D_8007B350.vars.unk3F0 * 4;
    func_8004F5F4(sound, 0x3FFF, SfxPanFromEntity(&data->mainThread), 1);
    if (!(D_8007B350.vars.unkC8 & 0x100) && g_QuakeStrength < 0xC0) {
        g_QuakeStrength = 0xC0;
    }
    func_8001DA34(0, 8, RngRange(0x64, 0x8C));
    D_8007B350.vars.unk130 = 2;
}
