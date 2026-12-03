// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "gte.h"

// Frees `buf` when `end` is still at its end, else frees its start up to
// `end` (func_8001E628) and passes the rest to func_8001EBF8.
static inline void releaseBuffer(u8* buf, u8* end, s32 size) {
    if (buf != NULL) {
        if (end == buf + size) {
            func_8001EA44(buf);
        } else {
            func_8001EBF8(func_8001E628(buf, end));
        }
    }
}

// Draws the world instances listed by the current key of the animation
// state, each with its own matrix, into a primitive buffer grown on demand.
void func_8001A120(func_80019718_State* state) {
    MATRIX mat;
    MATRIX camera;
    SVECTOR col;
    VECTOR low;
    func_80019718_Anim* anim;
    func_80019718_Key* key;
    func_80019718_KeyList* list;
    func_8001FD54_Inst* inst;
    u16* index;
    u8* buf;
    u8* end;
    s32 size;
    s32 need;
    s16 count;

    buf = NULL;
    anim = state->unk4;
    if (anim == NULL) {
        return;
    }
    camera = *D_80077BA4;
    end = buf;
    size = 0;
    key = &anim->unkC[state->unkE];
    list = key->unk14;
    count = list->count;
    index = list->index;
    for (; count != 0; count--) {
        inst = &D_80077960[*index++];
        need = D_8007ADA0[inst->mesh]->unkA;
        if (need == 0) {
            continue;
        }
        need *= 0x34;
        if (end - buf < need) {
            releaseBuffer(buf, end, size);
            size = need;
            if (size < 20000) {
                size = 20000;
            }
            buf = func_8001E920(size);
            if (buf == NULL) {
                return;
            }
            end = buf + size;
        }
        mat.t[0] = inst->unk14[0] >> 15;
        mat.t[1] = inst->unk14[1] >> 15;
        mat.t[2] = inst->unk14[2] >> 15;
        gte_ldlvl(mat.t);
        gte_llir_sf0();
        low.vx = inst->unk14[0] & 0x7FFF;
        low.vy = inst->unk14[1] & 0x7FFF;
        low.vz = inst->unk14[2] & 0x7FFF;
        gte_stlvnl(mat.t);
        gte_ldlvl(&low);
        gte_llir();
        mat.t[0] <<= 3;
        mat.t[1] <<= 3;
        mat.t[2] <<= 3;
        gte_stlvnl(&low);
        mat.t[0] += low.vx;
        mat.t[1] += low.vy;
        mat.t[2] += low.vz;
        col.vx = inst->unk0[0][0];
        col.vy = inst->unk0[1][0];
        col.vz = inst->unk0[2][0];
        gte_ldv0(&col);
        gte_llv0();
        col.vx = inst->unk0[0][1];
        col.vy = inst->unk0[1][1];
        col.vz = inst->unk0[2][1];
        mat.t[0] += camera.t[0];
        gte_stclmv(&mat.m[0][0]);
        gte_ldv0(&col);
        gte_llv0();
        col.vx = inst->unk0[0][2];
        col.vy = inst->unk0[1][2];
        col.vz = inst->unk0[2][2];
        mat.t[1] += camera.t[1];
        gte_stclmv(&mat.m[0][1]);
        gte_ldv0(&col);
        gte_llv0();
        mat.t[2] += camera.t[2];
        gte_stclmv(&mat.m[0][2]);
        gte_SetRotMatrix(&mat);
        gte_SetTransMatrix(&mat);
        end = func_8001AB20(
            end, D_8007ADA0[inst->mesh], D_80077A24 + inst->unk20);
    }
    releaseBuffer(buf, end, size);
}
