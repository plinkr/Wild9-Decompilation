// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "frame.h"
#include "physics.h"

void func_8002461C(Entity* ent) {
    EntityData* data;
    func_8001FD54_Kxps* anim;
    func_8001FD54_KxpsEntry* frame;
    func_8002461C_Key* key0;
    func_8002461C_Key* key1;
    void (*rotate)(func_8002461C_Key*, func_8002461C_Key*, MATRIX*);
    void (*translate)(func_8002461C_Key*, func_8002461C_Key*, MATRIX*);
    Entity* child;
    VECTOR pos;
    MATRIX m;
    SVECTOR v;
    s32 speed;
    u32 mask;
    s32 index;
    s32 angle;
    s32 last;
    s32 time;
    s32 flags;
    s32 sc;
    s32 s;
    s32 c;

    data = ent->data;
    index = data->props.unkB8;
    data->unk1C &= 0x7F;
    if ((data->props.flags & 0x80) && (data->props.flags & 0xC0000)) {
        if (data->props.unk45 == -1) {
            angle = -data->props.slope & 0xFFF;
        } else {
            angle = data->props.slope & 0xFFF;
        }
        if (angle <= 0x400) {
            if (angle >= 0x156) {
                index = data->props.unkBC;
            }
        } else if (angle >= 0xC00) {
            angle = -angle & 0xFFF;
            if (angle >= 0x156) {
                index = data->props.unkBA;
            }
        }
    }
    if (index >= 0 && index < data->unk1D) {
        data->unk14 = data->unk10[index];
        data->props.unkB6 = index;
    }
    anim = data->unk14;
    if (anim == NULL) {
        return;
    }
    speed = func_80024300(g_Gravity, data->props.gravityScale, 8);
    time = data->unk24;
    mask = data->unk20;
    last = (anim->count - 1) << 8;
    if (time > last) {
        time = last;
        if (data->unk1C & 2) {
            data->unk2C = -data->unk2C;
        } else if (data->unk1C & 1) {
            time = 0;
        }
    } else if (time < 0) {
        time = 0;
        if (data->unk1C & 2) {
            data->unk2C = -data->unk2C;
        } else if (data->unk1C & 1) {
            time = last;
        }
    }
    frame = &anim->entries[time >> 8];
    data->unk18 = frame;
    data->unk28 = time;
    flags = frame->unk0.byte[0];
    if ((flags & 1) ||
        (flags == 0 && (time >= last || !((time >> 8) & anim->unk0)))) {
        key0 = key1 = frame->unk4;
        rotate = func_80024328;
        translate = func_8002455C;
    } else if (flags & 4) {
        // Entry points 0xC bytes into the handwritten BlendKeyRotThreeQuarters
        // and func_800245B8, past their argument swap.
        rotate = BlendKeyRotQuarter;
        key0 = frame[-1].unk4;
        key1 = frame[3].unk4;
        translate = func_800245C4;
    } else if (flags & 8) {
        rotate = func_80024398;
        key0 = frame[-2].unk4;
        key1 = frame[2].unk4;
        translate = func_80024578;
    } else if (flags & 0x10) {
        rotate = BlendKeyRotThreeQuarters;
        key0 = frame[-3].unk4;
        key1 = frame[1].unk4;
        translate = func_800245B8;
    } else {
        rotate = func_80024398;
        key0 = frame[-1].unk4;
        key1 = frame[1].unk4;
        translate = func_80024578;
    }
    time += data->unk2C;
    data->unk24 = time;
    if (time > last || time <= 0) {
        data->unk1C |= 0x80;
    }
    for (child = ent->parts; child != NULL; child = child->next) {
        if (key0->unk0 & 1) {
            child->unkC.half[0] |= 2;
        } else {
            child->unkC.half[0] &= ~2;
            if (child->unkC.half[0] & 0x2000) {
                sc = D_8006FE08[child->unk3E & 0xFFF];
                m.m[0][0] = 0x1000;
                m.m[1][0] = 0;
                m.m[2][0] = 0;
                m.m[0][1] = 0;
                m.m[0][2] = 0;
                // Each half next to its stores: computed together, the word
                // load splits into two lh.
                c = (s16)sc;
                m.m[1][1] = c;
                s = sc >> 16;
                m.m[2][1] = s;
                m.m[1][2] = -s;
                m.m[2][2] = c;
            } else if (!(mask & 1)) {
                rotate(key0, key1, &m);
            }
            if (child->unk38.word != 0x10001000 || child->unk3C != 0x1000) {
                gte_SetRotMatrix(&m);
                v.vx = child->unk38.half[0];
                v.vy = 0;
                v.vz = 0;
                gte_ldv0(&v);
                gte_rtv0();
                v.vx = 0;
                v.vy = child->unk38.half[1];
                gte_stclmv(&m.m[0][0]);
                gte_ldv0(&v);
                gte_rtv0();
                v.vy = 0;
                v.vz = child->unk3C;
                gte_stclmv(&m.m[0][1]);
                gte_ldv0(&v);
                gte_rtv0();
                gte_stclmv(&m.m[0][2]);
            }
            if (child->unkC.half[0] & 0x2000) {
                m.t[0] = child->matrix.t[0] + (child->unk44 >> 12);
                m.t[1] = child->matrix.t[1] + (child->unk48 >> 12);
                m.t[2] = child->matrix.t[2] + (child->unk4C >> 12);
                child->unk48 += speed;
                child->unk3E += 0xAA;
                child->unk40 += 0xE3;
                child->unk42 += 0x11C;
                child->unk38.half[0] += 0xCC;
                child->unk38.half[1] += 0xCC;
                child->unk3C += 0xCC;
                pos.vx = ent->matrix.t[0] + (m.t[0] << 12);
                pos.vy = ent->matrix.t[1] + (m.t[1] << 12);
                pos.vz = ent->matrix.t[2] + (m.t[2] << 12);
                if (g_LogicFrameCount & 1) {
                    func_8005197C(&pos, data->props.unk40);
                }
            } else {
                translate(key0, key1, &m);
            }
            child->matrix = m;
        }
        if (child->unkC.half[0] & 0x1000) {
            child->unkC.half[0] |= 2;
        }
        key0++;
        key1++;
        mask >>= 1;
    }
}
