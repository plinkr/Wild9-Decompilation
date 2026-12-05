// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

void func_80019718(EntityData* obj, func_80019718_Out* out, s32 mode) {
    func_80019718_State* st;
    func_80019718_Anim* anim;
    func_80019718_Key* key;
    func_80019718_Key* next;
    func_80019718_Frame* frame;
    func_80019718_Frame* nextFrame;
    s32 i;
    s32 pos;
    s32 n;
    s32 x, y, z, w, v, u;
    s32 rx, ry;
    s32 d;
    s32 dist;

    if (obj != NULL) {
        st = &obj->unk2CC;
        anim = st->unk4;
        if (anim != NULL) {
            for (i = 0; i < 2; i++) {
                if (st->unk3A[i] == 1) {
                    out->unk0 |= 1;
                    break;
                }
            }
            if (i < 2) {
                out->unk0 &= ~1;
            }
            out->unk3C = st->unk34;
            key = &anim->unkC[st->unkE];
            frame = &anim->unk4[st->unkE];
            pos = st->unk18;
            if (frame->unk4 == 0) {
                nextFrame = frame;
                next = key;
                n = 1;
            } else {
                nextFrame = frame + 1;
                next = key + 1;
                n = frame->unk4;
            }
            d = next->unk0 - key->unk0;
            x = d * st->unk10 / n + key->unk0;
            d = next->unk6 + nextFrame->unk10 - key->unk6 - frame->unk10;
            z = d * st->unk10 / n + key->unk6 + frame->unk10;
            d = next->unk2 - key->unk2;
            y = d * st->unk10 / n + key->unk2;
            d = next->unk8 + nextFrame->unk14 - key->unk8 - frame->unk14;
            w = d * st->unk10 / n + key->unk8 + frame->unk14;
            if (mode & 4) {
                d = (pos - obj->unk190.unk130) >> 12;
                w -= d;
            } else {
                dist = pos - obj->unk190.unk130;
                d = dist >> 12;
                if (d >= 2500) {
                    if (d >= 5000) {
                        if (mode & 2) {
                            w -= d;
                        } else {
                            w -= dist >> 13;
                        }
                    } else {
                        // `dist` is reused: one value dying twice, in $v1.
                        dist = d - 2500;
                        d = dist * 2;
                        w -= d;
                    }
                }
            }
            d = next->unk4 - key->unk4;
            v = d * st->unk10 / n + key->unk4;
            d = next->unkA + nextFrame->unk18 - key->unkA - frame->unk18;
            u = d * st->unk10 / n + key->unkA + frame->unk18;
            d = (next->unkE - key->unkE) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            rx = d * st->unk10 / n + key->unkE;
            d = (next->unk10 - key->unk10) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            ry = d * st->unk10 / n + key->unk10;
            if (mode & 1) {
                out->unk4 = x;
                out->unk8 = y;
                out->unkC = v;
                out->unk10 = z;
                out->unk14 = w;
                out->unk18 = u;
                out->unk1C = rx;
                out->unk1E = ry;
                out->unk20 = key->unk12;
            } else {
                out->unk4 += (x - out->unk4) >> 2;
                out->unk8 += (y - out->unk8) >> 2;
                out->unkC += (v - out->unkC) >> 2;
                out->unk10 += (z - out->unk10) >> 2;
                out->unk14 += (w - out->unk14) >> 2;
                out->unk18 += (u - out->unk18) >> 2;
                d = (rx - out->unk1C) & 0xFFF;
                if (d > 0x800) {
                    d -= 0x1000;
                }
                out->unk1C += d >> 2;
                d = (ry - out->unk1E) & 0xFFF;
                if (d > 0x800) {
                    d -= 0x1000;
                }
                out->unk1E += d >> 2;
                out->unk20 = key->unk12;
            }
        }
    }
}
