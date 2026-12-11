// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "camera.h"

void func_8004DEC8(s32 arg0, void* arg1, s32* arg2) {
    CameraShakeRequest(&arg2[1], -0x2EE, 1);
}
