// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "physics.h"

Entity* func_80028B98(s32 type, u32 subtype) {
    D_8007CDD8_Ent* desc;
    VcibRecord* rec;
    Entity* nodes;
    Entity* prev;
    Entity* ent;
    EntityData* data;
    EntityProps* obj;
    s32 i;

    if (type >= 0xF0 || (desc = D_8007CDD8[type]) == NULL ||
        subtype >= desc->vcibCount) {
        D_80077558++;
        return NULL;
    }
    rec = &desc->vcib[subtype];
    nodes = NULL;
    if (desc->unk4 >= 2) {
        nodes = func_8001E7BC((desc->unk4 - 1) * sizeof(Entity));
        if (nodes == NULL) {
            return NULL;
        }
    }
    ent = func_80028A38();
    if (ent == NULL) {
        if (nodes != NULL) {
            func_8001EA44(nodes);
        }
        return NULL;
    }
    data = ent->data;
    obj = &data->props;
    ent->unkC.half[1] = 5;
    ent->unkC.half[0] = 0;
    ent->unk8 = nodes;
    data->unk4.half[0] = 0x200;
    data->unk8 = rec->unk12;
    data->unk9 = subtype;
    data->unkA = type;
    data->unkC = rec->unkA;
    data->unk3E8 = rec->unk2;
    data->unk3EA = rec->unk4;
    data->unk3EC = rec->unk6;
    data->unk3EE = rec->unk8;
    data->unk10 = desc->kxps;
    data->unk1D = desc->kxpsCount;
    data->unk14 = NULL;
    data->unk18 = 0;
    data->unk20 = 0;
    data->unk24 = 0;
    data->unk2C = 0;
    data->unk1C = 1;
    for (i = 0; i < 8; i++) {
        data->unk30C[i] = 0;
    }
    func_8004AEE0(&data->unk30);
    func_8004AEE0(&data->unk94);
    func_8004AEE0(&data->unkF8);
    data->unk15C = NULL;
    data->unk30.unk44 = ent;
    data->unk94.unk44 = ent;
    data->unkF8.unk44 = ent;
    data->unkF8.unk50 = 1;
    data->unk94.unk50 = 1;
    data->unk30.unk50 = 1;
    data->unkF8.unk54 = rec;
    data->unk94.unk54 = rec;
    data->unk30.unk54 = rec;
    data->unk30.unk4C = desc->vca;
    data->unk94.unk4C = desc->vca;
    data->unkF8.unk4C = desc->vca;
    data->unk94.pc = NULL;
    data->unk30.pc = NULL;
    data->unkF8.pc = rec->unk0 != 0xFFFF ? data->unkF8.unk4C + rec->unk0 : NULL;
    data->unk3F0 = desc->unk9C;
    data->unk3F4 = desc->unkA0;
    EntityInitFromVcib(obj, rec);
    data->unk3B4.unk0 = NULL;
    data->unk3B4.unk4 = 0;
    data->unk3D0 = NULL;
    data->unk3D4 = NULL;
    data->unk3D8 = NULL;
    data->unk3E0 = NULL;
    data->unkE = 0xFFFF;
    data->props.flags |= 0x80;
    func_80018990(&data->unk2CC, D_80077B1C);
    data->unk2CC.unk3E = obj->unk48;
    data->unk2CC.unk3C = obj->height;
    ent->unk18.m[0][0] = 0x1000;
    ent->unk18.m[1][0] = 0;
    ent->unk18.m[2][0] = 0;
    ent->unk18.m[0][1] = 0;
    ent->unk18.m[1][1] = 0x1000;
    ent->unk18.m[2][1] = 0;
    ent->unk18.m[0][2] = 0;
    ent->unk18.m[1][2] = 0;
    ent->unk18.m[2][2] = 0x1000;
    ent->unk18.t[0] = data->unk2CC.unk20;
    ent->unk18.t[1] = data->unk2CC.unk24;
    ent->unk18.t[2] = data->unk2CC.unk28;
    ent->unk14 = NULL;
    data->unk3E4 = NULL;
    if (desc->unk4 >= 2) {
        prev = NULL;
        for (i = 0; i < desc->unk4 - 1; i++) {
            nodes->prev = prev;
            prev = nodes;
            nodes->next = nodes + 1;
            nodes->unk8 = NULL;
            nodes->unkC.half[0] = 0;
            nodes->unkC.half[1] = 3;
            nodes->data = desc->meshes[i];
            nodes->unk14 = NULL;
            nodes->unk38.half[0] = 0x1000;
            nodes->unk38.half[1] = 0x1000;
            nodes->unk3C = 0x1000;
            nodes->unk3E = 0;
            nodes->unk40 = 0;
            nodes->unk42 = 0;
            nodes->unk44 = 0;
            nodes->unk48 = 0;
            nodes->unk4C = 0;
            nodes++;
        }
        nodes[-1].next = NULL;
    }
    func_800290EC(ent);
    return ent;
}
