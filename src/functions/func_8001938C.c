// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"

s32 func_8001938C(EntityData* data, func_8001938C_Out* out) {
    func_80019718_State copy;
    func_80019718_State* state;
    func_80019718_Anim* anim;
    func_80019718_Frame* frame;
    func_80019718_Anim* next;
    func_80019718_Frame* dest;
    func_8001FD54_Clnk* link;
    s32 index;
    s32 dist;
    s32 best;
    s32 result;
    s32 y;
    s32 low;
    s32 high;
    s32 diff;

    state = &data->unk2CC;
    anim = state->unk4;
    if (anim == NULL) {
        return 0;
    }
    best = data->unk190.unk48;
    index = state->unkE;
    frame = &anim->unk4[index];
    y = (state->unk24 >> 12) - state->unk3C;
    dist = (state->unk30 >> 12) - frame->unk1C;
    low = y - (state->unk3C >> 1);
    high = y + (state->unk3C >> 1);
    result = 0;
    while (dist <= best) {
        if (frame->unkE < 0xFF) {
            link = &anim->unk8[frame->unkE];
            next = &state->unk0[link->unk2];
            dest = &next->unk4[link->unk4];
            diff = dest->unk14 - frame->unk14;
            if (diff < 0) {
                diff = -diff;
            }
            // The parentheses keep GCC from folding the two flag tests into
            // one mask test, which the ROM does not have.
            if (state->unk3C < diff && !(link->unk0 & 0x81) &&
                (!(link->unk0 & 2) && dest->unk14 >= low &&
                 dest->unk14 <= high)) {
                result = 1;
                best = dist;
                func_80018A28(state, &copy);
                copy.unkE = index;
                copy.unk10 = 0;
                func_80017F00(
                    &copy, data->unk190.unk48 << 11, data->unk190.unk48);
                out->unk0 = copy.unkC;
                out->unk2 = copy.unkE;
                out->unk4 = copy.unk10;
                out->unk8 = dest->unk14 << 12;
                out->unk6 = -1;
                break;
            }
        }
        if (--index < 0) {
            break;
        }
        frame--;
        dist += frame->unk4;
    }
    if (state->unkE >= anim->unk0 - 1) {
        return result;
    }
    index = state->unkE + 1;
    frame = &anim->unk4[index];
    dist = frame->unk1C - (state->unk30 >> 12);
    while (dist <= best) {
        if (frame->unkE < 0xFF) {
            link = &anim->unk8[frame->unkE];
            next = &state->unk0[link->unk2];
            dest = &next->unk4[link->unk4];
            diff = dest->unk14 - frame->unk14;
            if (diff < 0) {
                diff = -diff;
            }
            if (state->unk3C < diff && !(link->unk0 & 0x80) &&
                (link->unk0 & 1) && !(link->unk0 & 2) && dest->unk14 >= low &&
                dest->unk14 <= high) {
                result = 1;
                func_80018A28(state, &copy);
                copy.unkE = index;
                copy.unk10 = 0;
                func_80017F00(
                    &copy, -data->unk190.unk48 << 11, data->unk190.unk48);
                out->unk0 = copy.unkC;
                out->unk2 = copy.unkE;
                out->unk4 = copy.unk10;
                out->unk8 = dest->unk14 << 12;
                out->unk6 = 1;
                break;
            }
        }
        if (++index >= anim->unk0) {
            break;
        }
        dist += frame->unk4;
        frame++;
    }
    return result;
}
