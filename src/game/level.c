// SPDX-License-Identifier: AGPL-3.0-or-later
// The level module (SpriteFrameDraw to LevelLogicFrame): the level table, the
// loading screen, loading a level and its per-frame update.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "prim.h"
#include "frame.h"
#include "main.h"
#include "tiles.h"
#include "level.h"
#include "physics.h"
#include "path.h"
#include "world.h"
#include "cd.h"
#include "heap.h"
#include "rng.h"
#include "cdd.h"
#include "anim.h"
#include "collision_box.h"
#include "text.h"
#include "sprite_table.h"
#include "sprite.h"
#include "particle.h"
#include "actor.h"
#include "collision.h"
#include "entity_event.h"
#include "script_native.h"
#include "script.h"
#include "ride.h"
#include "entity_script.h"
#include "trigger.h"
#include "entity_point.h"
#include "sound.h"
#include "particle_fx.h"
#include "hud.h"
#include "script_globals.h"
#include "prof.h"

static s32 s_FarColor[3] = {0, 0, 0};
static LevelTableEntry s_LevelTable[LEVEL_COUNT] = {
    {{32, 33, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x1},                    // 0
    {{35, 36, 37, -2, 38, 39}, {34, 34, 34, 34, 34}, 40, 0x4},          // 1
    {{42, 43, 44, -2, 45, 46}, {41, 41, 41, 41, 41}, 47, 0x4},          // 2
    {{94, 84, 96, -2, 85, 86}, {93, 93, 93, 93, 93}, 0, 0x4},           // 3
    {{73, 74, 75, 76, 77, 0}, {72, 72, 72, 72, 72}, 0, 0x4},            // 4
    {{55, 84, 57, -2, 85, 86}, {54, 54, 54, 54, 54}, 0, 0x4},           // 5
    {{100, 84, 102, -2, 85, 86}, {99, 99, 99, 99, 99}, 0, 0x4},         // 6
    {{79, 80, 81, -2, 82, 83}, {78, 78, 78, 78, 78}, 0, 0x24},          // 7
    {{67, 68, 69, -2, 70, 71}, {66, 66, 66, 66, 66}, 0, 0x4},           // 8
    {{106, 84, 108, -2, 85, 86}, {105, 105, 105, 105, 105}, 0, 0x4},    // 9
    {{48, 50, 51, -2, 52, 53}, {49, 49, 49, 49, 49}, 0, 0x4},           // 10
    {{61, 84, 63, -2, 85, 86}, {60, 60, 60, 60, 60}, 0, 0x4},           // 11
    {{0, 0, 0, 0, 0, 0}, {34, 34, 34, 34, 34}, 0, 0x4},                 // 12
    {{112, 84, 114, -2, 85, 86}, {111, 111, 111, 111, 111}, 0, 0x14},   // 13
    {{88, 89, 90, 91, 92, 0}, {87, 87, 87, 87, 87}, 0, 0x4},            // 14
    {{0, 0, 0, 0, 0, 0}, {21, 21, 21, 21, 21}, 0, 0xA},                 // 15
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 16
    {{0, 0, 0, 0, 0, 0}, {13, 13, 13, 13, 13}, 0, 0x2},                 // 17
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 18
    {{0, 0, 0, 0, 0, 0}, {93, 93, 93, 93, 93}, 0, 0x0},                 // 19
    {{0, 0, 0, 0, 0, 0}, {54, 54, 54, 54, 54}, 0, 0x0},                 // 20
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 21
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 22
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 23
    {{118, 119, 120, -2, 121, 122}, {117, 117, 117, 117, 117}, 0, 0x4}, // 24
    {{0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1}, 0, 0x0},                      // 25
    {{0, 0, 0, 0, 0, 0}, {6, 6, 6, 6, 6}, 0, 0x0},                      // 26
    {{0, 0, 0, 0, 0, 0}, {5, 5, 5, 5, 5}, 0, 0x0},                      // 27
    {{0, 0, 0, 0, 0, 0}, {7, 7, 7, 7, 7}, 0, 0x0},                      // 28
    {{0, 0, 0, 0, 0, 0}, {2, 2, 2, 2, 2}, 0, 0x0},                      // 29
    {{0, 0, 0, 0, 0, 0}, {4, 4, 4, 4, 4}, 0, 0x0},                      // 30
    {{0, 0, 0, 0, 0, 0}, {3, 3, 3, 3, 3}, 0, 0x0},                      // 31
    {{0, 0, 0, 0, 0, 0}, {8, 8, 8, 8, 8}, 0, 0x0},                      // 32
    {{0, 0, 0, 0, 0, 0}, {12, 12, 12, 12, 12}, 0, 0x2},                 // 33
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 34
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 35
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                      // 36
    {{0, 0, 0, 0, 0, 0}, {9, 9, 9, 9, 9}, 0, 0x2},                      // 37
    {{0, 0, 0, 0, 0, 0}, {10, 10, 10, 10, 10}, 0, 0x2},                 // 38
    {{0, 0, 0, 0, 0, 0}, {11, 11, 11, 11, 11}, 0, 0x2},                 // 39
    {{0, 0, 0, 0, 0, 0}, {14, 14, 14, 14, 14}, 0, 0xA},                 // 40
    {{23, 28, 29, 30, 31, 0}, {22, 22, 22, 22, 22}, 0, 0x0},            // 41
    {{15, 16, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                    // 42
    {{19, 20, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                    // 43
    {{17, 18, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0x0},                    // 44
};

static s32 s_FogNear = 15000;
static s32 s_FogFar = 24576;
static s32 s_FogScreenDist = 261;
// The GTE's DQA and DQB, which only func_800242D8 (blend) reads. Its place
// says this module or physics; level is a choice.
s32 D_80077514[2] = {-0x8000, 0x02A19489};

// Tentative definition: a common in the ROM.
Entity* g_CameraEntity;

void SpriteFrameDraw(s32 x, s32 y, u32 sheet, s32 index) {
    SpriteSheet* obj;
    SpriteFrame* frame;
    SpritePrim* prim;
    u32* ot;

    if (sheet < SPRITE_TABLE_SIZE) {
        obj = g_SpriteTable[sheet].sheet;
        if (obj != NULL && index < obj->frameCount) {
            frame = &obj->frames[index];
            prim = HeapAlloc(sizeof(SpritePrim));
            if (prim != NULL) {
                HeapFreeDeferred(prim);
                prim->sprt.x0 = x;
                prim->sprt.y0 = y;
                prim->sprt.w = frame->x1 - frame->x0;
                prim->sprt.h = frame->y1 - frame->y0;
                copyUV0Clut(&prim->sprt, frame);
                if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
                    setRGBC0(&prim->sprt, 0x66808080);
                } else {
                    setRGBC0(&prim->sprt, 0x64808080);
                }
                addPrimLen(g_CurOt, &prim->sprt, 4);
                setDrawTPage(&prim->tpage, 1, 1, frame->tpage);
                ot = g_CurOt;
                prim->tpage.tag = *ot | (prim->tpage.tag & 0xFF000000);
                *ot = (u32)&prim->tpage & 0xFFFFFF;
            }
        }
    }
}

s32 LevelLoadingScreen(void) {
    RECT rect;
    LevelTableEntry* level;
    s32* offsets;
    s32 i;
    s32 x;
    s32 y;

    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    if (D_8007B350.vars.nextLevel >= LEVEL_COUNT) {
        return 0;
    }
    D_8007B350.vars.unkC8 = 0;
    level = &s_LevelTable[D_8007B350.vars.nextLevel];
    DrawSync(0);
    BgColorReset();
    SoundUnload();
    HeapReset();
    OrderingTablesAlloc();
    TexAnimsReset();
    EntityPoolInit(10);
    IrisOpenFromClosed();
    PauseCodesReset();
    CddLoadReset();
    EntityPointersClear();
    PathsClear();
    SpawnPointsClear();
    SpriteTableClear();
    func_80026338();
    ParticlePoolInit(0x100);
    SetDispMask(0);
    FrameBeginSwapOt();
    ScreenInit(320, 240, 16);
    rect.x = 320;
    rect.y = 0;
    rect.w = 704;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 255);
    rect.x = 0;
    rect.y = 240;
    rect.w = 320;
    rect.h = 16;
    ClearImage(&rect, 0, 0, 255);
    rect.y += 256;
    ClearImage(&rect, 0, 0, 255);
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 511;
    ClearImage(&rect, 0, 0, 0);
    PutDispEnv(&g_FrameEnvs[0].disp);
    // Always false, but GCC 2.8.1 keeps the test (`addiu; beqz` in the ROM).
    if (level->screenBlocks == NULL) {
        return 0;
    }
    offsets = FileRead("\\W9.IDX;1", NULL, 0);
    do {
        i = FileReadPoll();
    } while (i == 0);
    if (i < 0) {
        return 0;
    }
    if (CddBlockLoad("\\W9.CDD;1", offsets,
                     level->screenBlocks[D_8007B350.vars.language]) == 0) {
        return 0;
    }
    TextInit(500);
    D_8007B350.vars.bgLayers[0].sheetIndex = 47;
    D_8007B350.vars.bgLayers[0].flags = 0;
    D_8007B350.vars.bgLayers[0].type = 1;
    for (i = 0; i < 2; i++) {
        FrameBeginSwapOt();
        HeapFlushDeferred();
        TextReset();
        SfxVoicesTick();
        TiledLayerDraw(&D_8007B350.vars.bgLayers[0]);
        g_FrameEnvs[0].draw.isbg = 1;
        g_FrameEnvs[1].draw.isbg = 1;
        if (i == 1 && !(level->flags & 2)) {
            switch (D_8007B350.vars.nextLevel) {
            case 24:
                x = 40;
                y = 33;
                break;
            case 2:
                x = 158;
                y = 192;
                break;
            case 10:
                x = 140;
                y = 180;
                break;
            case 1:
            case 6:
                x = 150;
                y = 190;
                break;
            case 9:
                x = 155;
                y = 185;
                break;
            default:
                x = 28;
                y = 180;
                break;
            }
            SpriteFrameDraw(x, y, 89, D_8007B350.vars.language * 2);
            SpriteFrameDraw(x - 6, y - 6, 89, D_8007B350.vars.language * 2 | 1);
        }
        TextDraw();
        DrawSync(0);
        g_FrameReadyToSubmit = 1;
        g_SubmitDrawEnv = g_CurDrawEnv;
        g_SubmitOt = &g_CurOt[OT_LENGTH - 1];
        VSync(2);
    }
    SetDispMask(1);
    //! @bug The loop only runs for the levels with flag 0x2, so its branches
    //! for the others never do: no loading screen waits for button 0x400000
    //! or blinks the prompt (sheet 88).
    if (level->flags & 2) {
        i = 1;
        do {
            if (level->flags & 8) {
                if (i >= 300) {
                    goto done;
                }
            } else if (level->flags & 2) {
                if (i >= 300) {
                    return 1;
                }
                if (i >= 150 && (D_8007C788[0].unk4 & 0x20000000)) {
                    goto done;
                }
            } else if (D_8007C788[0].unk4 & 0x400000) {
                return 1;
            }
            FrameBeginSwapOt();
            HeapFlushDeferred();
            TextReset();
            SfxVoicesTick();
            TiledLayerDraw(&D_8007B350.vars.bgLayers[0]);
            g_FrameEnvs[0].draw.isbg = 1;
            g_FrameEnvs[1].draw.isbg = 1;
            if (!(level->flags & 2) && !(i & 8)) {
                SpriteFrameDraw(33, 203, 88, 0);
            }
            TextDraw();
            DrawSync(0);
            g_FrameReadyToSubmit = 1;
            g_SubmitDrawEnv = g_CurDrawEnv;
            g_SubmitOt = &g_CurOt[OT_LENGTH - 1];
            func_8001DF7C(0);
            func_8001DF7C(1);
            VSync(2);
        } while (i++ < 900);
    }
done:
    return 1;
}

s32 LevelLoad(void) {
    RECT rect;
    LevelTableEntry* level;
    s32* offsets;
    s32 i;
    D_80077B84_Entry* buf;
    Entity* ent;

    D_8007B350.vars.prevLevel = D_8007B350.vars.nextLevel;
    D_8007B350.vars.nextLevel = LEVEL_MAIN_MENU;
    func_8001D8DC(0, 0, 0);
    func_8001D8DC(1, 0, 0);
    if (D_8007B350.vars.prevLevel >= LEVEL_COUNT) {
        return 0;
    }
    level = &s_LevelTable[D_8007B350.vars.prevLevel];
    if (level->flags & 4) {
        D_8007B350.vars.unk48 = 2;
    }
    rect.x = 512;
    rect.y = 0;
    rect.w = 512;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 255);
    rect.x = 0;
    rect.y = 240;
    rect.w = 512;
    rect.h = 16;
    ClearImage(&rect, 0, 0, 255);
    rect.y += 256;
    ClearImage(&rect, 0, 0, 255);
    ScreenInit((level->flags & 1) ? 512 : 320, 240, 16);
    if (level->blocks[0] == 0) {
        return 0;
    }
    DrawSync(0);
    BgColorReset();
    SoundUnload();
    HeapReset();
    OrderingTablesAlloc();
    TexAnimsReset();
    EntityPoolInit((level->flags & 0x20) ? 60 : 50);
    IrisOpenFromClosed();
    PauseCodesReset();
    CddLoadReset();
    EntityPointersClear();
    PathsClear();
    SpawnPointsClear();
    SpriteTableClear();
    func_80026338();
    ParticlePoolInit(0x100);
    offsets = FileRead("\\W9.IDX;1", NULL, 0);
    while ((i = FileReadPoll()) == 0) {
    }
    if (i < 0) {
        goto fail;
    }
    for (i = 0; i < 6; i++) {
        if (level->blocks[i] == 0) {
            continue;
        }
        if (level->blocks[i] == 23) {
            switch (D_8007B350.vars.language) {
            case 2:
                CddBlockLoad("\\W9.CDD;1", offsets, 23);
                break;
            case 4:
                CddBlockLoad("\\W9.CDD;1", offsets, 24);
                break;
            case 3:
                CddBlockLoad("\\W9.CDD;1", offsets, 25);
                break;
            case 0:
                CddBlockLoad("\\W9.CDD;1", offsets, 26);
                break;
            case 1:
                CddBlockLoad("\\W9.CDD;1", offsets, 27);
                break;
            }
        } else if (level->blocks[i] == -2) {
            switch (D_8007B350.vars.language) {
            case 2:
                CddBlockLoad("\\W9.CDD;1", offsets, 123);
                break;
            case 4:
                CddBlockLoad("\\W9.CDD;1", offsets, 124);
                break;
            case 3:
                CddBlockLoad("\\W9.CDD;1", offsets, 125);
                break;
            case 0:
                CddBlockLoad("\\W9.CDD;1", offsets, 126);
                break;
            case 1:
                CddBlockLoad("\\W9.CDD;1", offsets, 127);
                break;
            }
        } else if (CddBlockLoad("\\W9.CDD;1", offsets, level->blocks[i]) == 0) {
            return 0;
        }
    }
    buf = NULL;
    if (D_8007754C == 2) {
        buf = CddBlockRead("\\W9.CDD;1", offsets, level->unk16);
        if (buf == NULL) {
            goto clear;
        }
        while ((i = FileReadPoll()) == 0) {
        }
        if (i < 0) {
        clear:
            D_8007754C = 0;
        fail:
            HeapFree(offsets);
            return 0;
        }
    }
    func_8001D878(buf);
    TextInit(500);
    ent = ActorCreate(1, 0);
    if (ent != NULL) {
        EntityRunScriptThreads(ent->data);
    }
    if (g_PlayerEntity == NULL) {
        g_PlayerEntity = ActorCreate(ACTOR_CLASS_WEX, 0);
        if (g_PlayerEntity != NULL) {
            D_800777E0 = g_PlayerEntity->data;
            PathPlace(&D_800777E0->pathState, 0, 0, 0);
        }
    }
    if (D_800777E0 != NULL) {
        for (i = 11; i >= 0; i--) {
            D_800777E0->unk160[i] = 0;
        }
    }
    if (D_8007B350.vars.unkC8 & 1) {
        WaveGridsInit();
    }
    if (D_8007B350.vars.unkC8 & 4) {
        ActorCreate(0x65, 0);
    }
    if (D_800777E0 != NULL) {
        u8 unkC;
        s16 unkE;
        s16 unk10;

        CameraPathUpdate(D_800777E0, &D_8007F6B0, 1);
        unkC = D_800777E0->pathState.pathIndex;
        unkE = D_800777E0->pathState.point;
        unk10 = D_800777E0->pathState.step;
        g_CheckpointPath[0] = unkC;
        g_CheckpointPoint[0] = unkE;
        g_CheckpointStep[0] = unk10;
    }
    HudStatsReset();
    g_CameraEntity = CameraCreate();
    D_8007F6B0.flags = D_8007B350.vars.unk328;
    s_FogScreenDist = D_80081258.unk1C;
    D_8007F6B0.unk24 = 0;
    D_8007F6B0.unk28 = 0;
    D_8007F6B0.unk2C = 0;
    D_8007F6B0.unk30 = 0;
    D_8007F6B0.unk34 = 0;
    D_8007F6B0.unk38 = 0;
    SetFarColor(s_FarColor[0], s_FarColor[1], s_FarColor[2]);
    SetFogNearFar(s_FogNear, s_FogFar, s_FogScreenDist);
    rect.x = 0;
    rect.y = 0;
    rect.w = D_80081258.unk0;
    rect.h = 511;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 511;
    rect.w = D_80081258.unk0;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
    PutDispEnv(&g_FrameEnvs[0].disp);
    ScriptGlobalsSave();
    return 1;
}

// Covers the screen with the two flash colours of D_8007B350.vars: unk3E4 to
// unk3EC subtracted (texture page 0x640, semi-transparency mode 2) and unk3D8
// to unk3E0 added (0x620, mode 1).
void ScreenFlashDraw(void) {
    D_8007B350_Type* state;

    state = &D_8007B350.vars;
    if (state->unk3E4 | state->unk3E8 | state->unk3EC) {
        ScreenFlashPrim* prim = HeapAllocTop(sizeof(ScreenFlashPrim));
        DR_TPAGE* tpage;
        u32* ot;
        u32* ot2;
        u8 r;
        u8 g;
        u8 b;

        if (prim != NULL) {
            tpage = &prim->tpage;
            HeapFreeDeferred(prim);
            prim->poly.x0 = 0;
            prim->poly.y0 = 0;
            prim->poly.x1 = D_80081258.unk0;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = D_80081258.unk2;
            prim->poly.x3 = D_80081258.unk0;
            prim->poly.y3 = D_80081258.unk2;
            if (state->unk3E4 < 256) {
                r = state->unk3E4;
            } else {
                r = 255;
            }
            prim->poly.r0 = r;
            if (state->unk3E8 < 256) {
                g = state->unk3E8;
            } else {
                g = 255;
            }
            prim->poly.g0 = g;
            if (state->unk3EC < 256) {
                b = state->unk3EC;
            } else {
                b = 255;
            }
            prim->poly.b0 = b;
            prim->poly.code = 0x2A;
            ot = g_CurOt;
            prim->poly.tag = ot[3] | 0x05000000;
            ot[3] = (u32)&prim->poly & 0xFFFFFF;
            setlen(tpage, 1);
            tpage->code[0] = 0xE1000640;
            ot2 = g_CurOt;
            tpage->tag = ot2[3] | (tpage->tag & 0xFF000000);
            ot2[3] = (u32)tpage & 0xFFFFFF;
        }
    }
    // The ROM recomputes the block address for the second flash.
    state = &D_8007B350.vars;
    if (state->unk3D8 | state->unk3DC | state->unk3E0) {
        ScreenFlashPrim* prim = HeapAllocTop(sizeof(ScreenFlashPrim));
        DR_TPAGE* tpage;
        u32* ot;
        u32* ot2;
        u8 r;
        u8 g;
        u8 b;

        if (prim != NULL) {
            tpage = &prim->tpage;
            HeapFreeDeferred(prim);
            prim->poly.x0 = 0;
            prim->poly.y0 = 0;
            prim->poly.x1 = D_80081258.unk0;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = D_80081258.unk2;
            prim->poly.x3 = D_80081258.unk0;
            prim->poly.y3 = D_80081258.unk2;
            if (state->unk3D8 < 256) {
                r = state->unk3D8;
            } else {
                r = 255;
            }
            prim->poly.r0 = r;
            if (state->unk3DC < 256) {
                g = state->unk3DC;
            } else {
                g = 255;
            }
            prim->poly.g0 = g;
            if (state->unk3E0 < 256) {
                b = state->unk3E0;
            } else {
                b = 255;
            }
            prim->poly.b0 = b;
            prim->poly.code = 0x2A;
            ot = g_CurOt;
            prim->poly.tag = ot[3] | 0x05000000;
            ot[3] = (u32)&prim->poly & 0xFFFFFF;
            setlen(tpage, 1);
            tpage->code[0] = 0xE1000620;
            ot2 = g_CurOt;
            tpage->tag = ot2[3] | (tpage->tag & 0xFF000000);
            ot2[3] = (u32)tpage & 0xFFFFFF;
        }
    }
}

// Runs, while the game is paused (LevelLogicFrame), each entity's pauseDraw
// hook unless it is new, dead or to be removed: the hooks the last logic frame
// set, which EntityListsFrameReset clears when the next one starts (the Rig
// beam trail's draw, BeamTrailPauseDraw, is one).
void func_8001608C(void) {
    s32 i = 0;
    Entity** p = g_EntityLists;

    for (; i < ENTITY_LIST_COUNT; i++, p++) {
        Entity* node = *p;

        if (node == NULL) {
            continue;
        }

        do {
            EntityData* data = node->data;

            if (!(data->flags.half[0] &
                  (ENTITY_NEW | ENTITY_REMOVE | ENTITY_DEAD))) {
                void (*fn)(Entity*) = data->pauseDraw;

                if (fn != NULL) {
                    fn(node);
                }
            }
            node = node->next;
        } while (node != NULL);
    }
}

s32 LevelLogicFrame(void) {
    Entity* obj;
    EntityData* objData;
    SpawnPoint* spawn;
    Entity* actor;
    EntityData* actorData;
    EntityData* player;
    Entity* found;
    CameraPose* cam;
    CameraEntityData* state;
    s32 flags;
    s32 value;

    if (D_8007B350.vars.unk308 == 0) {
        if (g_PauseCodeDebugFly[0] == 0) {
            g_PauseCodeDebugFly[0] = 1;
            if (D_8007B350.vars.unk104 != 0) {
                D_8007B350.vars.unk104 = 0;
            } else {
                D_8007B350.vars.unk104 = 1;
            }
        }
        if (g_PauseCodeMissiles[0] == 0) {
            g_PauseCodeMissiles[0] = 1;
            obj = ActorCreateAtParent(g_PlayerEntity, 0x25, 1);
            if (obj != NULL) {
                D_8007B350.vars.unkF4 += 10;
                objData = obj->data;
                objData->pathState.y -= 0x320000;
            }
        }
        if (g_PauseCodeGrenades[0] == 0) {
            g_PauseCodeGrenades[0] = 1;
            obj = ActorCreateAtParent(g_PlayerEntity, 0x25, 2);
            if (obj != NULL) {
                D_8007B350.vars.unkF8 += 10;
                objData = obj->data;
                objData->pathState.y -= 0x320000;
            }
        }
        if (g_PauseCodeHealth[0] == 0 && D_800777E0 != 0) {
            g_PauseCodeHealth[0] = 1;
            D_800777E0->props.hitPoints += 999;
        }
        if (g_PauseCodeRedBeam[0] == 0) {
            g_PauseCodeRedBeam[0] = 1;
            RigEnergyMaxAdd(10000);
        }
        if (g_PauseCodeSpawnRescue[0] == 0) {
            g_PauseCodeSpawnRescue[0] = 1;
            if (D_800777E0 != NULL) {
                actor = EntityListFindClass(5, ACTOR_CLASS_POKKIT, 0);
                if (actor == NULL) {
                    spawn = SpawnPointFindUnspawned(ACTOR_CLASS_POKKIT);
                    if (spawn != NULL) {
                        actor = ActorCreate(spawn->classId, spawn->variant);
                        if (actor != NULL) {
                            spawn->entity = actor;
                            actorData = actor->data;
                            actorData->spawnPoint = spawn;
                            actorData->flags.half[0] |= ENTITY_HAS_SPAWN_POINT;
                            actorData->viewMarginX = spawn->viewMarginX;
                            actorData->viewTop = spawn->viewTop;
                            actorData->viewBottom = spawn->viewBottom;
                            actorData->viewDepth = spawn->viewDepth;
                            if ((spawn->flags & SPAWN_ON_PATH) &&
                                spawn->pathIndex >= 0) {
                                actorData->props.flags |= PROPS_ON_PATH;
                                PathPlace(&actorData->pathState,
                                          spawn->pathIndex, spawn->point,
                                          spawn->step);
                                actor->matrix.t[0] = actorData->pathState.x;
                                actor->matrix.t[2] = actorData->pathState.z;
                            } else {
                                actorData->props.flags &= ~PROPS_ON_PATH;
                                value = spawn->x << 12;
                                actor->matrix.t[0] = value;
                                actorData->pathState.x = value;
                                value = spawn->z << 12;
                                actor->matrix.t[2] = value;
                                actorData->pathState.z = value;
                            }
                        }
                    }
                }
                if (actor != NULL) {
                    EntityCopyTransform(g_PlayerEntity, actor, 0);
                }
            }
        }
        if (g_PauseCodeUnlockLevels[0] == 0) {
            g_PauseCodeUnlockLevels[0] = 1;
            D_8007B350.vars.stagesUnlocked = 0xFF;
        }
        if (D_8007B350.vars.unkC8 & 2) {
            CameraSwayTick();
        }
        if (D_8007B350.vars.unkC8 & 0x4000) {
            CameraBobTick();
        }
        player = NULL;
        D_8007795C = ProfTimerStart();
        found = CameraFocusGet();
        if (found != NULL) {
            player = found->data;
            if (player != NULL) {
                D_8007748C = &player->pathState;
                if (D_8007B350.vars.unk308 == 0) {
                    CameraPathUpdate(player, &D_8007F6B0, g_CameraPathMode | 2);
                }
                state = g_CameraEntity->data;
                flags = D_8007F6B0.flags;
                state->flags = flags;
                if (player->flags.half[0] & 0x20) {
                    state->flags = flags | 1;
                }
                state->unkC = D_8007F6B0.unk4 << 12;
                state->unk10 = D_8007F6B0.unk8 << 12;
                state->unk14 = D_8007F6B0.unkC << 12;
                if (state->flags & 4) {
                    state->unk18 = 0;
                    state->unk1C = 0;
                    state->unk20 = 0;
                } else {
                    state->unk18 = D_8007F6B0.unk10 << 12;
                    state->unk1C = D_8007F6B0.unk14 << 12;
                    state->unk20 = D_8007F6B0.unk18 << 12;
                }
                cam = &D_8007F6B0;
                state->rotX = cam->rotX;
                state->rotY = cam->rotY;
                state->pathAngle = cam->pathAngle;
            }
        }
        CameraUpdate(g_CameraEntity);
        D_8007795C = ProfTimerElapsed(D_8007795C);
        D_800777E4 = ProfTimerStart();
        SpawnPointsUpdate(g_SpawnPoints);
        D_800777E4 = ProfTimerElapsed(D_800777E4);
        D_8007B350.vars.unkE8 = g_RigHeldActor;
        D_80077878 = ProfTimerStart();
        EntityListsFrameReset();
        D_80077878 = ProfTimerElapsed(D_80077878);
        D_80077A30 = ProfTimerStart();
        EntityListsTargetTick();
        D_80077A30 = ProfTimerElapsed(D_80077A30);
        D_80077A10 = ProfTimerStart();
        EntityListsRunScripts();
        D_80077A10 = ProfTimerElapsed(D_80077A10);
        D_80077AB8 = ProfTimerStart();
        EntityListsPropsTick();
        D_80077AB8 = ProfTimerElapsed(D_80077AB8);
        D_80077778 = ProfTimerStart();
        EntityListsUpdateVelocity();
        D_80077778 = ProfTimerElapsed(D_80077778);
        D_80077780 = ProfTimerStart();
        EntityListsApplyMotion();
        D_80077780 = ProfTimerElapsed(D_80077780);
        D_80077A4C = ProfTimerStart();
        EntityListsAnimTick();
        D_80077A4C = ProfTimerElapsed(D_80077A4C);
        D_80077988 = ProfTimerStart();
        CollisionAddModelBoxes();
        D_80077988 = ProfTimerElapsed(D_80077988);
        D_80077BE4 = ProfTimerStart();
        EntityListsRunPoints();
        D_80077BE4 = ProfTimerElapsed(D_80077BE4);
        D_8007781C = ProfTimerStart();
        CollisionPass();
        D_8007781C = ProfTimerElapsed(D_8007781C);
        D_80077874 = ProfTimerStart();
        if (!(D_8007B350.vars.unkC8 & 0x20)) {
            HudStatsUpdate();
            HudWeaponUpdate();
        }
        D_80077874 = ProfTimerElapsed(D_80077874);
    } else {
        player = NULL;
        found = CameraFocusGet();
        if (found != NULL) {
            player = found->data;
        }
        EntityListsRunScriptsPaused();
        func_8001608C();
    }
    if (D_8007754C == 6 && (g_LogicFrameCount & 0x10)) {
        SpriteFrameDraw(200, 40, 91, D_8007B350.vars.language);
    }
    ScreenFlashDraw();
    if (!(D_8007B350.vars.unkC8 & 0x20)) {
        HudStatsDraw();
        HudWeaponDraw();
    }
    if (D_8007B350.vars.unkC8 & 0x200) {
        RideHudDraw();
        HudWeaponUpdate();
        HudWeaponDraw();
    }
    D_800778B4 = ProfTimerStart();
    BgLayersDraw();
    if (D_8007B350.vars.unk308 == 0 && g_ScreenFeedbackBlend != -2) {
        ScreenFeedbackPulseDraw();
    }
    D_800778B4 = ProfTimerElapsed(D_800778B4);
    D_800778B0 = ProfTimerStart();
    if (player != NULL) {
        g_DbgPolyCounter = 0;
        WorldRenderPathModels(&player->pathState);
        D_80077B64 = g_DbgPolyCounter;
    }
    D_800778B0 = ProfTimerElapsed(D_800778B0);
    D_800779D8 = ProfTimerStart();
    g_DbgPolyCounter = 0;
    EntityListsDraw();
    EntityShadowsDraw();
    D_80077B30 = g_DbgPolyCounter;
    D_800779D8 = ProfTimerElapsed(D_800779D8);
    if (D_8007B350.vars.unk308 == 0) {
        D_80077BD4 = ProfTimerStart();
        if (D_8007B350.vars.unkC8 & 1) {
            WaveGridsUpdateDraw();
        }
        if (D_8007B350.vars.unkC8 & 0x40) {
            SpawnGreenDrop();
        }
        D_80077BD4 = ProfTimerElapsed(D_80077BD4);
    }
    return 1;
}
