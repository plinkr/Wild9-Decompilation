// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80022258(D_800779AC_Data* obj, Entity* ent) {
    EntityData* data;
    EntityData* other;
    s32 i;
    s32 step;

    if (D_8007766C < D_80077668) {
        D_8007766C += 100;
        if (D_8007766C > D_80077668) {
            D_8007766C = D_80077668;
        }
    } else if (D_8007766C > D_80077668) {
        D_8007766C -= 100;
        if (D_8007766C < D_80077668) {
            D_8007766C = D_80077668;
        }
    }
    D_80077668 = 0;
    if (ent == NULL) {
        return;
    }
    data = ent->data;
    if (D_80077864 != NULL && (other = D_80077864->data)->unkA == 0xE4) {
        obj->unk54[0] = 0;
        obj->unk54[2] = 10000;
        obj->unk54[1] = obj->unk48[2] / 7 + 250;
    } else if (D_80077664 != NULL) {
        obj->unk54[0] = 0;
        D_800775B0 = D_80077664;
    } else if (D_80077864 != NULL) {
        obj->unk54[0] = 0;
        obj->unk54[2] = 2000;
    } else if (obj->unk0 & 9) {
        obj->unk54[0] = 0;
        obj->unk54[2] = 0;
        if (D_8007B350.vars.unkC8 & 0x800) {
            obj->unk54[1] = obj->unk48[2] / 7 + 250;
        }
    } else {
        if (data->unk190.unk45 == 0) {
            obj->unk54[0] = 0;
        } else if (data->unk190.unk45 == -1) {
            obj->unk54[0] = 1500;
        } else {
            obj->unk54[0] = -1500;
        }
        obj->unk54[2] = 0;
    }
    if (D_800775B0 != D_80077664 && D_80077664 == NULL) {
        D_800775AE = 0;
        D_800775B0 = NULL;
    }
    if (data->unk190.unk45 != D_800775AE) {
        if (obj->unk60[0] == 0) {
            obj->unk3C[0] = 10;
        }
        D_800775AE = data->unk190.unk45;
    }
    if (!(D_8007B350.vars.unkC8 & 0x800)) {
        if (!(D_8007B350.vars.unkC8 & 8) && D_8007B350.vars.unk12C == 0 &&
            D_8007B350.vars.unk320 == 0 && D_8007B350.vars.unk324 == 0 &&
            D_8007B350.vars.unk3D4 == 0 && D_80077664 == NULL) {
            if (D_8007C788[0].unk4 & 1) {
                obj->unk54[1] = 800;
                if (obj->unk60[1] == 0 && obj->unk48[1] == 0 &&
                    (D_8007C788[0].unk4 & 0x10000)) {
                    obj->unk3C[1] = 20;
                }
            } else if (D_8007C788[0].unk4 & 2) {
                obj->unk54[1] = -800;
                if (obj->unk60[1] == 0 && obj->unk48[1] == 0 &&
                    (D_8007C788[0].unk4 & 0x20000)) {
                    obj->unk3C[1] = 20;
                }
            } else {
                obj->unk54[1] = 0;
                obj->unk3C[1] = 0;
            }
        } else {
            obj->unk54[1] = 0;
            obj->unk3C[1] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        if (obj->unk3C[i] == 0) {
            step = obj->unk54[i] - obj->unk48[i];
            if (step > 0) {
                if (obj->unk60[i] < 200) {
                    obj->unk60[i] += 20;
                }
                if (step < obj->unk60[i] * 2) {
                    step >>= 1;
                    if (step <= 0) {
                        step = 1;
                    }
                    obj->unk60[i] = step >> 1;
                } else {
                    step = obj->unk60[i];
                }
            } else if (step < 0) {
                if (obj->unk60[i] > -200) {
                    obj->unk60[i] -= 20;
                }
                if (obj->unk60[i] * 2 < step) {
                    step >>= 1;
                    if (step >= 0) {
                        step = -1;
                    }
                    obj->unk60[i] = step >> 1;
                } else {
                    step = obj->unk60[i];
                }
            } else {
                obj->unk60[i] = 0;
            }
            obj->unk48[i] += step;
        } else {
            obj->unk3C[i]--;
        }
    }
    D_80077664 = NULL;
}
