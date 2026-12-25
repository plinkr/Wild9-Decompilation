// SPDX-License-Identifier: AGPL-3.0-or-later
// The anim module (EntityAnimTick and EntityListsAnimTick): see anim.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "gte.h"
#include "frame.h"
#include "physics.h"
#include "anim.h"
#include "actor.h"
#include "particle_fx.h"

// KxpsFrame mode (head.byte[0]): the part records frame f is posed from. A
// value not listed is halfway from f - 1 to f + 1, except that mode 0 takes
// f's own records on the last frame or when f's index has no bit of the
// clip's blendMask.
#define KXPS_FRAME_KEY 0x1             // f's own records
#define KXPS_FRAME_QUARTER 0x4         // 1/4 of the way from f - 1 to f + 3
#define KXPS_FRAME_HALF_WIDE 0x8       // halfway from f - 2 to f + 2
#define KXPS_FRAME_THREE_QUARTERS 0x10 // 3/4 of the way from f - 3 to f + 1

#define KXPS_PART_HIDDEN 0x1

void EntityAnimTick(Entity* ent) {
    EntityData* data;
    KxpsClip* clip;
    KxpsFrame* frame;
    KxpsPart* partA;
    KxpsPart* partB;
    void (*rotate)(KxpsPart*, KxpsPart*, MATRIX*);
    void (*translate)(KxpsPart*, KxpsPart*, MATRIX*);
    Entity* part;
    VECTOR pos;
    MATRIX m;
    SVECTOR column;
    s32 fall;
    u32 locked;
    s32 clipIndex;
    s32 slope;
    s32 last;
    s32 time;
    s32 mode;
    s32 sc;
    s32 s;
    s32 c;

    data = ent->data;
    clipIndex = data->props.clipRequest;
    data->animFlags &= ~ANIM_ENDED;
    // Standing on a path (flags 0xC0000; EntityMoveOnPath sets 0x40000 on the
    // ground), a slope of 0x156 (30 degrees) or more plays one of the two
    // alternates of the requested clip.
    if ((data->props.flags & PROPS_ON_PATH) && (data->props.flags & 0xC0000)) {
        if (data->props.facing == -1) {
            slope = -data->props.slope & 0xFFF;
        } else {
            slope = data->props.slope & 0xFFF;
        }
        if (slope <= 0x400) {
            if (slope >= 0x156) {
                clipIndex = data->props.clipSlopePos;
            }
        } else if (slope >= 0xC00) {
            slope = -slope & 0xFFF;
            if (slope >= 0x156) {
                clipIndex = data->props.clipSlopeNeg;
            }
        }
    }
    if (clipIndex >= 0 && clipIndex < data->clipCount) {
        data->clip = data->clips[clipIndex];
        data->props.clipCurrent = clipIndex;
    }
    clip = data->clip;
    if (clip == NULL) {
        return;
    }
    fall = FixedMulShift(g_Gravity, data->props.gravityScale, 8);
    time = data->animTime;
    locked = data->lockedParts;
    last = (clip->frameCount - 1) << 8;
    if (time > last) {
        time = last;
        if (data->animFlags & ANIM_PING_PONG) {
            data->animSpeed = -data->animSpeed;
        } else if (data->animFlags & ANIM_LOOP) {
            time = 0;
        }
    } else if (time < 0) {
        time = 0;
        if (data->animFlags & ANIM_PING_PONG) {
            data->animSpeed = -data->animSpeed;
        } else if (data->animFlags & ANIM_LOOP) {
            time = last;
        }
    }
    frame = &clip->frames[time >> 8];
    data->animFrame = frame;
    data->animCurTime = time;
    mode = frame->head.byte[0];
    if ((mode & KXPS_FRAME_KEY) ||
        (mode == 0 && (time >= last || !((time >> 8) & clip->blendMask)))) {
        partA = partB = frame->parts;
        rotate = ExpandKeyRot;
        translate = ExpandKeyTrans;
    } else if (mode & KXPS_FRAME_QUARTER) {
        // Entry points 0xC bytes into the handwritten BlendKeyRotThreeQuarters
        // and BlendKeyTransThreeQuarters, past their argument swap.
        rotate = BlendKeyRotQuarter;
        partA = frame[-1].parts;
        partB = frame[3].parts;
        translate = BlendKeyTransQuarter;
    } else if (mode & KXPS_FRAME_HALF_WIDE) {
        rotate = BlendKeyRotHalf;
        partA = frame[-2].parts;
        partB = frame[2].parts;
        translate = BlendKeyTransHalf;
    } else if (mode & KXPS_FRAME_THREE_QUARTERS) {
        rotate = BlendKeyRotThreeQuarters;
        partA = frame[-3].parts;
        partB = frame[1].parts;
        translate = BlendKeyTransThreeQuarters;
    } else {
        rotate = BlendKeyRotHalf;
        partA = frame[-1].parts;
        partB = frame[1].parts;
        translate = BlendKeyTransHalf;
    }
    // `time` is reused for the next tick's position: a second variable changes
    // the register allocation.
    time += data->animSpeed;
    data->animTime = time;
    if (time > last || time <= 0) {
        data->animFlags |= ANIM_ENDED;
    }
    for (part = ent->parts; part != NULL; part = part->next) {
        if (partA->flags & KXPS_PART_HIDDEN) {
            part->flagsKind.half[0] |= PART_NOT_DRAWN;
        } else {
            part->flagsKind.half[0] &= ~PART_NOT_DRAWN;
            if (part->flagsKind.half[0] & PART_SCATTERED) {
                sc = g_SinCosTable[part->rotX & 0xFFF];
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
            } else if (!(locked & 1)) {
                rotate(partA, partB, &m);
            }
            //! @bug A locked part (ScriptOpAimAtEntity aimed it) gets no
            //! rotation here, so `m` still holds the last posed part's (unset
            //! for the first part) and replaces the aimed matrix below.
            if (part->scaleXY.word != 0x10001000 || part->scaleZ != 0x1000) {
                gte_SetRotMatrix(&m);
                column.vx = part->scaleXY.half[0];
                column.vy = 0;
                column.vz = 0;
                gte_ldv0(&column);
                gte_rtv0();
                column.vx = 0;
                column.vy = part->scaleXY.half[1];
                gte_stclmv(&m.m[0][0]);
                gte_ldv0(&column);
                gte_rtv0();
                column.vy = 0;
                column.vz = part->scaleZ;
                gte_stclmv(&m.m[0][1]);
                gte_ldv0(&column);
                gte_rtv0();
                gte_stclmv(&m.m[0][2]);
            }
            // A scattered part moves by its velocity (velX to velZ, 20.12)
            // under gravity, spins, grows and trails a particle.
            if (part->flagsKind.half[0] & PART_SCATTERED) {
                m.t[0] = part->matrix.t[0] + (part->velX >> 12);
                m.t[1] = part->matrix.t[1] + (part->velY >> 12);
                m.t[2] = part->matrix.t[2] + (part->velZ >> 12);
                part->velY += fall;
                part->rotX += 0xAA;
                part->unk40 += 0xE3;
                part->unk42 += 0x11C;
                part->scaleXY.half[0] += 0xCC;
                part->scaleXY.half[1] += 0xCC;
                part->scaleZ += 0xCC;
                pos.vx = ent->matrix.t[0] + (m.t[0] << 12);
                pos.vy = ent->matrix.t[1] + (m.t[1] << 12);
                pos.vz = ent->matrix.t[2] + (m.t[2] << 12);
                if (g_LogicFrameCount & 1) {
                    SpawnWarmGlow(&pos.vx, data->props.scatterGlowScale);
                }
            } else {
                translate(partA, partB, &m);
            }
            part->matrix = m;
        }
        if (part->flagsKind.half[0] & PART_HIDE) {
            part->flagsKind.half[0] |= PART_NOT_DRAWN;
        }
        partA++;
        partB++;
        locked >>= 1;
    }
}

void EntityListsAnimTick(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    do {
        Entity* node = *p;

        if (node != NULL) {
            do {
                EntityAnimTick(node);
                node = node->next;
            } while (node != NULL);
        }

        i++;
        p++;
    } while (i < ENTITY_LIST_COUNT);
}
