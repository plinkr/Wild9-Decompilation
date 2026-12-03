// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Copies the object type's record into the block and initializes the rest.
void func_80016BDC(func_80033908_Obj* obj, func_80028B98_Rec* rec) {
    obj->unk28 = rec->unk38;
    obj->unk2A = 1;
    obj->unk8 = rec->unk14 << 12;
    obj->unk24 = rec->unk1A << 12;
    obj->unk20 = rec->unk1C << 12;
    obj->unkC = rec->unk16;
    obj->unkE = rec->unk18;
    obj->unk10 = rec->unk1E << 12;
    obj->unk14 = rec->unk20 << 12;
    obj->unk18 = rec->unk22 << 12;
    obj->unk1C = rec->unk24 << 12;
    obj->unk2C = rec->unk28;
    obj->unk2E = rec->unk26;
    obj->unk30 = rec->unk2A;
    obj->unkE8 = rec->unk30;
    obj->unkEA[0] = rec->unk30;
    obj->unkEA[1] = rec->unk30;
    obj->unkEA[2] = rec->unk30;
    obj->unkF6[0] = 0;
    obj->unkF6[1] = 0;
    obj->unkF6[2] = 0;
    obj->unkF0[0] = obj->unkEA[0];
    obj->unkF0[1] = obj->unkEA[1];
    obj->unkF0[2] = obj->unkEA[2];
    obj->unk48 = rec->unk2C * rec->unk30 >> 8;
    obj->unk36 = rec->unk2E * rec->unk30 >> 8;
    obj->unk38 = rec->unk36;
    obj->unk32 = rec->unk32;
    obj->unk34 = rec->unk34;
    obj->unk3A = rec->unkC;
    obj->unk3C = rec->unkE;
    obj->unk3E = rec->unk10;
    func_80016AC8(obj);
}
