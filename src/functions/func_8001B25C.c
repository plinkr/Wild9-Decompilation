// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "gte.h"

// Updates the entities of a list: type 4 copies its position and angles to
// its particle node, type 5 builds its matrix in `mat` from `m`, projects its
// origin to `unk3F8` (screen xy) and `unk3FC` (depth), and draws its
// children with that matrix.
void func_8001B25C(Entity* ent, MATRIX* m) {
    VECTOR pos;
    MATRIX mat;
    SVECTOR origin;
    EntityData* obj;
    D_800278E0_Sprite* sprite;
    u8 flags;

    for (; ent != NULL; ent = ent->next) {
        D_8007B350_Type* base = &D_8007B350.vars;
        EntityData* data = ent->data;

        switch (ent->unkC.half[1]) {
        case 4:
            if (ent->unk14 != NULL) {
                if (!(ent->unk14->sprite->unkC & 4)) {
                    ent->unk14->unk14 = ent->unk18.t[0];
                    ent->unk14->unk18 = ent->unk18.t[1];
                    ent->unk14->unk1C = ent->unk18.t[2];
                }
                if (ent->unk14->sprite->unkC & 0x10) {
                    ent->unk14->unk38 = data->unk190.unkBE[0].unk2;
                    ent->unk14->unk3A =
                        data->unk190.unkBE[1].unk2 + data->unk2CC.unk34 + 0x400;
                    ent->unk14->unk3C = data->unk190.unkBE[2].unk2;
                }
                if (ent->unk14->sprite->unkC & 0x20) {
                    ent->unk14->sprite->unk4 = data->unk190.unkE8;
                }
                if (data->unk190.unk45 == 1) {
                    sprite = ent->unk14->sprite;
                    flags = sprite->unkC & ~1;
                } else {
                    sprite = ent->unk14->sprite;
                    flags = sprite->unkC | 1;
                }
                sprite->unkC = flags;
            }
            break;
        case 5:
            pos.vx = ent->unk18.t[0];
            pos.vy = ent->unk18.t[1];
            pos.vz = ent->unk18.t[2];
            D_8007784C++;
            ent->unk18.t[0] >>= 12;
            ent->unk18.t[1] >>= 12;
            ent->unk18.t[2] >>= 12;
            func_8001AC14(m, &ent->unk18, &mat);
            ent->unk18.t[0] = pos.vx;
            ent->unk18.t[1] = pos.vy;
            ent->unk18.t[2] = pos.vz;
            obj = ent->data;
            gte_SetRotMatrix(&mat);
            gte_SetTransVector(mat.t);
            origin.vx = 0;
            origin.vy = 0;
            origin.vz = 0;
            gte_ldv0(&origin);
            gte_rtps();
            gte_stsxy(&obj->unk3F8);
            gte_stlvnl2(&obj->unk3FC);
            if (ent->unkC.half[0] & 4) {
                mat.t[0] = 0;
                mat.t[1] = 0;
                mat.t[2] = 0;
            }
            break;
        default:
            return;
        }
        if (base->unk32C & 1) {
            func_800254C0(ent);
        }
        if (ent->unk8 != NULL && ent->unkC.half[1] == 5 &&
            !(data->unk4.half[0] & 4)) {
            func_8001B0AC(ent->unk8, &mat);
        }
    }
}
