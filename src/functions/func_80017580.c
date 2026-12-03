// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void func_80017580(EntityData* obj) {
    D_8006A308_Entry* entry;
    s16 delta;
    s32 diff;
    s32 newDiff;
    s32 angle;
    s32 speed;
    s32 drag;
    s32 grip;
    s32 step;
    s32 step2;
    s32 x;
    s32 y;
    s32 z;
    s32 target;
    s32 limit;
    s32 next;
    s32 clamped;
    // !FAKE: separate temporaries for the y axis, for register allocation.
    s32 yTarget;
    s32 yClamped;
    s32 bob;

    if (!(obj->unk190.unk0 & 0x80000)) {
        obj->unk190.unk10E = obj->unk2CC.unk36;
    }
    if ((obj->unk190.unk0 & 3) == 3) {
        obj->unk190.unkB4 = delta = obj->unk190.unkB0 - obj->unk190.unk46;
        if (delta > 0x800) {
            obj->unk190.unkB4 = delta - 0x1000;
        } else if (delta < -0x800) {
            obj->unk190.unkB4 = delta + 0x1000;
        }
        obj->unk190.unkB4 =
            func_80024300(obj->unk190.unkB4, obj->unk190.unkB2, 0xC);
    }
    diff = (obj->unk190.unk46 - obj->unk190.unkB0) & 0xFFF;
    obj->unk190.unk46 = (obj->unk190.unk46 + obj->unk190.unkB4) & 0xFFF;
    newDiff = (obj->unk190.unk46 - obj->unk190.unkB0) & 0xFFF;
    if ((diff < 0x800 && newDiff >= 0x800) ||
        (diff > 0x800 && newDiff <= 0x800)) {
        obj->unk190.unkB4 = 0;
        obj->unk190.unk46 = obj->unk190.unkB0;
    }

    if (obj->unk190.unk0 & 0xC0000) {
        if ((obj->unk190.unk0 & 0x80000) || obj->unk2CC.unk39 >= 11) {
            entry = D_8006A308;
        } else {
            entry = &D_8006A308[obj->unk2CC.unk39];
        }
        if (obj->unk190.unk45 == -1) {
            angle = -obj->unk190.unk10E & 0xFFF;
        } else {
            angle = obj->unk190.unk10E & 0xFFF;
        }
        speed = 0x100;
        if (angle <= 0x400) {
            diff = obj->unk190.unkE - 0x100;
            speed += (diff * angle) >> 9;
            diff = entry->unk4 - entry->unk0;
            drag = ((diff * angle) >> 9) + entry->unk0;
            diff = entry->unkC - entry->unk8;
            grip = ((diff * angle) >> 9) + entry->unk8;
        } else if (angle >= 0xC00) {
            angle = -angle & 0xFFF;
            diff = obj->unk190.unkC - 0x100;
            speed = ((diff * angle) >> 9) + 0x100;
            diff = entry->unk4 - entry->unk0;
            drag = ((diff * angle) >> 9) + entry->unk0;
            diff = entry->unkC - entry->unk8;
            grip = ((diff * angle) >> 9) + entry->unk8;
        } else {
            entry = &D_8006A3D0;
            drag = D_8006A3D0.unk0;
            grip = entry->unk8;
        }
        speed = func_80024300(obj->unk190.unk4C[0].unk4, speed, 8);
        if ((obj->unk190.unk0 & 0x800) && entry->unk10 != NULL) {
            entry->unk10(obj);
        }
    } else {
        entry = &D_8006A3D0;
        speed = obj->unk190.unk4C[0].unk4;
        drag = D_8006A3D0.unk0;
        grip = entry->unk8;
    }
    if (obj->unk190.unk0 & 0x800) {
        step = func_80024300(obj->unk190.unk10, drag, 0x10);
        step2 = func_80024300(obj->unk190.unk14, drag, 0x10);
    } else {
        step = obj->unk190.unk10;
        step2 = obj->unk190.unk14;
    }

    x = obj->unk190.unk4C[0].unk0;
    if (obj->unk190.unk0 & 0x08000000) {
        obj->unk190.unk0 &= ~0x08000000;
        if (speed == 0) {
            step = step2;
        }
        target = obj->unk190.unk4C[0].unk4;
        next = x;
        if (x < target) {
            next = x + step;
            if (next > target) {
                next = target;
            }
        } else if (x > target) {
            next = x - step;
            if (next < target) {
                next = target;
            }
        }
        x = next;
    }
    limit = obj->unk190.unk4C[0].unk8;
    clamped = x;
    if (x > limit) {
        clamped = limit;
    } else if (x < -limit) {
        clamped = -limit;
    }
    x = clamped;
    if (obj->unk190.unk0 & 0x800) {
        x -= func_80024300(x, grip, 0x10);
    }

    z = obj->unk190.unk4C[2].unk0;
    if (obj->unk190.unk0 & 0x20000000) {
        target = obj->unk190.unk4C[2].unk4;
        obj->unk190.unk0 &= ~0x20000000;
        next = z;
        if (z < target) {
            next = z + step;
            if (next > target) {
                next = target;
            }
        } else if (z > target) {
            next = z - step;
            if (next < target) {
                next = target;
            }
        }
        z = next;
    }
    limit = obj->unk190.unk4C[2].unk8;
    clamped = z;
    if (z > limit) {
        clamped = limit;
    } else if (z < -limit) {
        clamped = -limit;
    }
    z = clamped;
    if (obj->unk190.unk0 & 0x800) {
        z -= func_80024300(z, grip, 0x10);
    }

    y = obj->unk190.unk4C[1].unk0;
    if (obj->unk190.unk0 & 0x10000000) {
        if (obj->unk190.unk4C[1].unk4 == 0) {
            step = obj->unk190.unk1C;
        } else {
            step = obj->unk190.unk18;
        }
        yTarget = obj->unk190.unk4C[1].unk4;
        next = y;
        if (y < yTarget) {
            next = y + step;
            if (next > yTarget) {
                next = yTarget;
            }
        } else if (y > yTarget) {
            next = y - step;
            if (next < yTarget) {
                next = yTarget;
            }
        }
        y = next;
    }
    limit = obj->unk190.unk4C[1].unk8;
    yClamped = y;
    if (y > limit) {
        yClamped = limit;
    } else if (y < -limit) {
        yClamped = -limit;
    }
    y = yClamped;
    bob = (obj->unk190.unk2E * D_8007751C) >> 8;
    if ((obj->unk2CC.unk18 - obj->unk2CC.unk24 > 0 || obj->unk2CC.unk39 == 9) &&
        !(obj->unk190.unk0 & 0x80000)) {
        y += bob;
    }

    if (!(obj->unk190.unk0 & 0x1000)) {
        x += obj->unk190.unk4C[0].unkC;
        y += obj->unk190.unk4C[1].unkC;
        z += obj->unk190.unk4C[2].unkC;
    }
    obj->unk190.unk4C[0].unk0 = x;
    obj->unk190.unk4C[1].unk0 = y;
    obj->unk190.unk4C[2].unk0 = z;
    x += obj->unk190.unk4C[0].unk10;
    y += obj->unk190.unk4C[1].unk10;
    z += obj->unk190.unk4C[2].unk10;
    obj->unk190.unk4C[0].unk14 = x;
    obj->unk190.unk4C[1].unk14 = y;
    obj->unk190.unk4C[2].unk14 = z;
}
