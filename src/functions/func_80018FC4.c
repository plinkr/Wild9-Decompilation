// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

s32 func_80018FC4(func_80019718_State* state, u8 flags) {
    func_80019718_Anim* anim = state->unk4;
    func_80019718_Frame* frame;
    s32 best;
    s32 dist;
    s32 i;

    if (anim == NULL) {
        return 0x7FFFFFFF;
    }
    best = 0x7FFFFFFF;
    if (flags & 1) {
        i = state->unkE;
        frame = &anim->unk4[i];
        for (; i >= 0; frame--, i--) {
            if (frame->unkE < 0xFF) {
                func_8001FD54_Clnk* link = &anim->unk8[frame->unkE];

                if (link->unk0 & 2) {
                    func_80019718_Frame* other =
                        &state->unk0[link->unk2].unk4[link->unk4];

                    dist = other->unk14 - frame->unk14;
                    dist = ABS(dist);
                    if ((state->unk3C >> 3) < dist) {
                        break;
                    }
                }
            }
        }
        if ((flags & 0x80) && i == -1) {
            frame++;
            i = 0;
        }
        if (i >= 0) {
            best = state->unk30 - (frame->unk1C << 12);
            if (best < 0) {
                best = -best;
            }
        }
    }
    if (flags & 2) {
        i = state->unkE + 1;
        frame = &anim->unk4[i];
        for (; i < anim->unk0; frame++, i++) {
            if (frame->unkE < 0xFF) {
                func_8001FD54_Clnk* link = &anim->unk8[frame->unkE];

                if (link->unk0 & 2) {
                    func_80019718_Frame* other =
                        &state->unk0[link->unk2].unk4[link->unk4];

                    dist = other->unk14 - frame->unk14;
                    dist = ABS(dist);
                    if ((state->unk3C >> 3) < dist) {
                        break;
                    }
                }
            }
        }
        if ((flags & 0x80) && i == anim->unk0) {
            frame--;
            i--;
        }
        if (i < anim->unk0) {
            dist = state->unk30 - (frame->unk1C << 12);
            if (dist < 0) {
                dist = -dist;
            }
            if (dist < best) {
                best = dist;
            }
        }
    }
    return best;
}
