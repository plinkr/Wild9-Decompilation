// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "actor.h"

void func_8003D398(void) {
    SVECTOR rel;
    VECTOR pos;
    VECTOR cell;
    EntityData* data;
    s32 z;

    if (D_80077A60 == NULL) {
        if (D_80077AC4[(((D_80077AA4 * 4 + 0x4000) >> 11) << 4) +
                       ((D_80077A9C * 4 + 0x4000) >> 11)] == D_80077838) {
            D_800778BC = -1;
            return;
        }
        D_8007D3E0[0] = (D_8007BF40[0] + D_80077AA4 * 4) & ~0x7FF;
        D_8007D3E0[1] = D_8007BF40[1] - 100;
        D_8007D3E0[2] = (D_8007BF40[2] + D_80077A9C * 4) & ~0x7FF;
        D_80077A60 = ActorCreate(0x25, D_800778BC + 13);
        if (D_80077A60 == NULL) {
            return;
        }
        data = D_80077A60->data;
        data->flags.half[0] |= 0x100;
        data->props.flags &= ~0x80;
    }
    if (D_80077A60->sprite != NULL &&
        (D_80077A60->sprite->sprite->flags & SPRITE_SCREEN)) {
        D_80077A60 = NULL;
        D_800778BC = -1;
        return;
    }
    cell.vx = D_8007D3E0[0] - (D_8007BF40[0] & ~0x7FF);
    cell.vz = D_8007D3E0[2] - (D_8007BF40[2] & ~0x7FF);
    D_80077AC4[(((cell.vx + 0x4000) >> 11) << 4) + ((cell.vz + 0x4000) >> 11)] =
        D_80077838;
    data = D_80077A60->data;
    rel.vx = D_8007D3E0[0] - D_8007BF40[0];
    rel.vy = D_8007D3E0[1] - D_8007BF40[1];
    rel.vz = D_8007D3E0[2] - D_8007BF40[2];
    gte_ldv0(&rel);
    gte_rtv0tr();
    gte_stlvl(&pos);
    data->pathState.x = pos.vx << 12;
    data->pathState.y = pos.vy << 12;
    data->pathState.z = pos.vz << 12;
    z = pos.vz + 900;
    pos.vz = z - D_80077C08[2];
    pos.vx = pos.vx - D_80077C08[0];
    pos.vx = ABS(pos.vx);
    if (pos.vz < 0 || D_80077924 > 0) {
        D_80077A60 = NULL;
        D_800778BC = -1;
        data->flags.half[0] |= ENTITY_REMOVE;
    }
}
