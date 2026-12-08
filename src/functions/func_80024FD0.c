// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "world.h"

void func_80024FD0(void) {
    s32 list;
    Entity* ent;
    EntityData* data;
    func_8001FD54_KxpsEntry* shape;
    MATRIX* m;
    func_80025304_Arg* arg;
    CollisionBox* box;
    func_80024FD0_Spot* spot;
    func_80043764_Spot* dst;
    VECTOR v;
    u32 count;
    s32 i;

    for (list = 0; list < 15; list++) {
        // A while loop: the skip path's own `ent->next` gives ent the weight
        // that puts it in $s5 (a for loop's `continue` does not).
        ent = g_EntityLists[list];
        while (ent != NULL) {
            data = ent->data;
            shape = data->unk18;
            data->unk30C[5] = 0;
            if (shape == NULL || !(shape->unk0.word & 0xFFFF0000)) {
                ent = ent->next;
                continue;
            }
            m = &ent->matrix;
            gte_SetRotMatrix(m);
            gte_SetTransMatrix(m);
            if (shape->unk0.byte[2] != 0 && (data->props.flags & 0x40) &&
                data->unk8 != 0xE) {
                count = g_CollisionBoxCount + shape->unk0.byte[2];
                if (count < 0xF0) {
                    arg = shape->unk8;
                    g_CollisionBoxCount = count;
                    box = g_CollisionBoxNext;
                    for (i = 0; i < shape->unk0.byte[2]; i++) {
                        func_80024D94(ent, arg, box);
                        box->next = data->unk314[arg->unk0];
                        data->unk314[arg->unk0] = box;
                        data->unk30C[arg->unk0]++;
                        arg++;
                        box++;
                    }
                    g_CollisionBoxNext = box;
                } else {
                    func_80025F44(D_800689B8, 0x14, 0x1E, 0);
                }
            }
            if (data->props.flags & 8) {
                data->unk30C[5] = shape->unk0.byte[3];
                if (data->unk30C[5] != 0) {
                    spot = shape->unkC;
                    dst = data->unk334;
                    for (i = 0; i < data->unk30C[5]; i++) {
                        dst->unk0 = spot->unk0;
                        v.vx = spot->unk2[0];
                        v.vy = spot->unk2[1];
                        v.vz = spot->unk2[2];
                        gte_ldlvl(&v);
                        gte_rtir_sf0();
                        gte_stlvnl(&v);
                        v.vx += m->t[0];
                        v.vy += m->t[1];
                        v.vz += m->t[2];
                        dst->unk4[0] = v.vx;
                        dst->unk4[1] = v.vy;
                        dst->unk4[2] = v.vz;
                        dst++;
                        spot++;
                    }
                }
            }
            ent = ent->next;
        }
    }
}
