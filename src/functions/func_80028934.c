// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "heap.h"

// Allocates the object type of an ENT2 chunk in its D_8007CDD8 slot. A bad
// slot or one already in use counts an error in D_80077558.
D_8007CDD8_Ent* func_80028934(func_80028934_Data* data) {
    D_8007CDD8_Ent* ent;
    s32 count;

    if (data->unk2 >= 0xF0) {
        data->unk2 = 0;
        D_80077558++;
    }
    count = data->unk0;
    if (count > 0x20) {
        count = 0x20;
    }
    if (D_8007CDD8[data->unk2] != NULL) {
        D_80077558++;
    }
    ent = HeapAlloc(sizeof(D_8007CDD8_Ent));
    if (ent == NULL) {
        return NULL;
    }
    D_8007CDD8[data->unk2] = ent;
    ent->unk0 = data->unk2;
    ent->unk4 = count + 1;
    ent->kxps = NULL;
    ent->kxpsCount = 0;
    ent->vca = NULL;
    ent->vcibCount = 0;
    ent->vcib = NULL;
    ent->unk9C = NULL;
    ent->unkA0 = 0;
    return ent;
}
