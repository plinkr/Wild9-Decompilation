// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 pad5[3];
    s32 min[3];
    s32 max[3];
} func_80027E24_Box;

typedef struct {
    s32 unk0;
    u8 pad4[6];
    u16 unkA;
    u8 padC[0x184];
    s32 unk190;
    s32 unk194;
    u8 pad198[0x28];
    s16 unk1C0;
    u8 pad1C2[0x2A];
    s32 unk1EC;
    s32 unk1F0;
    u8 pad1F4[8];
    s32 unk1FC;
    u8 pad200[0xC];
    s32 unk20C;
    s32 unk210;
    u8 pad214[0x1C];
    s32 unk230;
    u8 pad234[0x78];
    s32 unk2AC;
    void* unk2B0;
    s32 unk2B4;
    s32 unk2B8;
    u8 pad2BC[0x44];
    s16 unk300;
    u8 pad302[0xDA];
    func_80027E24_Box* box;
} func_80027E24_Obj;

s32 func_80027E24(void* arg0, void* arg1, s32 arg2, s32 arg3) {
    s32 self[8];
    s32 other[12];
    func_80027E24_Obj* obj1;
    func_80027E24_Box* box1;
    func_80027E24_Obj* obj0;
    func_80027E24_Box* box0;
    s32 dist;
    s32 dist2;
    s32 limit;
    s32 top;

    obj1 = M2C_FIELD(arg1, func_80027E24_Obj**, 0x10);
    box1 = obj1->box;
    obj0 = M2C_FIELD(arg0, func_80027E24_Obj**, 0x10);
    box0 = obj0->box;
    if (box1->type == 1) {
        return 0;
    }
    self[0] = (box0->max[0] >> 1) + (box0->min[0] >> 1);
    self[1] = (box0->max[1] >> 1) + (box0->min[1] >> 1);
    self[2] = (box0->max[2] >> 1) + (box0->min[2] >> 1);
    self[4] = box0->max[0] - box0->min[0];
    self[5] = box0->max[1] - box0->min[1];
    other[0] = (box1->max[0] >> 1) + (box1->min[0] >> 1);
    other[1] = (box1->max[1] >> 1) + (box1->min[1] >> 1);
    other[2] = (box1->max[2] >> 1) + (box1->min[2] >> 1);
    other[8] = box1->max[0] - box1->min[0];
    other[9] = box1->max[1] - box1->min[1];
    dist = func_80027D78(self, other, obj1->unk300);
    if (arg1 == (void*)D_80077864) {
        other[4] = ((box1->max[0] >> 1) + (box1->min[0] >> 1)) - obj1->unk1F0 -
                   obj0->unk1F0;
        other[5] = (box1->max[1] >> 1) + (box1->min[1] >> 1);
        other[6] = ((box1->max[2] >> 1) + (box1->min[2] >> 1)) - obj1->unk230 -
                   obj0->unk230;
        dist2 = func_80027D78(self, &other[4], obj1->unk300);
    } else {
        dist2 = dist;
    }

    if (dist + (other[8] >> 2) <= (self[4] >> 1) &&
        dist - (other[8] >> 2) >= (-self[4] >> 1) &&
        (((limit = box1->max[1] - (other[9] >> 2), arg2 >= limit) &&
          ((obj1->unk194 & 0x80000) || obj1->unk1FC >= obj0->unk1FC)) ||
         (limit - obj1->unk210 <= arg2 - obj0->unk210 &&
          obj1->unk1FC >= obj0->unk1FC))) {
        obj0->unk190 |= 0x01000000;
        if (arg1 == D_80077938) {
            obj0->unk190 |= 0x80000000;
        }
        if (obj1->unk190 & 0x1000) {
            return 0;
        }
        obj1->unk190 |= 0x02080000;
        top = arg2 + D_8007751C * 2;
        obj1->unk20C += (top - box1->max[1]) >> 1;
        if (obj1->unkA == 0x63) {
            obj1->unk20C += (top - box1->max[1]) >> 2;
        }
        if (obj1->unk210 > obj0->unk210) {
            obj1->unk1FC = func_80024300(obj1->unk1FC, obj1->unk1C0, 8);
            if (-D_8007751C * 2 < obj1->unk1FC) {
                obj1->unk1FC = 0;
            }
        }
        if (obj1->unk2B0 != arg0 &&
            ((obj1->unk2AC & 1) || !(obj0->unk2AC & 0xC))) {
            return 1;
        }
        obj1->unk2B0 = arg0;
        obj1->unk2B4 = obj0->unk0;
        obj1->unk2AC |= 2;
        if (dist > 0) {
            obj1->unk2B8 = -1;
        } else {
            obj1->unk2B8 = 1;
        }
        if (dist + (other[8] >> 1) + (other[8] >> 2) > (self[4] >> 1) &&
            (obj0->unk2AC & 8)) {
            obj1->unk2AC |= 0x20;
        }
        if (dist - (other[8] >> 1) - (other[8] >> 2) < (-self[4] >> 1) &&
            (obj0->unk2AC & 4)) {
            obj1->unk2AC |= 0x10;
        }
        if (dist + (other[8] >> 3) > (self[4] >> 1) && (obj0->unk2AC & 8)) {
            obj1->unk2AC |= 0x80;
        }
        if (dist - (other[8] >> 3) < (-self[4] >> 1) && (obj0->unk2AC & 4)) {
            obj1->unk2AC |= 0x40;
        }
        return 1;
    }

    if (!(dist + (other[8] >> 3) > (self[4] >> 1) && (obj0->unk2AC & 8)) &&
        !(dist - (other[8] >> 3) < (-self[4] >> 1) && (obj0->unk2AC & 4)) &&
        !(obj1->unk2B0 == arg0 && (obj1->unk2AC & 1)) &&
        !((limit = box1->min[1] + (other[9] >> 2)) < arg3 &&
          limit - obj1->unk210 < arg3 - obj0->unk210) &&
        obj1->unk1FC <= obj0->unk1FC) {
        obj0->unk190 |= 0x02000000;
        obj1->unk190 |= 0x01000000;
        if (obj0->unk1FC > 0x40000) {
            obj1->unk190 |= 0x04000000;
        }
        if (obj1->unk190 & 0xC1000) {
            return 0;
        }
        if (obj1->unk194 & 0x80000) {
            return 0;
        }
        obj1->unk20C += arg3 - box1->min[1];
        if (obj1->unk1FC < obj0->unk1FC) {
            obj1->unk1FC = obj0->unk1FC;
        }
        return 0;
    }

    if (dist2 <= 0) {
        obj0->unk190 |= 0x400000;
        obj1->unk190 |= 0x800000;
        if ((obj1->unk2B0 == arg0 || !(obj1->unk2AC & 1)) &&
            (obj0->unk2AC & 4)) {
            obj1->unk2B0 = arg0;
            obj1->unk2B4 = obj0->unk0;
            obj1->unk2B8 = 1;
            obj1->unk2AC |= 0x42;
        } else {
            if ((obj1->unk190 | obj1->unk194) & 0x1000) {
                return 0;
            }
            if (obj0->unk190 & 0x8000) {
                return 0;
            }
            if (-dist < (self[4] + other[8]) >> 1) {
                if (arg1 == (void*)D_80077864) {
                    obj1->unk1EC -= (other[8] >> 1) + (self[4] >> 1) + dist;
                } else {
                    obj1->unk1EC -=
                        ((other[8] >> 1) + (self[4] >> 1) + dist) >> 1;
                }
            }
        }
    } else {
        obj0->unk190 |= 0x800000;
        obj1->unk190 |= 0x400000;
        if ((obj1->unk2B0 == arg0 || !(obj1->unk2AC & 1)) &&
            (obj0->unk2AC & 8)) {
            obj1->unk2B0 = arg0;
            obj1->unk2B4 = obj0->unk0;
            obj1->unk2B8 = -1;
            obj1->unk2AC |= 0x82;
        } else {
            if ((obj1->unk190 | obj1->unk194) & 0x1000) {
                return 0;
            }
            if (obj0->unk190 & 0x8000) {
                return 0;
            }
            if (dist < (self[4] + other[8]) >> 1) {
                if (arg1 == (void*)D_80077864) {
                    obj1->unk1EC += (other[8] >> 1) + (self[4] >> 1) - dist;
                } else {
                    obj1->unk1EC +=
                        ((other[8] >> 1) + (self[4] >> 1) - dist) >> 1;
                }
            }
        }
    }
    return 0;
}
