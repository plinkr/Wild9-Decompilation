// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "physics.h"
#include "world.h"

s32 func_80027E24(Entity* arg0, Entity* arg1, s32 arg2, s32 arg3) {
    s32 self[8];
    s32 other[12];
    EntityData* obj1;
    CollisionBox* box1;
    EntityData* obj0;
    CollisionBox* box0;
    s32 dist;
    s32 dist2;
    s32 limit;
    s32 top;

    obj1 = arg1->data;
    box1 = obj1->unk3DC;
    obj0 = arg0->data;
    box0 = obj0->unk3DC;
    if (box1->type == 1) {
        return 0;
    }
    self[0] = (box0->bounds.max[0] >> 1) + (box0->bounds.min[0] >> 1);
    self[1] = (box0->bounds.max[1] >> 1) + (box0->bounds.min[1] >> 1);
    self[2] = (box0->bounds.max[2] >> 1) + (box0->bounds.min[2] >> 1);
    self[4] = box0->bounds.max[0] - box0->bounds.min[0];
    self[5] = box0->bounds.max[1] - box0->bounds.min[1];
    other[0] = (box1->bounds.max[0] >> 1) + (box1->bounds.min[0] >> 1);
    other[1] = (box1->bounds.max[1] >> 1) + (box1->bounds.min[1] >> 1);
    other[2] = (box1->bounds.max[2] >> 1) + (box1->bounds.min[2] >> 1);
    other[8] = box1->bounds.max[0] - box1->bounds.min[0];
    other[9] = box1->bounds.max[1] - box1->bounds.min[1];
    dist = func_80027D78(self, other, obj1->pathState.angle);
    if (arg1 == D_80077864) {
        other[4] =
            ((box1->bounds.max[0] >> 1) + (box1->bounds.min[0] >> 1)) -
            obj1->props.velocity[0].unk14 - obj0->props.velocity[0].unk14;
        other[5] = (box1->bounds.max[1] >> 1) + (box1->bounds.min[1] >> 1);
        other[6] =
            ((box1->bounds.max[2] >> 1) + (box1->bounds.min[2] >> 1)) -
            obj1->props.velocity[2].unk14 - obj0->props.velocity[2].unk14;
        dist2 = func_80027D78(self, &other[4], obj1->pathState.angle);
    } else {
        dist2 = dist;
    }

    if (dist + (other[8] >> 2) <= (self[4] >> 1) &&
        dist - (other[8] >> 2) >= (-self[4] >> 1) &&
        (((limit = box1->bounds.max[1] - (other[9] >> 2), arg2 >= limit) &&
          ((obj1->props.unk4 & 0x80000) ||
           obj1->props.velocity[1].speed >= obj0->props.velocity[1].speed)) ||
         (limit - obj1->props.velocity[1].unk14 <=
              arg2 - obj0->props.velocity[1].unk14 &&
          obj1->props.velocity[1].speed >= obj0->props.velocity[1].speed))) {
        obj0->props.flags |= 0x01000000;
        if (arg1 == g_PlayerEntity) {
            obj0->props.flags |= 0x80000000;
        }
        if (obj1->props.flags & 0x1000) {
            return 0;
        }
        obj1->props.flags |= 0x02080000;
        top = arg2 + g_Gravity * 2;
        obj1->props.velocity[1].unk10 += (top - box1->bounds.max[1]) >> 1;
        if (obj1->unkA == 0x63) {
            obj1->props.velocity[1].unk10 += (top - box1->bounds.max[1]) >> 2;
        }
        if (obj1->props.velocity[1].unk14 > obj0->props.velocity[1].unk14) {
            obj1->props.velocity[1].speed = func_80024300(
                obj1->props.velocity[1].speed, obj1->props.unk30, 8);
            if (-g_Gravity * 2 < obj1->props.velocity[1].speed) {
                obj1->props.velocity[1].speed = 0;
            }
        }
        if (obj1->props.unk120 != arg0 &&
            ((obj1->props.unk11C & 1) || !(obj0->props.unk11C & 0xC))) {
            return 1;
        }
        obj1->props.unk120 = arg0;
        obj1->props.unk124 = obj0->unk0;
        obj1->props.unk11C |= 2;
        if (dist > 0) {
            obj1->props.unk128 = -1;
        } else {
            obj1->props.unk128 = 1;
        }
        if (dist + (other[8] >> 1) + (other[8] >> 2) > (self[4] >> 1) &&
            (obj0->props.unk11C & 8)) {
            obj1->props.unk11C |= 0x20;
        }
        if (dist - (other[8] >> 1) - (other[8] >> 2) < (-self[4] >> 1) &&
            (obj0->props.unk11C & 4)) {
            obj1->props.unk11C |= 0x10;
        }
        if (dist + (other[8] >> 3) > (self[4] >> 1) &&
            (obj0->props.unk11C & 8)) {
            obj1->props.unk11C |= 0x80;
        }
        if (dist - (other[8] >> 3) < (-self[4] >> 1) &&
            (obj0->props.unk11C & 4)) {
            obj1->props.unk11C |= 0x40;
        }
        return 1;
    }

    if (!(dist + (other[8] >> 3) > (self[4] >> 1) &&
          (obj0->props.unk11C & 8)) &&
        !(dist - (other[8] >> 3) < (-self[4] >> 1) &&
          (obj0->props.unk11C & 4)) &&
        !(obj1->props.unk120 == arg0 && (obj1->props.unk11C & 1)) &&
        !((limit = box1->bounds.min[1] + (other[9] >> 2)) < arg3 &&
          limit - obj1->props.velocity[1].unk14 <
              arg3 - obj0->props.velocity[1].unk14) &&
        obj1->props.velocity[1].speed <= obj0->props.velocity[1].speed) {
        obj0->props.flags |= 0x02000000;
        obj1->props.flags |= 0x01000000;
        if (obj0->props.velocity[1].speed > 0x40000) {
            obj1->props.flags |= 0x04000000;
        }
        if (obj1->props.flags & 0xC1000) {
            return 0;
        }
        if (obj1->props.unk4 & 0x80000) {
            return 0;
        }
        obj1->props.velocity[1].unk10 += arg3 - box1->bounds.min[1];
        if (obj1->props.velocity[1].speed < obj0->props.velocity[1].speed) {
            obj1->props.velocity[1].speed = obj0->props.velocity[1].speed;
        }
        return 0;
    }

    if (dist2 <= 0) {
        obj0->props.flags |= 0x400000;
        obj1->props.flags |= 0x800000;
        if ((obj1->props.unk120 == arg0 || !(obj1->props.unk11C & 1)) &&
            (obj0->props.unk11C & 4)) {
            obj1->props.unk120 = arg0;
            obj1->props.unk124 = obj0->unk0;
            obj1->props.unk128 = 1;
            obj1->props.unk11C |= 0x42;
        } else {
            if ((obj1->props.flags | obj1->props.unk4) & 0x1000) {
                return 0;
            }
            if (obj0->props.flags & 0x8000) {
                return 0;
            }
            if (-dist < (self[4] + other[8]) >> 1) {
                if (arg1 == D_80077864) {
                    obj1->props.velocity[0].unk10 -=
                        (other[8] >> 1) + (self[4] >> 1) + dist;
                } else {
                    obj1->props.velocity[0].unk10 -=
                        ((other[8] >> 1) + (self[4] >> 1) + dist) >> 1;
                }
            }
        }
    } else {
        obj0->props.flags |= 0x800000;
        obj1->props.flags |= 0x400000;
        if ((obj1->props.unk120 == arg0 || !(obj1->props.unk11C & 1)) &&
            (obj0->props.unk11C & 8)) {
            obj1->props.unk120 = arg0;
            obj1->props.unk124 = obj0->unk0;
            obj1->props.unk128 = -1;
            obj1->props.unk11C |= 0x82;
        } else {
            if ((obj1->props.flags | obj1->props.unk4) & 0x1000) {
                return 0;
            }
            if (obj0->props.flags & 0x8000) {
                return 0;
            }
            if (dist < (self[4] + other[8]) >> 1) {
                if (arg1 == D_80077864) {
                    obj1->props.velocity[0].unk10 +=
                        (other[8] >> 1) + (self[4] >> 1) - dist;
                } else {
                    obj1->props.velocity[0].unk10 +=
                        ((other[8] >> 1) + (self[4] >> 1) - dist) >> 1;
                }
            }
        }
    }
    return 0;
}
