// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "rng.h"

void func_8003007C(D_80077B14_Node* node) {
    node->unkC.c.r = RngNext() & 0x7F;
    node->unkC.c.g = RngNext() & 0x7F;
    node->unkC.c.b = RngNext() & 0x7F;
    node->unk14 += D_8006E554[(((s32)node >> 4) + g_LogicFrameCount) & 0xF];
    node->unk18 += D_8006E554[(((s32)node >> 4) + g_LogicFrameCount + 8) & 0xF];
}
