// SPDX-License-Identifier: AGPL-3.0-or-later
// The sprite module (EntityShadowsDraw to SpriteInit): see sprite.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "rotate.h"
#include "heap.h"
#include "sprite_table.h"
#include "prim.h"
#include "gte.h"
#include "frame.h"
#include "main.h"
#include "physics.h"
#include "sprite.h"
#include "particle.h"
#include "actor.h"

// pathState.flags: the entity casts a shadow (script object field 0x61 of
// s_EntityVars; 0x62 and 0x63 are props.shadowWidth and shadowLength).
#define PATH_STATE_SHADOW 0x40
#define SHADOW_SHEET 29

// Shadows are frame 0 of sheet SHADOW_SHEET, laid on the ground and shrunk as
// the entity rises. `buf` fills from its end so its unused start can be freed.
void EntityShadowsDraw(void) {
    MATRIX m;
    Sprite shadow;
    MATRIX cam;
    MATRIX* saved;
    u8* buf;
    u8* p;
    s32 list;
    Entity* ent;
    EntityData* data;
    s32 ground;
    s32 shrink;
    s32 width;
    s32 length;
    s16 pitch;
    s16 yaw;

    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    buf = HeapAllocTop(g_EntityPoolSize * sizeof(POLY_FT4));
    if (buf == NULL) {
        //! @bug Returns without restoring g_CameraMatrix, which keeps pointing
        //! at the dead `cam`: ParticlesUpdateDraw copies it next.
        return;
    }
    p = buf + (g_EntityPoolSize - 1) * sizeof(POLY_FT4);
    for (list = 0; list < ENTITY_LIST_COUNT; list++) {
        for (ent = g_EntityLists[list]; ent != NULL; ent = ent->next) {
            data = ent->data;
            if (!(data->pathState.flags.half[0] & PATH_STATE_SHADOW) ||
                data->pathState.surface == SURFACE_DEATH_FALL) {
                continue;
            }
            if (data->props.flags & 0x80000) {
                ground = data->pathState.y >> 12;
            } else {
                ground = data->pathState.groundY >> 12;
            }
            shrink = (ground - (data->pathState.y >> 12)) >> 3;
            width = (data->props.shadowWidth - shrink) << 4;
            length = (data->props.shadowLength - shrink) << 4;
            if (width <= 0 || length <= 0) {
                continue;
            }
            shadow.scale = 0x100;
            shadow.flags = SPRITE_ORIENTED;
            shadow.color.c.r = 0x30;
            shadow.color.c.g = 0x30;
            shadow.color.c.b = 0x30;
            shadow.frame = 0;
            m.m[0][0] = width;
            m.m[1][0] = 0;
            m.m[2][0] = 0;
            m.m[0][1] = 0;
            m.m[1][1] = length;
            m.m[2][1] = 0;
            m.m[0][2] = 0;
            m.m[1][2] = 0;
            m.m[2][2] = 0x1000;
            m.pad = 0;
            shadow.sheet = g_SpriteTable[SHADOW_SHEET].sheet;

            pitch = 0x400;
            if (data->props.facing == 1) {
                pitch += data->props.slope;
            } else {
                pitch -= data->props.slope;
            }
            ROT_X(m, pitch);

            yaw = data->props.rot[1].angle + data->props.facingAngle;
            if (data->props.flags & 0x400) {
                yaw += data->pathState.angle;
            }
            ROT_Y(m, yaw);

            m.t[0] = ent->matrix.t[0] >> 12;
            m.t[1] = ground - 0x10;
            m.t[2] = ent->matrix.t[2] >> 12;
            p -= SpriteDraw(&shadow, &m, (POLY_FT4*)p);
        }
    }
    if (p == buf + (g_EntityPoolSize - 1) * sizeof(POLY_FT4)) {
        HeapFree(buf);
    } else {
        HeapFreeDeferred(HeapShrinkFront(buf, p));
    }
    g_CameraMatrix = saved;
}

// m = m * R, R a rotation of `a` about x or z, or a scale of x and y that
// zeroes z: by `a` (MATRIX_SCALE), or x by `a` and y by `b` (MATRIX_SCALE_XY).
void MatrixRotScale(MATRIX* m, s32 mode, s32 a, s32 b) {
    SVECTOR v;
    s32 sine;
    s32 cosine;
    s32 entry;

    gte_SetRotMatrix(m);
    sine = 0;
    cosine = 0;
    if (mode == MATRIX_ROT_X || mode == MATRIX_ROT_Z) {
        entry = g_SinCosTable[a & 0xFFF];
        sine = entry >> 16;
        cosine = (s16)entry;
    }

    switch (mode) {
    case MATRIX_ROT_X:
        v.vx = 0x1000;
        v.vy = 0;
        v.vz = 0;
        break;
    case MATRIX_ROT_Z:
        v.vx = cosine;
        v.vy = sine;
        v.vz = 0;
        break;
    case MATRIX_SCALE:
    case MATRIX_SCALE_XY:
        v.vx = a;
        v.vy = 0;
        v.vz = 0;
        break;
    }
    gte_ldv0(&v);
    gte_rtv0();

    switch (mode) {
    case MATRIX_ROT_X:
        v.vx = 0;
        v.vy = cosine;
        v.vz = sine;
        break;
    case MATRIX_ROT_Z:
        v.vx = -sine;
        v.vy = cosine;
        v.vz = 0;
        break;
    case MATRIX_SCALE:
        v.vx = 0;
        v.vy = a;
        v.vz = 0;
        break;
    case MATRIX_SCALE_XY:
        v.vx = 0;
        v.vy = b;
        v.vz = 0;
        break;
    }
    gte_stclmv(&m->m[0][0]);
    gte_ldv0(&v);
    gte_rtv0();

    switch (mode) {
    case MATRIX_ROT_X:
        v.vx = 0;
        v.vy = -sine;
        v.vz = cosine;
        break;
    case MATRIX_ROT_Z:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        break;
    case MATRIX_SCALE:
    case MATRIX_SCALE_XY:
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        break;
    }
    gte_stclmv(&m->m[0][1]);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stclmv(&m->m[0][2]);
}

// Returns the size of the POLY_FT4 it links, at `prim` or in a deferred-free
// block of its own when NULL, or 0 when it draws nothing. Scales `m` in place.
s32 SpriteDraw(Sprite* sprite, MATRIX* m, POLY_FT4* prim) {
    MATRIX view;
    SVECTOR column;
    VECTOR pos;
    VECTOR low;
    SVECTOR corner[4];
    s32 otz;
    SpriteFrame* frame;
    u32* ot;
    u8 t;

    if (sprite->sheet == NULL) {
        return 0;
    }
    frame = &sprite->sheet->frames[sprite->frame];
    if (prim == NULL) {
        prim = HeapAllocTop(sizeof(POLY_FT4));
        if (prim == NULL) {
            return 0;
        }
        HeapFreeDeferred(prim);
    }
    if (sprite->flags & SPRITE_SCREEN) {
        if (sprite->flags & SPRITE_SCALE_XY) {
            MatrixRotScale(
                m, MATRIX_SCALE_XY, sprite->scale << 4, sprite->scaleY << 4);
        } else if (sprite->scale != 0x100) {
            MatrixRotScale(m, MATRIX_SCALE, sprite->scale << 4, 0);
        }
        gte_SetRotMatrix(m);
        m->t[2] = g_Screen.projDist;
        gte_SetTransMatrix(m);
        corner[2].vx = corner[0].vx = frame->x0;
        corner[1].vx = corner[3].vx = frame->x1;
        corner[1].vy = corner[0].vy = frame->y0;
        corner[2].vy = corner[3].vy = frame->y1;
        corner[0].vz = 0;
        corner[1].vz = 0;
        corner[2].vz = 0;
        corner[3].vz = 0;
        gte_ldv3(&corner[0], &corner[1], &corner[2]);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&corner[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        setRGBC0(prim, sprite->color.word);
        otz = 2;
    } else {
        // The light matrix holds the camera's rotation (CameraUpdate). The
        // position goes through it split at bit 15: IR registers hold 16 bits.
        pos.vx = m->t[0] >> 15;
        pos.vy = m->t[1] >> 15;
        pos.vz = m->t[2] >> 15;
        gte_ldlvl(&pos);
        gte_llir_sf0();
        low.vx = m->t[0] & 0x7FFF;
        low.vy = m->t[1] & 0x7FFF;
        low.vz = m->t[2] & 0x7FFF;
        gte_stlvnl(&pos);
        gte_ldlvl(&low);
        gte_llir();
        pos.vx <<= 3;
        pos.vy <<= 3;
        pos.vz <<= 3;
        gte_stlvnl(&low);
        pos.vx += low.vx;
        pos.vy += low.vy;
        pos.vz += low.vz;
        if (sprite->flags & SPRITE_ORIENTED) {
            column.vx = m->m[0][0];
            column.vy = m->m[1][0];
            column.vz = m->m[2][0];
            gte_ldv0(&column);
            gte_llv0();
            column.vx = m->m[0][1];
            column.vy = m->m[1][1];
            column.vz = m->m[2][1];
            gte_stclmv(&view.m[0][0]);
            gte_ldv0(&column);
            gte_llv0();
            column.vx = m->m[0][2];
            column.vy = m->m[1][2];
            column.vz = m->m[2][2];
            pos.vx += g_CameraMatrix->t[0];
            gte_stclmv(&view.m[0][1]);
            gte_ldv0(&column);
            gte_llv0();
            pos.vy += g_CameraMatrix->t[1];
            pos.vz += g_CameraMatrix->t[2];
            gte_stclmv(&view.m[0][2]);
            gte_SetTransVector(&pos);
            if (sprite->scale != 0x100) {
                MatrixRotScale(&view, MATRIX_SCALE, sprite->scale << 4, 0);
            }
            gte_SetRotMatrix(&view);
        } else {
            pos.vx += g_CameraMatrix->t[0];
            pos.vy += g_CameraMatrix->t[1];
            pos.vz += g_CameraMatrix->t[2];
            gte_SetTransVector(&pos);
            if (sprite->flags & SPRITE_SCALE_XY) {
                MatrixRotScale(m, MATRIX_SCALE_XY, sprite->scale << 4,
                               sprite->scaleY << 4);
            } else if (sprite->scale != 0x100) {
                MatrixRotScale(m, MATRIX_SCALE, sprite->scale << 4, 0);
            }
            gte_SetRotMatrix(m);
        }
        corner[2].vx = corner[0].vx = frame->x0 << 4;
        corner[1].vx = corner[3].vx = frame->x1 << 4;
        corner[1].vy = corner[0].vy = frame->y0 << 4;
        corner[2].vy = corner[3].vy = frame->y1 << 4;
        corner[0].vz = 0;
        corner[1].vz = 0;
        corner[2].vz = 0;
        corner[3].vz = 0;
        gte_ldv3(&corner[0], &corner[1], &corner[2]);
        gte_rtpt();
        gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
        gte_ldv0(&corner[3]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        gte_avsz4();
        gte_stotz(&otz);
        gte_ldrgb(&sprite->color);
        gte_dpcs();
        gte_strgb(&prim->r0);
        gte_stsxy(&sprite->screenXY);
    }
    if (otz >= 2 && otz <= g_Screen.maxOtz) {
        copyUV0Clut(prim, frame);
        copyUV1TPage(prim, frame);
        prim->v1 = frame->v0;
        prim->u2 = frame->u0;
        prim->v2 = frame->v1;
        copyUV3(prim, &frame->u1);
        if (sprite->flags & SPRITE_FLIP_X) {
            t = prim->u0;
            prim->u0 = prim->u1;
            prim->u1 = t;
            t = prim->u2;
            prim->u2 = prim->u3;
            prim->u3 = t;
        }
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            prim->code = 0x2E;
        } else {
            prim->code = 0x2C;
        }
        g_SpriteDrawCount++;
        ot = g_CurOt;
        prim->tag = ot[otz] | 0x09000000;
        ot[otz] = (u32)prim & 0xFFFFFF;
        return sizeof(POLY_FT4);
    }
    return 0;
}

// While the game is paused (g_ScriptGlobals.vars.pauseFlags) the particles are
// still drawn, but not updated.
void ParticlesUpdateDraw(void) {
    MATRIX m;
    MATRIX cam;
    MATRIX* saved;
    POLY_FT4* prims;
    POLY_FT4* prim;
    Particle* particle;
    Particle* next;
    u8* color;
    s8* step;
    s32 value;
    s32 count;
    s32 sc;
    s32 sin;
    s32 cos;
    s32 i;

    g_ParticleDrawCount = 0;
    if (g_ParticleCount <= 0) {
        return;
    }
    prim = NULL;
    prims = HeapAllocTop(g_ParticleCount * sizeof(POLY_FT4));
    if (prims != NULL) {
        prim = prims + g_ParticleCount - 1;
    }
    particle = g_ActiveParticles;
    saved = g_CameraMatrix;
    g_CameraMatrix = &cam;
    cam = *saved;
    while (particle != NULL) {
        next = particle->next;
        if (particle->delay != 0) {
            if (g_ScriptGlobals.vars.pauseFlags == 0) {
                particle->delay--;
            }
        } else {
            if (g_ScriptGlobals.vars.pauseFlags == 0 &&
                particle->update != NULL) {
                particle->update(particle);
            }
            sc = g_SinCosTable[particle->rotY & 0xFFF];
            sin = sc >> 16;
            cos = (s16)sc;
            m.m[0][0] = cos;
            m.m[1][0] = 0;
            m.m[2][0] = -sin;
            m.m[0][1] = 0;
            m.m[1][1] = 0x1000;
            m.m[2][1] = 0;
            m.m[0][2] = sin;
            m.m[1][2] = 0;
            m.m[2][2] = cos;
            if (particle->rotX & 0xFFF) {
                MatrixRotScale(&m, MATRIX_ROT_X, particle->rotX, 0);
            }
            if (particle->rotZ & 0xFFF) {
                MatrixRotScale(&m, MATRIX_ROT_Z, particle->rotZ, 0);
            }
            if (g_ScriptGlobals.vars.pauseFlags == 0) {
                particle->rotX += particle->spinX;
                particle->rotY += particle->spinY;
                particle->rotZ += particle->spinZ;
            }
            m.t[0] = particle->x >> 12;
            m.t[1] = particle->y >> 12;
            m.t[2] = particle->z >> 12;
            particle->sprite->color = particle->color.word;
            if (SpriteDraw(particle->sprite, &m, prim)) {
                g_ParticleDrawCount++;
                if (prim != NULL) {
                    prim--;
                }
            }
            if (g_ScriptGlobals.vars.pauseFlags == 0) {
                if ((particle->flags & PARTICLE_NO_LIFE) ||
                    --particle->color.c.life != 0) {
                    color = particle->color.rgb;
                    step = particle->color.c.step;
                    count = 3;
                    for (i = 0; i < 3; i++) {
                        value = *color + *step;
                        if (value <= 0) {
                            value = 0;
                            count--;
                        } else if (value > 0xFF) {
                            value = 0xFF;
                        }
                        *color = value;
                        color++;
                        step++;
                    }
                    if (count == 0 && (particle->flags & PARTICLE_FADE_END)) {
                        particle->color.c.life = 1;
                    }
                    if (particle->scaleStep != 0 &&
                        (particle->sprite->scale += particle->scaleStep) <= 0 &&
                        (particle->flags & PARTICLE_SHRINK_END)) {
                        particle->color.c.life = 1;
                    }
                    particle->velX += particle->accelX;
                    particle->velY += particle->accelY;
                    particle->velZ += particle->accelZ;
                    particle->x += particle->velX;
                    particle->y += particle->velY;
                    particle->z += particle->velZ;
                } else {
                    ParticleFree(particle);
                }
            }
        }
        particle = next;
    }
    if (prims != NULL) {
        HeapFreeDeferred(HeapShrinkFront(prims, prim));
    }
    g_CameraMatrix = saved;
}

// Advances the animation of every active particle; one whose animation
// wraps ends at its next update unless PARTICLE_LOOP.
void ParticlesTickFrames(void) {
    Particle* particle;

    for (particle = g_ActiveParticles; particle != NULL;
         particle = particle->next) {
        if ((particle->delay == 0) &&
            (SpriteTickFrame(particle->sprite) != 0) &&
            !(particle->flags & PARTICLE_LOOP)) {
            particle->color.c.life = 1;
        }
    }
}

// Shows the frame at `framePos`, then advances it by the signed `frameStep`.
// Returns 1 when it wraps around the sheet's `frameCount` frames.
s32 SpriteTickFrame(Sprite* sprite) {
    SpriteSheet* sheet = sprite->sheet;

    if (sheet == NULL) {
        return 0;
    }
    sprite->frame = (u16)sprite->framePos >> 8;
    sprite->framePos += sprite->frameStep;
    if (sprite->frameStep >= 0) {
        if (sprite->framePos < 0) {
            sprite->framePos = 0;
        }
        if (sprite->framePos >> 8 >= sheet->frameCount) {
            sprite->framePos = 0;
            return 1;
        }
    } else {
        if (sprite->framePos >> 8 > sheet->frameCount) {
            sprite->framePos = (sheet->frameCount << 8) - 1;
        }
        if (sprite->framePos <= 0) {
            sprite->framePos = (sheet->frameCount << 8) - 1;
            return 1;
        }
    }
    return 0;
}

// Binds `sprite` to the sheet in slot `index` of g_SpriteTable; when the slot
// holds one, resets its flags, frame, step, scale and colour and returns 1.
s32 SpriteInit(Sprite* sprite, s32 index) {
    SpriteSheet* sheet;

    if (index < SPRITE_TABLE_SIZE) {
        sheet = g_SpriteTable[index].sheet;
        sprite->sheet = sheet;
        // The goto keeps the ROM's `bnez` and puts the defaults after the
        // `return 0` block; a plain nested `if` inverts the branch.
        if (sheet != NULL) {
            goto in_use;
        }
    }
    return 0;

in_use:
    sprite->flags = 0;
    sprite->frame = 0;
    sprite->framePos = 0;
    sprite->frameStep = 0x100;
    sprite->color.c.r = 0x80;
    sprite->color.c.g = 0x80;
    sprite->color.c.b = 0x80;
    sprite->scale = 0x100;
    return 1;
}
