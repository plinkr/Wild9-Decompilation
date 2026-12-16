// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8003045C(s32 arg0) {
    switch (arg0) {
    case 0:
        return D_80077710->color.c.r;
    case 1:
        return D_80077710->color.c.g;
    case 2:
        return D_80077710->color.c.b;
    case 3:
        return D_80077710->color.c.step[0];
    case 4:
        return D_80077710->color.c.step[1];
    case 5:
        return D_80077710->color.c.step[2];
    case 6:
        return D_80077710->x;
    case 7:
        return D_80077710->y;
    case 8:
        return D_80077710->z;
    case 9:
        return D_80077710->velX;
    case 10:
        return D_80077710->velY;
    case 11:
        return D_80077710->velZ;
    case 12:
        return D_80077710->accelX;
    case 13:
        return D_80077710->accelY;
    case 14:
        return D_80077710->accelZ;
    case 15:
        return D_80077710->scaleStep;
    case 16:
        return D_80077710->color.c.life;
    case 17:
        return D_80077710->rotX;
    case 18:
        return D_80077710->rotY;
    case 19:
        return D_80077710->rotZ;
    case 20:
        return D_80077710->spinX;
    case 21:
        return D_80077710->spinY;
    case 22:
        return D_80077710->spinZ;
    case 32:
        return D_80077710->flags;
    case 23:
        return D_80077710->sprite->scale;
    case 24:
        return D_80077710->sprite->frameStep;
    case 39:
        return D_80077710->sprite->framePos;
    case 40:
        return D_80077710->sprite->flags;
    }
    return 0;
}
