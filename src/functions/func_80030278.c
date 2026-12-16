// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "sprite_table.h"

// Sets the member `field` selects of the particle node D_80077710 or of its
// sprite.
void func_80030278(s32 field, s32 value) {
    switch (field) {
    case 0:
        D_80077710->color.c.r = value;
        break;
    case 1:
        D_80077710->color.c.g = value;
        break;
    case 2:
        D_80077710->color.c.b = value;
        break;
    case 3:
        D_80077710->color.c.step[0] = value;
        break;
    case 4:
        D_80077710->color.c.step[1] = value;
        break;
    case 5:
        D_80077710->color.c.step[2] = value;
        break;
    case 6:
        D_80077710->x = value;
        break;
    case 7:
        D_80077710->y = value;
        break;
    case 8:
        D_80077710->z = value;
        break;
    case 9:
        D_80077710->velX = value;
        break;
    case 10:
        D_80077710->velY = value;
        break;
    case 11:
        D_80077710->velZ = value;
        break;
    case 12:
        D_80077710->accelX = value;
        break;
    case 13:
        D_80077710->accelY = value;
        break;
    case 14:
        D_80077710->accelZ = value;
        break;
    case 15:
        D_80077710->scaleStep = value;
        break;
    case 16:
        D_80077710->color.c.life = value;
        break;
    case 17:
        D_80077710->rotX = value;
        break;
    case 18:
        D_80077710->rotY = value;
        break;
    case 19:
        D_80077710->rotZ = value;
        break;
    case 20:
        D_80077710->spinX = value;
        break;
    case 21:
        D_80077710->spinY = value;
        break;
    case 22:
        D_80077710->spinZ = value;
        break;
    case 32:
        D_80077710->flags = value;
        break;
    case 33:
        D_80077710->sprite->sheet = g_SpriteTable[value].sheet;
        break;
    case 23:
        D_80077710->sprite->scale = value;
        break;
    case 24:
        D_80077710->sprite->frameStep = value;
        break;
    case 39:
        D_80077710->sprite->framePos = value;
        break;
    case 36:
        D_80077710->update = D_8006E72C[value];
        break;
    case 40:
        D_80077710->sprite->flags = value;
        break;
    }
}
