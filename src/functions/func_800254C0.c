// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "lines.h"

// Passes to DrawWorldBox (min, max, colour index of D_8006E448) the boxes of
// lists 1 to 4, a 0xC000 cube around each spot, and the object's own bounds.
void func_800254C0(Entity* ent) {
    EntityData* data;
    CollisionBox* box;
    func_80043764_Spot* spot;
    VECTOR min;
    VECTOR max;
    s32 i;

    data = ent->data;
    box = data->unk314[1];
    for (i = 0; i < data->unk30C[1]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 0, box->unk5);
        box = box->next;
    }
    box = data->unk314[2];
    for (i = 0; i < data->unk30C[2]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 1, box->unk5);
        box = box->next;
    }
    box = data->unk314[3];
    for (i = 0; i < data->unk30C[3]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 2, box->unk5);
        box = box->next;
    }
    box = data->unk314[4];
    for (i = 0; i < data->unk30C[4]; i++) {
        DrawWorldBox(box->bounds.min, box->bounds.max, 7, box->unk5);
        box = box->next;
    }

    spot = data->unk334;
    for (i = 0; i < data->unk30C[5]; i++) {
        min.vx = spot->unk4[0] - 0xC000;
        min.vy = spot->unk4[1] - 0xC000;
        min.vz = spot->unk4[2] - 0xC000;
        max.vx = spot->unk4[0] + 0xC000;
        max.vy = spot->unk4[1] + 0xC000;
        max.vz = spot->unk4[2] + 0xC000;
        DrawWorldBox(&min.vx, &max.vx, 4, spot->unk0);
        spot++;
    }

    min.vx = ent->matrix.t[0] - (data->props.unk48 << 11);
    max.vx = ent->matrix.t[0] + (data->props.unk48 << 11);
    max.vy = ent->matrix.t[1];
    min.vy = max.vy - (data->props.height << 12);
    min.vz = ent->matrix.t[2] - (data->props.unk48 << 11);
    max.vz = ent->matrix.t[2] + (data->props.unk48 << 11);
    DrawWorldBox(&min.vx, &max.vx, 4, 0);
}
