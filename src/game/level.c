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
    {{32, 33, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, LEVEL_ENTRY_WIDE}, // 0
    {{35, 36, 37, -2, 38, 39},
     {34, 34, 34, 34, 34},
     40,
     LEVEL_ENTRY_RESULTS}, // 1
    {{42, 43, 44, -2, 45, 46},
     {41, 41, 41, 41, 41},
     47,
     LEVEL_ENTRY_RESULTS}, // 2
    {{94, 84, 96, -2, 85, 86},
     {93, 93, 93, 93, 93},
     0,
     LEVEL_ENTRY_RESULTS}, // 3
    {{73, 74, 75, 76, 77, 0},
     {72, 72, 72, 72, 72},
     0,
     LEVEL_ENTRY_RESULTS}, // 4
    {{55, 84, 57, -2, 85, 86},
     {54, 54, 54, 54, 54},
     0,
     LEVEL_ENTRY_RESULTS}, // 5
    {{100, 84, 102, -2, 85, 86},
     {99, 99, 99, 99, 99},
     0,
     LEVEL_ENTRY_RESULTS}, // 6
    {{79, 80, 81, -2, 82, 83},
     {78, 78, 78, 78, 78},
     0,
     LEVEL_ENTRY_RESULTS | LEVEL_ENTRY_BIG_POOL}, // 7
    {{67, 68, 69, -2, 70, 71},
     {66, 66, 66, 66, 66},
     0,
     LEVEL_ENTRY_RESULTS}, // 8
    {{106, 84, 108, -2, 85, 86},
     {105, 105, 105, 105, 105},
     0,
     LEVEL_ENTRY_RESULTS}, // 9
    {{48, 50, 51, -2, 52, 53},
     {49, 49, 49, 49, 49},
     0,
     LEVEL_ENTRY_RESULTS}, // 10
    {{61, 84, 63, -2, 85, 86},
     {60, 60, 60, 60, 60},
     0,
     LEVEL_ENTRY_RESULTS},                                              // 11
    {{0, 0, 0, 0, 0, 0}, {34, 34, 34, 34, 34}, 0, LEVEL_ENTRY_RESULTS}, // 12
    {{112, 84, 114, -2, 85, 86},
     {111, 111, 111, 111, 111},
     0,
     LEVEL_ENTRY_RESULTS | 0x10}, // 13
    {{88, 89, 90, 91, 92, 0},
     {87, 87, 87, 87, 87},
     0,
     LEVEL_ENTRY_RESULTS}, // 14
    {{0, 0, 0, 0, 0, 0},
     {21, 21, 21, 21, 21},
     0,
     LEVEL_ENTRY_TIMED_SCREEN | LEVEL_ENTRY_NO_SKIP}, // 15
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},      // 16
    {{0, 0, 0, 0, 0, 0},
     {13, 13, 13, 13, 13},
     0,
     LEVEL_ENTRY_TIMED_SCREEN},                       // 17
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},      // 18
    {{0, 0, 0, 0, 0, 0}, {93, 93, 93, 93, 93}, 0, 0}, // 19
    {{0, 0, 0, 0, 0, 0}, {54, 54, 54, 54, 54}, 0, 0}, // 20
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},      // 21
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},      // 22
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},      // 23
    {{118, 119, 120, -2, 121, 122},
     {117, 117, 117, 117, 117},
     0,
     LEVEL_ENTRY_RESULTS},                       // 24
    {{0, 0, 0, 0, 0, 0}, {1, 1, 1, 1, 1}, 0, 0}, // 25
    {{0, 0, 0, 0, 0, 0}, {6, 6, 6, 6, 6}, 0, 0}, // 26
    {{0, 0, 0, 0, 0, 0}, {5, 5, 5, 5, 5}, 0, 0}, // 27
    {{0, 0, 0, 0, 0, 0}, {7, 7, 7, 7, 7}, 0, 0}, // 28
    {{0, 0, 0, 0, 0, 0}, {2, 2, 2, 2, 2}, 0, 0}, // 29
    {{0, 0, 0, 0, 0, 0}, {4, 4, 4, 4, 4}, 0, 0}, // 30
    {{0, 0, 0, 0, 0, 0}, {3, 3, 3, 3, 3}, 0, 0}, // 31
    {{0, 0, 0, 0, 0, 0}, {8, 8, 8, 8, 8}, 0, 0}, // 32
    {{0, 0, 0, 0, 0, 0},
     {12, 12, 12, 12, 12},
     0,
     LEVEL_ENTRY_TIMED_SCREEN},                                         // 33
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},                        // 34
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},                        // 35
    {{0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},                        // 36
    {{0, 0, 0, 0, 0, 0}, {9, 9, 9, 9, 9}, 0, LEVEL_ENTRY_TIMED_SCREEN}, // 37
    {{0, 0, 0, 0, 0, 0},
     {10, 10, 10, 10, 10},
     0,
     LEVEL_ENTRY_TIMED_SCREEN}, // 38
    {{0, 0, 0, 0, 0, 0},
     {11, 11, 11, 11, 11},
     0,
     LEVEL_ENTRY_TIMED_SCREEN}, // 39
    {{0, 0, 0, 0, 0, 0},
     {14, 14, 14, 14, 14},
     0,
     LEVEL_ENTRY_TIMED_SCREEN | LEVEL_ENTRY_NO_SKIP},      // 40
    {{23, 28, 29, 30, 31, 0}, {22, 22, 22, 22, 22}, 0, 0}, // 41
    {{15, 16, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},         // 42
    {{19, 20, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},         // 43
    {{17, 18, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, 0, 0},         // 44
};

static s32 s_FogNear = 15000;
static s32 s_FogFar = 24576;
static s32 s_FogScreenDist = 261;
// The GTE's DQA and DQB, which only GteSetDepthScales (blend) reads. Its place
// says this module or physics; level is a choice.
s32 g_DepthCueCoeffs[2] = {-0x8000, 0x02A19489};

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

    PadSetMotors(0, 0, 0);
    PadSetMotors(1, 0, 0);
    if (g_ScriptGlobals.vars.nextLevel >= LEVEL_COUNT) {
        return 0;
    }
    g_ScriptGlobals.vars.levelFlags = 0;
    level = &s_LevelTable[g_ScriptGlobals.vars.nextLevel];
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
                     level->screenBlocks[g_ScriptGlobals.vars.language]) == 0) {
        return 0;
    }
    TextInit(500);
    g_ScriptGlobals.vars.bgLayers[0].sheetIndex = SHEET_BACKGROUND;
    g_ScriptGlobals.vars.bgLayers[0].flags = 0;
    g_ScriptGlobals.vars.bgLayers[0].type = LAYER_TILED;
    for (i = 0; i < 2; i++) {
        FrameBeginSwapOt();
        HeapFlushDeferred();
        TextReset();
        SfxVoicesTick();
        TiledLayerDraw(&g_ScriptGlobals.vars.bgLayers[0]);
        g_FrameEnvs[0].draw.isbg = 1;
        g_FrameEnvs[1].draw.isbg = 1;
        if (i == 1 && !(level->flags & LEVEL_ENTRY_TIMED_SCREEN)) {
            switch (g_ScriptGlobals.vars.nextLevel) {
            case LEVEL_LAST:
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
            SpriteFrameDraw(
                x, y, SHEET_LOADING, g_ScriptGlobals.vars.language * 2);
            SpriteFrameDraw(x - 6, y - 6, SHEET_LOADING,
                            g_ScriptGlobals.vars.language * 2 | 1);
        }
        TextDraw();
        DrawSync(0);
        g_FrameReadyToSubmit = 1;
        g_SubmitDrawEnv = g_CurDrawEnv;
        g_SubmitOt = &g_CurOt[OT_LENGTH - 1];
        VSync(2);
    }
    SetDispMask(1);
    //! @bug The loop only runs for the levels with LEVEL_ENTRY_TIMED_SCREEN, so
    //! its branches for the others never do: no loading screen waits for
    //! cross or blinks SHEET_LOADING_PROMPT.
    if (level->flags & LEVEL_ENTRY_TIMED_SCREEN) {
        i = 1;
        do {
            if (level->flags & LEVEL_ENTRY_NO_SKIP) {
                if (i >= 300) {
                    goto done;
                }
            } else if (level->flags & LEVEL_ENTRY_TIMED_SCREEN) {
                if (i >= 300) {
                    return 1;
                }
                if (i >= 150 && (g_Pads[0].defaultButtons & PRESSED_START)) {
                    goto done;
                }
            } else if (g_Pads[0].defaultButtons & PRESSED_CROSS) {
                return 1;
            }
            FrameBeginSwapOt();
            HeapFlushDeferred();
            TextReset();
            SfxVoicesTick();
            TiledLayerDraw(&g_ScriptGlobals.vars.bgLayers[0]);
            g_FrameEnvs[0].draw.isbg = 1;
            g_FrameEnvs[1].draw.isbg = 1;
            if (!(level->flags & LEVEL_ENTRY_TIMED_SCREEN) && !(i & 8)) {
                SpriteFrameDraw(33, 203, SHEET_LOADING_PROMPT, 0);
            }
            TextDraw();
            DrawSync(0);
            g_FrameReadyToSubmit = 1;
            g_SubmitDrawEnv = g_CurDrawEnv;
            g_SubmitOt = &g_CurOt[OT_LENGTH - 1];
            PadRead(0);
            PadRead(1);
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
    PadReplayEntry* buf;
    Entity* ent;

    g_ScriptGlobals.vars.prevLevel = g_ScriptGlobals.vars.nextLevel;
    g_ScriptGlobals.vars.nextLevel = LEVEL_MAIN_MENU;
    PadSetMotors(0, 0, 0);
    PadSetMotors(1, 0, 0);
    if (g_ScriptGlobals.vars.prevLevel >= LEVEL_COUNT) {
        return 0;
    }
    level = &s_LevelTable[g_ScriptGlobals.vars.prevLevel];
    if (level->flags & LEVEL_ENTRY_RESULTS) {
        g_ScriptGlobals.vars.levelResult = LEVEL_RESULT_RESULTS;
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
    ScreenInit((level->flags & LEVEL_ENTRY_WIDE) ? 512 : 320, 240, 16);
    if (level->blocks[0] == 0) {
        return 0;
    }
    DrawSync(0);
    BgColorReset();
    SoundUnload();
    HeapReset();
    OrderingTablesAlloc();
    TexAnimsReset();
    EntityPoolInit((level->flags & LEVEL_ENTRY_BIG_POOL) ? 60 : 50);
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
            switch (g_ScriptGlobals.vars.language) {
            case LANGUAGE_ENGLISH:
                CddBlockLoad("\\W9.CDD;1", offsets, 23);
                break;
            case LANGUAGE_FRENCH:
                CddBlockLoad("\\W9.CDD;1", offsets, 24);
                break;
            case LANGUAGE_GERMAN:
                CddBlockLoad("\\W9.CDD;1", offsets, 25);
                break;
            case LANGUAGE_ITALIAN:
                CddBlockLoad("\\W9.CDD;1", offsets, 26);
                break;
            case LANGUAGE_SPANISH:
                CddBlockLoad("\\W9.CDD;1", offsets, 27);
                break;
            }
        } else if (level->blocks[i] == -2) {
            switch (g_ScriptGlobals.vars.language) {
            case LANGUAGE_ENGLISH:
                CddBlockLoad("\\W9.CDD;1", offsets, 123);
                break;
            case LANGUAGE_FRENCH:
                CddBlockLoad("\\W9.CDD;1", offsets, 124);
                break;
            case LANGUAGE_GERMAN:
                CddBlockLoad("\\W9.CDD;1", offsets, 125);
                break;
            case LANGUAGE_ITALIAN:
                CddBlockLoad("\\W9.CDD;1", offsets, 126);
                break;
            case LANGUAGE_SPANISH:
                CddBlockLoad("\\W9.CDD;1", offsets, 127);
                break;
            }
        } else if (CddBlockLoad("\\W9.CDD;1", offsets, level->blocks[i]) == 0) {
            return 0;
        }
    }
    buf = NULL;
    if (g_PadReplayMode == PAD_REPLAY_PLAY) {
        buf = CddBlockRead("\\W9.CDD;1", offsets, level->replayBlock);
        if (buf == NULL) {
            goto clear;
        }
        while ((i = FileReadPoll()) == 0) {
        }
        if (i < 0) {
        clear:
            g_PadReplayMode = PAD_REPLAY_OFF;
        fail:
            HeapFree(offsets);
            return 0;
        }
    }
    PadReplaySetBuffer(buf);
    TextInit(500);
    ent = ActorCreate(ACTOR_CLASS_STARTUP_CODE, 0);
    if (ent != NULL) {
        EntityRunScriptThreads(ent->data);
    }
    if (g_PlayerEntity == NULL) {
        g_PlayerEntity = ActorCreate(ACTOR_CLASS_WEX, 0);
        if (g_PlayerEntity != NULL) {
            g_PlayerData = g_PlayerEntity->data;
            PathPlace(&g_PlayerData->pathState, 0, 0, 0);
        }
    }
    if (g_PlayerData != NULL) {
        for (i = 11; i >= 0; i--) {
            g_PlayerData->unk160[i] = 0;
        }
    }
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_WAVE_GRIDS) {
        WaveGridsInit();
    }
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_SKY) {
        ActorCreate(ACTOR_CLASS_SKY1, 0);
    }
    if (g_PlayerData != NULL) {
        u8 unkC;
        s16 unkE;
        s16 unk10;

        CameraPathUpdate(g_PlayerData, &g_CameraPose, CAMERA_PATH_SNAP);
        unkC = g_PlayerData->pathState.pathIndex;
        unkE = g_PlayerData->pathState.point;
        unk10 = g_PlayerData->pathState.step;
        g_CheckpointPath[0] = unkC;
        g_CheckpointPoint[0] = unkE;
        g_CheckpointStep[0] = unk10;
    }
    HudStatsReset();
    g_CameraEntity = CameraCreate();
    g_CameraPose.flags = g_ScriptGlobals.vars.cameraFlags;
    s_FogScreenDist = g_Screen.projDist;
    g_CameraPose.unk24 = 0;
    g_CameraPose.unk28 = 0;
    g_CameraPose.unk2C = 0;
    g_CameraPose.unk30 = 0;
    g_CameraPose.unk34 = 0;
    g_CameraPose.unk38 = 0;
    SetFarColor(s_FarColor[0], s_FarColor[1], s_FarColor[2]);
    SetFogNearFar(s_FogNear, s_FogFar, s_FogScreenDist);
    rect.x = 0;
    rect.y = 0;
    rect.w = g_Screen.width;
    rect.h = 511;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 511;
    rect.w = g_Screen.width;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
    PutDispEnv(&g_FrameEnvs[0].disp);
    ScriptGlobalsSave();
    return 1;
}

// Covers the screen with the two flash colours of g_ScriptGlobals.vars:
// flashSub subtracted (texture page 0x640, semi-transparency mode 2) and
// flashAdd added (0x620, mode 1).
void ScreenFlashDraw(void) {
    ScriptGlobalVars* state;

    state = &g_ScriptGlobals.vars;
    if (state->flashSubR | state->flashSubG | state->flashSubB) {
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
            prim->poly.x1 = g_Screen.width;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = g_Screen.height;
            prim->poly.x3 = g_Screen.width;
            prim->poly.y3 = g_Screen.height;
            if (state->flashSubR < 256) {
                r = state->flashSubR;
            } else {
                r = 255;
            }
            prim->poly.r0 = r;
            if (state->flashSubG < 256) {
                g = state->flashSubG;
            } else {
                g = 255;
            }
            prim->poly.g0 = g;
            if (state->flashSubB < 256) {
                b = state->flashSubB;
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
    state = &g_ScriptGlobals.vars;
    if (state->flashAddR | state->flashAddG | state->flashAddB) {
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
            prim->poly.x1 = g_Screen.width;
            prim->poly.y1 = 0;
            prim->poly.x2 = 0;
            prim->poly.y2 = g_Screen.height;
            prim->poly.x3 = g_Screen.width;
            prim->poly.y3 = g_Screen.height;
            if (state->flashAddR < 256) {
                r = state->flashAddR;
            } else {
                r = 255;
            }
            prim->poly.r0 = r;
            if (state->flashAddG < 256) {
                g = state->flashAddG;
            } else {
                g = 255;
            }
            prim->poly.g0 = g;
            if (state->flashAddB < 256) {
                b = state->flashAddB;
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
void EntityListsPauseDraw(void) {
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

// As SpawnPointsUpdate does, without the height and the angles:
// EntityCopyTransform places the actor next.
static inline void SpawnPointActorInit(SpawnPoint* spawn, Entity* actor) {
    EntityData* actorData;
    s32 value;

    spawn->entity = actor;
    actorData = actor->data;
    actorData->spawnPoint = spawn;
    actorData->flags.half[0] |= ENTITY_HAS_SPAWN_POINT;
    actorData->viewMarginX = spawn->viewMarginX;
    actorData->viewTop = spawn->viewTop;
    actorData->viewBottom = spawn->viewBottom;
    actorData->viewDepth = spawn->viewDepth;
    if ((spawn->flags & SPAWN_ON_PATH) && spawn->pathIndex >= 0) {
        actorData->props.flags |= PROPS_ON_PATH;
        PathPlace(
            &actorData->pathState, spawn->pathIndex, spawn->point, spawn->step);
        actor->matrix.t[0] = actorData->pathState.x;
        actor->matrix.t[2] = actorData->pathState.z;
    } else {
        actorData->props.flags &= ~PROPS_ON_PATH;
        value = FIXED(spawn->x);
        actor->matrix.t[0] = value;
        actorData->pathState.x = value;
        value = FIXED(spawn->z);
        actor->matrix.t[2] = value;
        actorData->pathState.z = value;
    }
}

// Brings Pokkit to Wex: the level's actor, or one from a spawn point not used
// yet.
static inline void PauseCodeSpawnRescue(void) {
    SpawnPoint* spawn;
    Entity* actor;

    //! @bug Pokkit is in LIST_ALLY (his VCIB record's list, where FINPT's
    //! script looks for him); 5 has the friends of the other levels. The
    //! search never finds him, so the code has no effect while he is in the
    //! level.
    actor = EntityListFindClass(5, ACTOR_CLASS_POKKIT, 0);
    if (actor == NULL) {
        spawn = SpawnPointFindUnspawned(ACTOR_CLASS_POKKIT);
        if (spawn != NULL) {
            actor = ActorCreate(spawn->classId, spawn->variant);
            if (actor != NULL) {
                SpawnPointActorInit(spawn, actor);
            }
        }
    }
    if (actor != NULL) {
        EntityCopyTransform(g_PlayerEntity, actor, 0);
    }
}

// Each code's first word is 0 once PauseCodesMatch has seen it entered.
static inline void PauseCodesApply(void) {
    Entity* obj;
    EntityData* objData;

    if (g_PauseCodeDebugFly[0] == 0) {
        g_PauseCodeDebugFly[0] = 1;
        if (g_ScriptGlobals.vars.debugFly != 0) {
            g_ScriptGlobals.vars.debugFly = 0;
        } else {
            g_ScriptGlobals.vars.debugFly = 1;
        }
    }
    if (g_PauseCodeMissiles[0] == 0) {
        g_PauseCodeMissiles[0] = 1;
        obj = ActorCreateAtParent(
            g_PlayerEntity, ACTOR_CLASS_EXTRA_LIFE, EXTRA_LIFE_MISSILES);
        if (obj != NULL) {
            g_ScriptGlobals.vars.missiles += 10;
            objData = obj->data;
            objData->pathState.y -= 0x320000;
        }
    }
    if (g_PauseCodeGrenades[0] == 0) {
        g_PauseCodeGrenades[0] = 1;
        obj = ActorCreateAtParent(
            g_PlayerEntity, ACTOR_CLASS_EXTRA_LIFE, EXTRA_LIFE_GRENADES);
        if (obj != NULL) {
            g_ScriptGlobals.vars.grenades += 10;
            objData = obj->data;
            objData->pathState.y -= 0x320000;
        }
    }
    if (g_PauseCodeHealth[0] == 0 && g_PlayerData != 0) {
        g_PauseCodeHealth[0] = 1;
        g_PlayerData->props.hitPoints += 999;
    }
    if (g_PauseCodeRedBeam[0] == 0) {
        g_PauseCodeRedBeam[0] = 1;
        RigEnergyMaxAdd(10000);
    }
    if (g_PauseCodeSpawnRescue[0] == 0) {
        g_PauseCodeSpawnRescue[0] = 1;
        if (g_PlayerData != NULL) {
            PauseCodeSpawnRescue();
        }
    }
    if (g_PauseCodeUnlockLevels[0] == 0) {
        g_PauseCodeUnlockLevels[0] = 1;
        g_ScriptGlobals.vars.stagesUnlocked = 0xFF;
    }
}

static inline void CameraPoseApply(EntityData* focus) {
    CameraPose* cam;
    CameraEntityData* state;
    s32 flags;

    state = g_CameraEntity->data;
    flags = g_CameraPose.flags;
    state->flags = flags;
    if (focus->flags.half[0] & ENTITY_NO_X_TRACK) {
        state->flags = flags | CAMERA_NO_X_TRACK;
    }
    state->viewX = FIXED(g_CameraPose.viewX);
    state->viewY = FIXED(g_CameraPose.viewY);
    state->viewZ = FIXED(g_CameraPose.viewZ);
    if (state->flags & CAMERA_NO_PIVOT) {
        state->pivotX = 0;
        state->pivotY = 0;
        state->pivotZ = 0;
    } else {
        state->pivotX = FIXED(g_CameraPose.pivotX);
        state->pivotY = FIXED(g_CameraPose.pivotY);
        state->pivotZ = FIXED(g_CameraPose.pivotZ);
    }
    cam = &g_CameraPose;
    state->rotX = cam->rotX;
    state->rotY = cam->rotY;
    state->pathAngle = cam->pathAngle;
}

static inline void EntitiesLogicFrame(void) {
    g_ProfFrameReset = ProfTimerStart();
    EntityListsFrameReset();
    g_ProfFrameReset = ProfTimerElapsed(g_ProfFrameReset);
    g_ProfTargets = ProfTimerStart();
    EntityListsTargetTick();
    g_ProfTargets = ProfTimerElapsed(g_ProfTargets);
    g_ProfScripts = ProfTimerStart();
    EntityListsRunScripts();
    g_ProfScripts = ProfTimerElapsed(g_ProfScripts);
    g_ProfProps = ProfTimerStart();
    EntityListsPropsTick();
    g_ProfProps = ProfTimerElapsed(g_ProfProps);
    g_ProfVelocity = ProfTimerStart();
    EntityListsUpdateVelocity();
    g_ProfVelocity = ProfTimerElapsed(g_ProfVelocity);
    g_ProfMotion = ProfTimerStart();
    EntityListsApplyMotion();
    g_ProfMotion = ProfTimerElapsed(g_ProfMotion);
    g_ProfAnims = ProfTimerStart();
    EntityListsAnimTick();
    g_ProfAnims = ProfTimerElapsed(g_ProfAnims);
    g_ProfModelBoxes = ProfTimerStart();
    CollisionAddModelBoxes();
    g_ProfModelBoxes = ProfTimerElapsed(g_ProfModelBoxes);
    g_ProfPoints = ProfTimerStart();
    EntityListsRunPoints();
    g_ProfPoints = ProfTimerElapsed(g_ProfPoints);
    g_ProfCollision = ProfTimerStart();
    CollisionPass();
    g_ProfCollision = ProfTimerElapsed(g_ProfCollision);
}

static inline void LevelHudDraw(void) {
    if (!(g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_NO_HUD)) {
        HudStatsDraw();
        HudWeaponDraw();
    }
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_RIDE_HUD) {
        RideHudDraw();
        HudWeaponUpdate();
        HudWeaponDraw();
    }
}

static inline void LevelSceneDraw(EntityData* focus) {
    g_ProfBackgrounds = ProfTimerStart();
    BgLayersDraw();
    if (g_ScriptGlobals.vars.pauseFlags == 0 &&
        g_ScreenFeedbackBlend != SCREEN_FEEDBACK_OFF) {
        ScreenFeedbackPulseDraw();
    }
    g_ProfBackgrounds = ProfTimerElapsed(g_ProfBackgrounds);
    g_ProfWorldDraw = ProfTimerStart();
    if (focus != NULL) {
        g_DbgPolyCounter = 0;
        WorldRenderPathModels(&focus->pathState);
        g_DbgWorldPolysOnScreen = g_DbgPolyCounter;
    }
    g_ProfWorldDraw = ProfTimerElapsed(g_ProfWorldDraw);
    g_ProfEntityDraw = ProfTimerStart();
    g_DbgPolyCounter = 0;
    EntityListsDraw();
    EntityShadowsDraw();
    g_DbgActorPolysOnScreen = g_DbgPolyCounter;
    g_ProfEntityDraw = ProfTimerElapsed(g_ProfEntityDraw);
}

static inline void LevelEffectsTick(void) {
    g_ProfLevelEffects = ProfTimerStart();
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_WAVE_GRIDS) {
        WaveGridsUpdateDraw();
    }
    if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_GREEN_DROPS) {
        SpawnGreenDrop();
    }
    g_ProfLevelEffects = ProfTimerElapsed(g_ProfLevelEffects);
}

s32 LevelLogicFrame(void) {
    EntityData* player;
    Entity* found;

    if (g_ScriptGlobals.vars.pauseFlags == 0) {
        PauseCodesApply();
        if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_CAMERA_SWAY) {
            CameraSwayTick();
        }
        if (g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_CAMERA_BOB) {
            CameraBobTick();
        }
        player = NULL;
        g_ProfCamera = ProfTimerStart();
        found = CameraFocusGet();
        if (found != NULL) {
            player = found->data;
            if (player != NULL) {
                g_FocusPathState = &player->pathState;
                if (g_ScriptGlobals.vars.pauseFlags == 0) {
                    CameraPathUpdate(player, &g_CameraPose,
                                     g_CameraPathMode | CAMERA_PATH_TRACK_HIGH);
                }
                CameraPoseApply(player);
            }
        }
        CameraUpdate(g_CameraEntity);
        g_ProfCamera = ProfTimerElapsed(g_ProfCamera);
        g_ProfSpawnPoints = ProfTimerStart();
        SpawnPointsUpdate(g_SpawnPoints);
        g_ProfSpawnPoints = ProfTimerElapsed(g_ProfSpawnPoints);
        g_ScriptGlobals.vars.rigHeldActor = g_RigHeldActor;
        EntitiesLogicFrame();
        g_ProfHudUpdate = ProfTimerStart();
        if (!(g_ScriptGlobals.vars.levelFlags & LEVEL_FLAG_NO_HUD)) {
            HudStatsUpdate();
            HudWeaponUpdate();
        }
        g_ProfHudUpdate = ProfTimerElapsed(g_ProfHudUpdate);
    } else {
        player = NULL;
        found = CameraFocusGet();
        if (found != NULL) {
            player = found->data;
        }
        EntityListsRunScriptsPaused();
        EntityListsPauseDraw();
    }
    if (g_PadReplayMode == PAD_REPLAY_PLAYING && (g_LogicFrameCount & 0x10)) {
        SpriteFrameDraw(200, 40, SHEET_DEMO, g_ScriptGlobals.vars.language);
    }
    ScreenFlashDraw();
    LevelHudDraw();
    LevelSceneDraw(player);
    if (g_ScriptGlobals.vars.pauseFlags == 0) {
        LevelEffectsTick();
    }
    return 1;
}
