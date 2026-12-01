// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

typedef struct func_80019718_Key {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    s32 unk14;
} func_80019718_Key;

typedef struct func_80019718_Frame {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} func_80019718_Frame;

typedef struct func_80019718_Anim {
    s32 unk0;
    func_80019718_Frame* frames;
    s32 unk8;
    func_80019718_Key* keys;
} func_80019718_Anim;

typedef struct func_80019718_State {
    s32 unk0;
    func_80019718_Anim* anim;
    u8 pad8[0x6];
    s16 index;
    s16 t;
    u8 pad12[0x6];
    s32 unk18;
    u8 pad1C[0x18];
    s16 unk34;
    u8 pad36[0x4];
    u8 unk3A[2];
} func_80019718_State;

typedef struct func_80019718_Obj {
    u8 pad0[0x2C0];
    s32 unk2C0;
    u8 pad2C4[0x8];
    func_80019718_State state;
} func_80019718_Obj;

typedef struct func_80019718_Out {
    s32 flags;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    u16 unk20;
    u8 pad22[0x1A];
    s32 unk3C;
} func_80019718_Out;

static inline void func_80019718_Update(
    func_80019718_Obj* obj, func_80019718_Out* out, s32 mode) {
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
        st = &obj->state;
        anim = st->anim;
        if (anim != NULL) {
            for (i = 0; i < 2; i++) {
                if (st->unk3A[i] == 1) {
                    out->flags |= 1;
                    break;
                }
            }
            if (i < 2) {
                out->flags &= ~1;
            }
            out->unk3C = st->unk34;
            key = &anim->keys[st->index];
            frame = &anim->frames[st->index];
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
            x = d * st->t / n + key->unk0;
            d = next->unk6 + nextFrame->unk10 - key->unk6 - frame->unk10;
            z = d * st->t / n + key->unk6 + frame->unk10;
            d = next->unk2 - key->unk2;
            y = d * st->t / n + key->unk2;
            d = next->unk8 + nextFrame->unk14 - key->unk8 - frame->unk14;
            w = d * st->t / n + key->unk8 + frame->unk14;
            if (mode & 4) {
                d = (pos - obj->unk2C0) >> 12;
                w -= d;
            } else {
                dist = pos - obj->unk2C0;
                d = dist >> 12;
                if (d >= 2500) {
                    if (d >= 5000) {
                        if (mode & 2) {
                            w -= d;
                        } else {
                            w -= dist >> 13;
                        }
                    } else {
                        // !FAKE: reusing dist puts the temporary in $v1.
                        dist = d - 2500;
                        d = dist * 2;
                        w -= d;
                    }
                }
            }
            d = next->unk4 - key->unk4;
            v = d * st->t / n + key->unk4;
            d = next->unkA + nextFrame->unk18 - key->unkA - frame->unk18;
            u = d * st->t / n + key->unkA + frame->unk18;
            d = (next->unkE - key->unkE) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            rx = d * st->t / n + key->unkE;
            d = (next->unk10 - key->unk10) & 0xFFF;
            if (d > 0x800) {
                d -= 0x1000;
            }
            ry = d * st->t / n + key->unk10;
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

// !FAKE: callers pass untyped pointers; inlining the typed body keeps the
// parameters in their own registers (a typed local copy changes allocation).
void func_80019718(void* obj, void* out, s32 mode) {
    func_80019718_Update(obj, out, mode);
}
