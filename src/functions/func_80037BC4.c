// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "script.h"
#include "actor.h"

s32 func_80037BC4(ScriptCtx* ctx) {
    Entity* ent = ctx->unk44;
    s32 value = func_8003BE8C_inline();
    EntityData* data = ent->data;

    EntityListUnlink(ent);
    //! @bug The byte operand is not checked against ENTITY_LIST_COUNT: from 15
    //! up the links land past g_EntityLists and g_EntityListTails, whose entry
    //! 15 is libcd's D_800812B4 (StSetRing), and no loop walks the entity.
    data->list = value;
    EntityListPrepend(ent);
    return 1;
}
