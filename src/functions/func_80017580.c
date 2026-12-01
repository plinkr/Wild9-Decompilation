// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct func_80017580_Obj {
    u8 pad0[0x190];
    s32 unk190;
    u8 pad194[0x19C - 0x194];
    s16 unk19C;
    s16 unk19E;
    s32 unk1A0;
    s32 unk1A4;
    s32 unk1A8;
    s32 unk1AC;
    u8 pad1B0[0x1BE - 0x1B0];
    s16 unk1BE;
    u8 pad1C0[0x1D5 - 0x1C0];
    s8 unk1D5;
    s16 unk1D6;
    u8 pad1D8[0x1DC - 0x1D8];
    s32 unk1DC;
    s32 unk1E0;
    s32 unk1E4;
    s32 unk1E8;
    s32 unk1EC;
    s32 unk1F0;
    u8 pad1F4[0x1FC - 0x1F4];
    s32 unk1FC;
    s32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20C;
    s32 unk210;
    u8 pad214[0x21C - 0x214];
    s32 unk21C;
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22C;
    s32 unk230;
    u8 pad234[0x240 - 0x234];
    s16 unk240;
    s16 unk242;
    s16 unk244;
    u8 pad246[0x29E - 0x246];
    s16 unk29E;
    u8 pad2A0[0x2E4 - 0x2A0];
    s32 unk2E4;
    u8 pad2E8[0x2F0 - 0x2E8];
    s32 unk2F0;
    u8 pad2F4[0x302 - 0x2F4];
    u16 unk302;
    u8 pad304;
    u8 unk305;
} func_80017580_Obj;

void func_80017580(void* arg0) {
    // !FAKE: the ROM keeps obj in s1 and entry in s0.
    register func_80017580_Obj* obj asm("s1") = arg0;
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

    if (!(obj->unk190 & 0x80000)) {
        obj->unk29E = obj->unk302;
    }
    if ((obj->unk190 & 3) == 3) {
        obj->unk244 = delta = obj->unk240 - obj->unk1D6;
        if (delta > 0x800) {
            obj->unk244 = delta - 0x1000;
        } else if (delta < -0x800) {
            obj->unk244 = delta + 0x1000;
        }
        obj->unk244 = func_80024300(obj->unk244, obj->unk242, 0xC);
    }
    diff = (obj->unk1D6 - obj->unk240) & 0xFFF;
    obj->unk1D6 = (obj->unk1D6 + obj->unk244) & 0xFFF;
    newDiff = (obj->unk1D6 - obj->unk240) & 0xFFF;
    if ((diff < 0x800 && newDiff >= 0x800) ||
        (diff > 0x800 && newDiff <= 0x800)) {
        obj->unk244 = 0;
        obj->unk1D6 = obj->unk240;
    }

    if (obj->unk190 & 0xC0000) {
        if ((obj->unk190 & 0x80000) || obj->unk305 >= 11) {
            entry = D_8006A308;
        } else {
            entry = &D_8006A308[obj->unk305];
        }
        if (obj->unk1D5 == -1) {
            angle = -obj->unk29E & 0xFFF;
        } else {
            angle = obj->unk29E & 0xFFF;
        }
        speed = 0x100;
        if (angle <= 0x400) {
            diff = obj->unk19E - 0x100;
            speed += (diff * angle) >> 9;
            diff = entry->unk4 - entry->unk0;
            drag = ((diff * angle) >> 9) + entry->unk0;
            diff = entry->unkC - entry->unk8;
            grip = ((diff * angle) >> 9) + entry->unk8;
        } else if (angle >= 0xC00) {
            angle = -angle & 0xFFF;
            diff = obj->unk19C - 0x100;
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
        speed = func_80024300(obj->unk1E0, speed, 8);
        if ((obj->unk190 & 0x800) && entry->unk10 != NULL) {
            entry->unk10(obj);
        }
    } else {
        entry = &D_8006A3D0;
        speed = obj->unk1E0;
        drag = D_8006A3D0.unk0;
        grip = entry->unk8;
    }
    if (obj->unk190 & 0x800) {
        step = func_80024300(obj->unk1A0, drag, 0x10);
        step2 = func_80024300(obj->unk1A4, drag, 0x10);
    } else {
        step = obj->unk1A0;
        step2 = obj->unk1A4;
    }

    x = obj->unk1DC;
    if (obj->unk190 & 0x08000000) {
        obj->unk190 &= ~0x08000000;
        if (speed == 0) {
            step = step2;
        }
        target = obj->unk1E0;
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
    limit = obj->unk1E4;
    clamped = x;
    if (x > limit) {
        clamped = limit;
    } else if (x < -limit) {
        clamped = -limit;
    }
    x = clamped;
    if (obj->unk190 & 0x800) {
        x -= func_80024300(x, grip, 0x10);
    }

    z = obj->unk21C;
    if (obj->unk190 & 0x20000000) {
        target = obj->unk220;
        obj->unk190 &= ~0x20000000;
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
    limit = obj->unk224;
    clamped = z;
    if (z > limit) {
        clamped = limit;
    } else if (z < -limit) {
        clamped = -limit;
    }
    z = clamped;
    if (obj->unk190 & 0x800) {
        z -= func_80024300(z, grip, 0x10);
    }

    y = obj->unk1FC;
    if (obj->unk190 & 0x10000000) {
        if (obj->unk200 == 0) {
            step = obj->unk1AC;
        } else {
            step = obj->unk1A8;
        }
        yTarget = obj->unk200;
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
    limit = obj->unk204;
    yClamped = y;
    if (y > limit) {
        yClamped = limit;
    } else if (y < -limit) {
        yClamped = -limit;
    }
    y = yClamped;
    bob = (obj->unk1BE * D_8007751C) >> 8;
    if ((obj->unk2E4 - obj->unk2F0 > 0 || obj->unk305 == 9) &&
        !(obj->unk190 & 0x80000)) {
        y += bob;
    }

    if (!(obj->unk190 & 0x1000)) {
        x += obj->unk1E8;
        y += obj->unk208;
        z += obj->unk228;
    }
    obj->unk1DC = x;
    obj->unk1FC = y;
    obj->unk21C = z;
    x += obj->unk1EC;
    y += obj->unk20C;
    z += obj->unk22C;
    obj->unk1F0 = x;
    obj->unk210 = y;
    obj->unk230 = z;
}
