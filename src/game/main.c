// SPDX-License-Identifier: AGPL-3.0-or-later
// The main module (IdleResetTimersTick to SaveScreenshot): see main.h. Its
// string literals replace the labels config/unit_labels.txt lists; the short
// ones sit in .sdata after the object GCC emitted before them.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "prim.h"
#include "frame.h"
#include "main.h"
#include "level.h"
#include "path.h"
#include "world.h"
#include "cd.h"
#include "music.h"
#include "heap.h"
#include "rng.h"
#include "cdd.h"
#include "text.h"
#include "sprite_table.h"
#include "sprite.h"
#include "particle.h"
#include "actor.h"
#include "script_native.h"
#include "script.h"
#include "sound.h"
#include "script_globals.h"
#include "prof.h"
#include "card.h"
#include "movie.h"

s32 g_ScreenFeedbackColor[3] = {64, 64, 64};

s32 g_ScreenFeedbackScale = 256;
s32 g_ScreenFeedbackDx = 0;
s32 g_ScreenFeedbackDy = 0;
// Nothing reads it.
static s32 D_80077470 = 0;
s8 D_80077474[4] = {0};
static s32 s_PauseMenuDelay = -1;
static s32 s_DrawAllPaths = 0;
static s32 s_ReplayLevel = 2;
volatile s32 g_FrameReadyToSubmit = 0;
static s32 s_GpuDrawStart = 0;
PathState* g_FocusPathState = 0;

static char* s_SurfaceNames[12] = {
    "",       "1  ICY",      "2  STICKY", "3  SNOW",  "4  DEATH FLOOR",
    "5  ??",  "6  ??",       "7  WATER",  "8  SLIDE", "9  DEATH FALL",
    "10 AIR", "**UNKNOWN**",
};

static char* s_PathFlagNames[5] = {
    "", "1 NO_X_TRACK", "2 CRYSTAL LIGHT", "3 WOOD", "**UNKNOWN**",
};

static s32 s_LoadingFlipTimer = 0;

static u8 s_TgaHeader[18] = {
    0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40, 1, 0xF0, 0, 16, 0,
};

// PauseMenuUpdate's blink counter. The image's first .lcomm: entrypoint
// clears the bss from its address, so the link script defines the label.
static s32 s_PauseMenuBlink;
static s32 s_PauseMenuState;
static s32 s_PauseMenuChoice;
static s32 s_ScreenshotDelay;

static POLY_FT4 s_ScreenFeedbackPrims0[8];
static POLY_FT4 s_ScreenFeedbackPrims1[8];

// Tentative definitions: commons in the ROM.
s32 g_GpuDrawTime;
s32 g_ProfTextReset;
s32 g_ProfPauseCodes;
s32 g_ProfIris;
s32 g_ProfCollisionPoolReset;
s32 g_GpuDrawPending;
s32 g_ProfHeapFlush;
FrameEnv* g_SubmitDrawEnv;
u32* g_SubmitOt;
s32 g_ProfPadRead;
s32 g_ProfSpriteTable;
s32 g_FrameStartHcount;
s32 g_ScreenFeedbackBlend;
s32 g_ProfTexAnims;
s16 g_SpriteDrawCount;
s32 g_FrameHblanks;
s32 g_ProfSfxVoices;
s32 g_DrawSyncWait;
s32 g_ProfParticles;

void IdleResetTimersTick(void) {
    ScriptGlobalVars* base;
    s32 temp_v0;
    s32 temp_v1;

    base = &g_ScriptGlobals.vars;

    if (base->idleDemoOn != 0) {
        temp_v1 = g_Pads[0].defaultButtons;
        base->menuResetTimer = 0x3C;

        if (temp_v1 != 0) {
            base->idleTimer = 0x384;
            return;
        }

        temp_v0 = base->idleTimer - 1;
        base->idleTimer = temp_v0;
        if (temp_v0 <= 0) {
            base->levelEnd = 1;
            g_PadReplayMode = 2;
        }
    } else {
        base->idleTimer = 0x384;

        if ((g_Pads[0].defaultButtons & 0x30000000) ||
            (((g_Pads[0].defaultButtons & 0x3000) == 0x3000) &&
             (base->menuResetTimer < 0x3C))) {
            if (base->menuResetTimer > 0) {
                base->menuResetTimer = base->menuResetTimer - 1;
                return;
            }
            return;
        }

        g_ScriptGlobals.vars.menuResetTimer = 0x3C;
    }
}

void VSyncSubmitFrame(void) {
    s32 count;

    CdMusicVsyncTick();

    if (s_LoadingFlipTimer != 0) {
        count = s_LoadingFlipTimer + 1;
        s_LoadingFlipTimer = count;
        if (count == 0x11) {
            PutDispEnv(&g_FrameEnvs[0].disp);
        } else if (count == 0x21) {
            s_LoadingFlipTimer = 1;
            PutDispEnv(&g_FrameEnvs[1].disp);
        }
    } else if (g_FrameReadyToSubmit != 0) {
        if (g_SubmitDrawEnv != NULL) {
            PutDrawEnv(&g_SubmitDrawEnv->draw);
            PutDispEnv(&g_SubmitDrawEnv->disp);
        }
        if (g_SubmitOt != NULL) {
            DrawOTag(g_SubmitOt);
        }
        s_GpuDrawStart = ProfTimerStart();
        g_GpuDrawPending = 1;
        g_FrameReadyToSubmit = 0;
    }
}

void DrawSyncGpuTime(void) {
    if (g_GpuDrawPending != 0) {
        g_GpuDrawTime = ProfTimerElapsed(s_GpuDrawStart);
        g_GpuDrawPending = 0;
    }
}

#define ADDR_MASK 0xFFFFFF

void OtSkipEmptyEntries(s32* base, s32 count) {
    s32 i;
    s32* current;
    s32* run_start;

    i = 0;
    current = base + count - 1;
    run_start = NULL;

    if (count > 0) {
        do {
            if (*current == (((s32)current - 4) & ADDR_MASK)) {
                if (run_start == NULL) {
                    run_start = current;
                }
            } else if (run_start != NULL) {
                *run_start = (s32)current & ADDR_MASK;
                run_start = NULL;
            }

            i++;
            current--;
        } while (i < count);
    }

    if (run_start != NULL) {
        *run_start = ADDR_MASK;
    }
}

void DrawScreenBorder(void) {
    LINE_F3* line;

    line = HeapAllocTop(2 * sizeof(LINE_F3));
    if (line != NULL) {
        HeapFreeDeferred(line);

        setSXY0(line, 0x00140010);
        setSXY1(line, 0x00140130);
        setSXY2(line, 0x00E00130);
        setRGBC0(line, 0x8080);
        line->code = 0x48;
        line->pad = 0x55555555;
        addPrimLen(&g_CurOt[10], line, 5);
        line++;

        setSXY0(line, 0x00140010);
        setSXY1(line, 0x00E00010);
        setSXY2(line, 0x00E00130);
        setRGBC0(line, 0x8080);
        line->code = 0x48;
        line->pad = 0x55555555;
        addPrimLen(&g_CurOt[10], line, 5);
    }
}

void GameMain(void) {
    ScriptGlobalVars* object;
    s32 one;
    s32 minusOne;
    register s32* spSave asm("sp");
    s32 result;
    s32 two;
    s32 t1;

    __main();
    ResetCallback();
    SetDispMask(0);
    CdInit();
    ProfTimerInit();
    ResetGraph(0);
    CardInit();
    PadInit(0);
    PadRumblesClear();
    SoundInit();
    InitGeom();
    PauseCodesReset();

    g_FrameReadyToSubmit = 0;
    VSyncCallback(VSyncSubmitFrame);
    DrawSyncCallback(DrawSyncGpuTime);
    ScriptGlobalsClearGame();
    object = &g_ScriptGlobals.vars;
    __asm__ volatile("" : "+r"(object));
    __asm__("" : "=r"(t1) : "0"(1) : "memory");
    object->lives = 4;
    object->musicVolume = 0x100;
    object->sfxVolume = 0x100;
    object->language = 2;
    object->stagesUnlocked = t1;
    object->stage = -1;
    object->vibrationOn = t1;

    MoviePlay(MOVIE_IPLOG);
    MoviePlay(MOVIE_SLOGO);
    MoviePlay(MOVIE_TTS);

    g_FrameReadyToSubmit = 0;
    g_SubmitDrawEnv = 0;
    g_SubmitOt = 0;
    object->nextLevel = 17;
    LevelLoadingScreen();

    g_FrameReadyToSubmit = 0;
    g_SubmitDrawEnv = 0;
    g_SubmitOt = 0;
    object->nextLevel = 40;
    LevelLoadingScreen();

    object->nextLevel = LEVEL_MAIN_MENU;
    object->nextLevel = LEVEL_MAIN_MENU;
    g_Pads[0].buttons = 0;
    g_Pads[0].defaultButtons = 0;

    while (1) {
        one = 1;
        minusOne = -1;
        SetDispMask(0);
        ScriptGlobalsClearLevel();

        g_FrameReadyToSubmit = 0;
        g_SubmitDrawEnv = 0;
        g_SubmitOt = 0;
        g_FrameReadyToSubmit = 0;
        g_SubmitDrawEnv = 0;
        g_SubmitOt = 0;
        LevelLoadingScreen();

        s_LoadingFlipTimer = one;
        ScriptGlobalsClearLevel();
        ScriptGlobalsClearLife();
        RngSeed();
        s_PauseMenuDelay = minusOne;

        if (LevelLoad() == 0) {
            s_LoadingFlipTimer = 0;
            DrawSync(0);
            continue;
        }

        g_ScreenFeedbackBlend = -2;
        s_LoadingFlipTimer = 0;
        g_Pads[0].buttons = 0;
        g_Pads[0].defaultButtons = 0;
        PadInit(1);
        g_ScreenFeedbackPulseActive = 0;
        DrawSync(0);
        VSync(0);

        if (object->prevLevel == LEVEL_MAIN_MENU) {
            g_PadReplayMode = 0;
        } else {
            PadReplayStart();
        }

        SetDispMask(1);
        {
            register s32* scratch asm("t0");
            register s32* addr asm("a2");
            addr = (s32*)0x1F8003FC;
            __asm__ volatile("" : "+r"(addr));
            scratch = addr;
            *(s32**)scratch = spSave;
            scratch = scratch - 1;
            __asm__ volatile("" : "+r"(scratch));
            spSave = scratch;
        }

        if (object->levelDone == 0) {
            do {
                IdleResetTimersTick();
                PadRumblesTick();

                if (g_PadReplayMode == 6) {
                    if ((g_Pads[0].defaultButtons != 0) ||
                        (g_Pads[0].buttons & 0x2000)) {
                        object->levelEnd = one;
                    }
                    if ((g_PadReplayMode == 6) && (object->pauseFlags != 0)) {
                        object->levelEnd = one;
                    }
                }

                if ((g_PadReplayMode == 5) &&
                    (g_Pads[0].defaultButtons & 0x2000)) {
                    object->levelEnd = one;
                }

                if (object->menuResetTimer <= 0) {
                    object->menuResetTimer = 0x3C;
                    object->stage = minusOne;
                    object->nextLevel = LEVEL_MAIN_MENU;
                    object->levelEnd = one;
                    object->levelResult = 0;
                }

                if (object->levelEnd != 0) {
                    if (object->levelEnding == 0) {
                        object->levelEnding = one;
                        object->irisRequest = minusOne;
                    } else if (object->irisRequest == 0) {
                        object->levelDone = one;
                    }
                }

                FrameBeginSwapOt();
                D_8007797C = 0;
                g_DbgPolyCounter = 0;
                g_DbgModelsOnScreen = 0;
                g_DbgModelsProcessed = 0;
                g_DbgActorsProcessed = 0;
                g_SpriteDrawCount = 0;

                g_ProfHeapFlush = ProfTimerStart();
                HeapFlushDeferred();
                g_ProfHeapFlush = ProfTimerElapsed(g_ProfHeapFlush);
                g_ProfTextReset = ProfTimerStart();
                TextReset();
                g_ProfTextReset = ProfTimerElapsed(g_ProfTextReset);
                g_ProfSpriteTable = ProfTimerStart();
                SpriteTableTickFrames();
                g_ProfSpriteTable = ProfTimerElapsed(g_ProfSpriteTable);
                g_ProfCollisionPoolReset = ProfTimerStart();
                CollisionPoolReset();
                g_ProfCollisionPoolReset =
                    ProfTimerElapsed(g_ProfCollisionPoolReset);
                g_ProfPauseCodes = ProfTimerStart();
                PauseCodesMatch();
                g_ProfPauseCodes = ProfTimerElapsed(g_ProfPauseCodes);
                g_ProfSfxVoices = ProfTimerStart();
                SfxVoicesTick();
                g_ProfSfxVoices = ProfTimerElapsed(g_ProfSfxVoices);
                g_ProfPadRead = ProfTimerStart();
                PadRead(0);
                PadRead(1);
                g_ProfPadRead = ProfTimerElapsed(g_ProfPadRead);
                LevelLogicFrame();
                g_ProfIris = ProfTimerStart();
                IrisTransitionTick();
                g_ProfIris = ProfTimerElapsed(g_ProfIris);
                func_80011B24();

                if (object->pauseFlags == 0) {
                    g_ProfParticles = ProfTimerStart();
                    ParticlesTickFrames();
                }
                ParticlesUpdateDraw();
                if (object->pauseFlags == 0) {
                    g_ProfParticles = ProfTimerElapsed(g_ProfParticles);
                }

                PauseMenuUpdate();
                if (object->debugFlags & 4) {
                    PathsDraw(s_DrawAllPaths);
                }

                if (object->pauseFlags == 0) {
                    g_ProfTexAnims = ProfTimerStart();
                    TexAnimsTick();
                    g_ProfTexAnims = ProfTimerElapsed(g_ProfTexAnims);
                }

                TextDraw();
                g_FrameHblanks = VSync(1) - g_FrameStartHcount;
                g_DrawSyncWait = ProfTimerStart();
                DrawSync(0);
                g_DrawSyncWait = ProfTimerElapsed(g_DrawSyncWait);
                g_FrameReadyToSubmit = 1;
                g_SubmitDrawEnv = g_CurDrawEnv;
                g_SubmitOt = &g_CurOt[0x3FF];
                VSync(2);
                g_FrameStartHcount = VSync(1);
            } while (object->levelDone == 0);
        }

        {
            s32 flag = g_PadReplayMode;

            if ((flag != 0) && (object->prevLevel != LEVEL_MAIN_MENU)) {
                if (flag & 4) {
                    object->levelResult = 0;
                    object->stage = minusOne;
                    object->levelFlags |= 0x2000;
                }
                PadReplayStop();
            }
        }

        PadRumblesClear();
        SfxVoicesStop();
        CdMusicStop();
        spSave = spSave + 1;
        spSave = *(s32**)spSave;
        ParticlePoolFree();

        if (object->levelResult == one) {
            object->lives = 4;
            object->levelResult = 0;
            object->nextLevel = 43;
            object->stage = 0;
        }

        if (object->levelResult == 2) {
            s32 countdown;
            register s32 nextState asm("v0");

            countdown = object->gears;
            object->levelResult = 0;
            object->resultGears = countdown;

            if (countdown >= 0x64) {
                object->resultGears = 0x63;
            } else if (countdown < 0) {
                object->resultGears = 0;
            }

            //! @bug enemyCount is not checked: a kill in a level whose spawn
            //! points hold no enemy divides by 0.
            if (object->enemiesKilled != 0) {
                result =
                    ((object->enemiesKilled * 0x64) / object->enemyCount) + 2;
                object->resultTorture = result;
                if (result >= 0x64) {
                    object->resultTorture = 0x63;
                }
            } else {
                object->resultTorture = 0;
            }

            if (object->prevLevel == 24) {
                MoviePlay(MOVIE_FLIC);
                MoviePlay(MOVIE_CRED);
                g_FrameReadyToSubmit = 0;
                g_SubmitDrawEnv = 0;
                g_SubmitOt = 0;
                object->nextLevel = 15;
                LevelLoadingScreen();
                object->lives = 4;
                __asm__ volatile("" ::: "memory");
                object->stage = minusOne;
                object->continues = 0;
                nextState = LEVEL_MAIN_MENU;
                __asm__ volatile("" : "+r"(nextState));
                object->stagesUnlocked = one;
            } else {
                register s32 flag asm("v0");
                flag = object->levelFlags & 0x2000;
                if (!flag) {
                    nextState = 44;
                } else {
                    nextState = LEVEL_MAIN_MENU;
                }
            }
            object->nextLevel = nextState;
        }

        if (object->idleTimer > 0) {
            continue;
        }

        object->idleTimer = 0x384;

        two = 2;
        if (s_ReplayLevel == two) {
            object->nextLevel = one;
            s_ReplayLevel = one;
            continue;
        }

        object->nextLevel = two;
        s_ReplayLevel = two;
        continue;
    }
}

s32 CamKeysClose(CameraKey* key, PathPoint* frame) {
    if (frame->steps != 0) {
        if (ABS(key[0].viewX - key[1].viewX) >= 2) {
            goto fail;
        }
        if (ABS(key[0].viewY - key[1].viewY) >= 2) {
            goto fail;
        }
        if (ABS(key[0].viewZ - key[1].viewZ) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotX - key[1].pivotX) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotY - key[1].pivotY) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotZ - key[1].pivotZ) >= 2) {
            goto fail;
        }
        if (((key[0].rotX - key[1].rotX) & 0xFFF) >= 2) {
            goto fail;
        }
        if (ABS(((key[0].rotY - frame[0].angle) & 0xFFF) -
                ((key[1].rotY - frame[1].angle) & 0xFFF)) >= 2) {
            goto fail;
        }
        if (((key[0].unk12 - key[1].unk12) & 0xFFF) >= 2) {
            goto fail;
        }
    }
    return 1;

fail:
    return 0;
}

// A copy of CamKeysClose that nothing calls.
s32 CamKeysCloseUnused(CameraKey* key, PathPoint* frame) {
    if (frame->steps != 0) {
        if (ABS(key[0].viewX - key[1].viewX) >= 2) {
            goto fail;
        }
        if (ABS(key[0].viewY - key[1].viewY) >= 2) {
            goto fail;
        }
        if (ABS(key[0].viewZ - key[1].viewZ) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotX - key[1].pivotX) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotY - key[1].pivotY) >= 2) {
            goto fail;
        }
        if (ABS(key[0].pivotZ - key[1].pivotZ) >= 2) {
            goto fail;
        }
        if (((key[0].rotX - key[1].rotX) & 0xFFF) >= 2) {
            goto fail;
        }
        if (ABS(((key[0].rotY - frame[0].angle) & 0xFFF) -
                ((key[1].rotY - frame[1].angle) & 0xFFF)) >= 2) {
            goto fail;
        }
        if (((key[0].unk12 - key[1].unk12) & 0xFFF) >= 2) {
            goto fail;
        }
    }
    return 1;

fail:
    return 0;
}

static inline void CamTweakWrite(s32 fd) {
    s32 len;
    s32 done;

    len = 0;
    while (g_PrintBuffer[len] != 0) {
        len++;
    }
    done = 0;
    do {
        done += PCwrite(fd, &g_PrintBuffer[done], len - done);
    } while (done != len);
}

void CamTweakSave(void) {
    s32 i;
    s32 fd;
    s32 j;
    PathHeader* anim;
    PathPoint* frame;
    CameraKey* key;

    if (g_Paths != NULL) {
        fd = PCcreat("C:\\CAMTWEAK.PTH", 0);
        if (fd != -1) {
            sprintf(g_PrintBuffer, "; format: path position Y Z Rx Ry\r\n\r\n");
            CamTweakWrite(fd);
            anim = g_Paths;
            for (i = 0; i < g_PathCount; i++, anim++) {
                frame = anim->points;
                key = anim->cameraKeys;
                for (j = 0; j < anim->pointCount; j++, frame++, key++) {
                    if (j == 0 || j == anim->pointCount - 1 ||
                        (CamKeysClose(key - 1, frame - 1) == 0 &&
                         !(frame->keyFlags & 1))) {
                        sprintf(
                            g_PrintBuffer,
                            "@PATH%d: CAM_MOD % 6ld % 6d % 6d % 5d % 5d\r\n",
                            anim->id, frame->distance, key->viewY, key->viewZ,
                            key->rotX, (key->rotY - frame->angle) & 0xFFF);
                        CamTweakWrite(fd);
                    }
                }
                sprintf(g_PrintBuffer, "\r\n");
                CamTweakWrite(fd);
            }
            while (PCclose(fd) < 0) {
            }
        }
    }
}

void CamKeyCopyToNext(CameraKey* key, PathPoint* frame) {
    if (frame->steps != 0) {
        key[1].viewX = key[0].viewX;
        key[1].viewY = key[0].viewY;
        key[1].viewZ = key[0].viewZ;
        key[1].pivotX = key[0].pivotX;
        key[1].pivotY = key[0].pivotY;
        key[1].pivotZ = key[0].pivotZ;
        key[1].rotX = key[0].rotX;
        key[1].rotY = (frame[1].angle + key[0].rotY - frame[0].angle) & 0xFFF;
        key[1].unk12 = key[0].unk12;
    }
}

void CamKeysFillInterpolated(CameraKey* key, PathPoint* frame) {
    if (frame->steps != 0) {
        do {
            if (frame[1].keyFlags & 1) {
                CamKeyCopyToNext(key, frame);
            } else if (CamKeysClose(key, frame) == 0) {
                return;
            }
            key++;
            frame++;
        } while (frame->steps != 0);
    }
}

// Interpolates the keys between the previous key (the last one whose frame
// has flag 0x1 of keyFlags clear) and this one, by path distance.
void CamKeysInterpolate(CameraKey* key, PathPoint* frame) {
    CameraKey* prev;
    PathPoint* prevFrame;
    CameraKey* k;
    PathPoint* f;
    s32 duration;
    s32 t;
    s32 d0, d2, d4, d6, d8, dA, dE, d10, d12;
    s32 base;

    if (frame->distance == 0) {
        return;
    }
    prevFrame = frame - 1;
    if (frame->keyFlags & 1) {
        return;
    }
    prev = key - 1;
    while (prevFrame->distance != 0 && (prevFrame->keyFlags & 1)) {
        prev--;
        prevFrame--;
    }
    duration = frame->distance - prevFrame->distance;
    d0 = key->viewX - prev->viewX;
    d2 = key->viewY - prev->viewY;
    d4 = key->viewZ - prev->viewZ;
    d6 = key->pivotX - prev->pivotX;
    d8 = key->pivotY - prev->pivotY;
    dA = key->pivotZ - prev->pivotZ;
    dE = key->rotX - prev->rotX;
    base = (prev->rotY - prevFrame->angle) & 0xFFF;
    d10 =
        ((((key->rotY - frame->angle) & 0xFFF) - base + 0x800) & 0xFFF) - 0x800;
    d12 = key->unk12 - prev->unk12;

    for (k = prev + 1, f = prevFrame + 1; k < key; k++, f++) {
        t = f->distance - prevFrame->distance;
        k->viewX = prev->viewX + d0 * t / duration;
        k->viewY = prev->viewY + d2 * t / duration;
        k->viewZ = prev->viewZ + d4 * t / duration;
        k->pivotX = prev->pivotX + d6 * t / duration;
        k->pivotY = prev->pivotY + d8 * t / duration;
        k->pivotZ = prev->pivotZ + dA * t / duration;
        k->rotX = prev->rotX + dE * t / duration;
        k->rotY = (f->angle + (d10 * t / duration + base)) & 0xFFF;
        k->unk12 = prev->unk12 + d12 * t / duration;
    }
}

void CamTweakApply(void) {
    EntityData* data;
    PathHeader* anim;
    PathPoint* frame;
    CameraKey* key;
    s32 index;
    s32 i;
    s32 ok;

    if (g_PlayerEntity != NULL) {
        data = g_PlayerEntity->data;
        anim = data->pathState.path;
        if (anim != NULL) {
            index = data->pathState.point;
            frame = &anim->points[index];
            key = &anim->cameraKeys[index];
            while ((frame->keyFlags & 1) && index != 0) {
                index--;
                frame--;
                key--;
            }

            CamKeysFillInterpolated(key, frame);

            ok = 1;
            for (i = index; i < data->pathState.path->pointCount; i++, frame++,
                key++) {
                if (CamKeysClose(key, frame) == 0) {
                    ok = 0;
                }
                key->viewY += g_CamTweakOffset[1];
                key->viewZ += g_CamTweakOffset[2];
                key->rotX += g_CamTweakRot[0];
                key->rotY += g_CamTweakRot[1];
                if (ok == 0) {
                    break;
                }
            }

            if (frame->steps != 0) {
                CamKeysInterpolate(key + 1, frame + 1);
            }

            CamKeysInterpolate(&data->pathState.path->cameraKeys[index],
                               &data->pathState.path->points[index]);

            g_CamTweakOffset[0] = 0;
            g_CamTweakOffset[1] = 0;
            g_CamTweakOffset[2] = 0;
            g_CamTweakRot[0] = 0;
            g_CamTweakRot[1] = 0;
            g_CamTweakRot[2] = 0;
        }
    }
}

void CamKeysCopyForward(void) {
    EntityData* data;
    PathHeader* anim;
    PathPoint* frame;
    CameraKey* key;
    s32 x0;
    s32 x2;
    s32 x4;
    s32 x6;
    s32 x8;
    s32 xA;
    s32 xE;
    s32 x10;
    s32 x12;
    s32 i;
    s32 ok;

    if (g_PlayerEntity != NULL) {
        data = g_PlayerEntity->data;
        anim = data->pathState.path;
        if (anim != NULL) {
            frame = &anim->points[data->pathState.point];
            key = &anim->cameraKeys[data->pathState.point];
            if (CamKeysClose(key, frame) == 0) {
                ok = 1;
                x0 = key->viewX;
                x2 = key->viewY;
                x4 = key->viewZ;
                x6 = key->pivotX;
                x8 = key->pivotY;
                xA = key->pivotZ;
                xE = key->rotX;
                x10 = key->rotY - frame->angle;
                x12 = key->unk12;
                frame++;
                key++;
                for (i = data->pathState.point + 1;
                     i < data->pathState.path->pointCount;
                     i++, frame++, key++) {
                    if (CamKeysClose(key, frame) == 0) {
                        ok = 0;
                    }
                    key->viewX = x0;
                    key->viewY = x2;
                    key->viewZ = x4;
                    key->pivotX = x6;
                    key->pivotY = x8;
                    key->pivotZ = xA;
                    key->rotX = xE;
                    key->rotY = (frame->angle + x10) & 0xFFF;
                    key->unk12 = x12;
                    if (ok == 0) {
                        break;
                    }
                }
            }
        }
    }
}

void CamKeysResetPath(void) {
    EntityData* data;
    PathHeader* anim;
    PathPoint* frame;
    CameraKey* key;
    s32 i;

    if (g_PlayerEntity != NULL) {
        data = g_PlayerEntity->data;
        anim = data->pathState.path;
        if (anim != NULL) {
            frame = anim->points;
            key = anim->cameraKeys;
            for (i = 0; i < data->pathState.path->pointCount; i++, frame++,
                key++) {
                key->viewX = 0;
                key->viewY = 0;
                key->viewZ = -0x1900;
                key->pivotX = 0;
                key->pivotY = -0x640;
                key->pivotZ = 0;
                key->rotX = -0xE9;
                key->rotY = (frame->angle + 0x400) & 0xFFF;
                key->unk12 = 0;
            }

            g_CamTweakOffset[0] = 0;
            g_CamTweakOffset[1] = 0;
            g_CamTweakOffset[2] = 0;
            g_CamTweakRot[0] = 0;
            g_CamTweakRot[1] = 0;
            g_CamTweakRot[2] = 0;
        }
    }
}

void func_80011B24(void) {}

void ScreenFeedbackPulseDraw(void) {
    RECT vram;
    POLY_FT4* prim;
    s32 x;
    s32 remaining;
    s32 dx;
    s32 dy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y2;
    s32 w;
    s32 h;
    s32 step;
    // s16: its extension to the s32 argument is what loop.c moves out of the
    // loop first, which keeps the address of g_ScreenFeedbackColor inside it.
    s16 height;
    s32 vramY;

    ScreenFeedbackPulseTick();
    if (!(g_DrawBufferIndex & 1)) {
        prim = s_ScreenFeedbackPrims0;
        vram.y = 0x100;
        vram.x = 0;
    } else {
        prim = s_ScreenFeedbackPrims1;
        vram.y = 0;
        vram.x = 0;
    }
    remaining = g_Screen.width;
    dx =
        (g_Screen.width - FixedMulShift(g_ScreenFeedbackScale, remaining, 8)) >>
        1;
    x = 0;
    dy = (g_Screen.height -
          FixedMulShift(g_ScreenFeedbackScale, g_Screen.height, 8)) >>
         1;
    dx += g_ScreenFeedbackDx;
    dy += g_ScreenFeedbackDy;
    step = 0xC0;
    height = 0xF0;
    while (remaining > 0) {
        x0 = FixedMulShift(g_ScreenFeedbackScale, x, 8);
        y0 = FixedMulShift(g_ScreenFeedbackScale, 0, 8);
        // Both arms scale the height: the ROM has the call in each.
        if (remaining >= step) {
            x1 = FixedMulShift(g_ScreenFeedbackScale, x + step, 8);
            y2 = FixedMulShift(g_ScreenFeedbackScale, height, 8);
            w = step;
            h = height;
        } else {
            x1 = FixedMulShift(g_ScreenFeedbackScale, x + remaining, 8);
            y2 = FixedMulShift(g_ScreenFeedbackScale, height, 8);
            w = remaining;
            h = height;
        }
        x0 += dx;
        y0 += dy;
        x1 += dx;
        y2 += dy;
        prim->v2 = h;
        prim->v3 = h;
        prim->x0 = x0;
        prim->y0 = y0;
        prim->x1 = x1;
        prim->y1 = y0;
        prim->x2 = x0;
        prim->y2 = y2;
        prim->x3 = x1;
        prim->y3 = y2;
        prim->u0 = 0;
        prim->v0 = 0;
        prim->u1 = w;
        prim->v1 = 0;
        prim->u2 = 0;
        prim->u3 = w;
        prim->r0 = g_ScreenFeedbackColor[0];
        prim->g0 = g_ScreenFeedbackColor[1];
        prim->b0 = g_ScreenFeedbackColor[2];
        vramY = vram.y;
        prim->tpage = ((vram.x + x) >> 6) | ((vramY & 0x100) >> 4) | 0x100;
        if (g_ScreenFeedbackBlend == -1) {
            prim->code = 0x2C;
            addPrimLen(&g_CurOt[0x3FF], prim, 9);
        } else {
            prim->code = 0x2E;
            prim->tpage |= g_ScreenFeedbackBlend << 5;
            addPrimLen(g_CurOt, prim, 9);
        }
        x += step;
        remaining -= step;
        prim++;
    }
}

void AdjustDisplayPosition(void) {
    DISPENV env;
    s32 buttons;

    env.disp.w = 0x140;
    env.disp.x = 0;
    env.disp.y = 0;
    env.disp.h = 0xF0;
    env.screen.x = 0;
    env.screen.y = 0;
    env.screen.w = 0x100;
    env.screen.h = 0xF0;
    env.isinter = 0;
    env.isrgb24 = 0;
    env.pad0 = 0;
    env.pad1 = 0;

    if (g_Pads[0].defaultButtons & 0x80) {
        do {
            VSync(0);
            PadRead(0);

            buttons = g_Pads[0].defaultButtons;
            if (buttons & 4) {
                env.disp.x -= 8;
            }
            if (buttons & 8) {
                env.disp.x += 8;
            }
            if (buttons & 1) {
                env.disp.y -= 8;
            }
            if (buttons & 2) {
                env.disp.y += 8;
            }

            PutDispEnv(&env);
        } while (g_Pads[0].defaultButtons & 0x80);
    }
}

void RequestedPauseStart(void) {
    ScriptGlobalVars* base = &g_ScriptGlobals.vars;
    register s32 flags asm("v1");
    register s32 value asm("v0");

    flags = base->pauseFlags;
    value = flags & 2;
    if (value == 0) {
        value = flags | 2;
        base->pauseFlags = value;
        PadSetMotors(0, 0, 0);

        value = base->pauseFlags & 1;
        if (value == 0) {
            SfxVoicesPause();
        }
    }
}

void RequestedPauseEnd(void) {
    ScriptGlobalVars* base = &g_ScriptGlobals.vars;
    register s32 flags asm("v0");
    s32 original;

    original = base->pauseFlags;
    if (original & 2) {
        flags = original & ~2;
        base->pauseFlags = flags;
        if (flags == 0) {
            SfxVoicesResume();
        }
    }
}

void PauseMenuOpen(void) {
    ScriptGlobalVars* base = &g_ScriptGlobals.vars;
    register s32 flags asm("v1");
    register s32 value asm("v0");

    flags = base->pauseFlags;
    value = flags & 1;
    if (value == 0) {
        value = flags | 1;
        base->pauseFlags = value;
        CdMusicUserMute();
        PadSetMotors(0, 0, 0);

        value = base->pauseFlags & 2;
        if (value == 0) {
            SfxVoicesPause();
        }
    }
}

void PauseMenuClose(void) {
    ScriptGlobalVars* base = &g_ScriptGlobals.vars;
    register s32 flags asm("v1");
    register s32 value asm("v0");

    flags = base->pauseFlags;
    value = flags & 1;
    if (value != 0) {
        value = flags & ~1;
        base->pauseFlags = value;
        CdMusicUserDemute();

        value = base->pauseFlags;
        if (value == 0) {
            SfxVoicesResume();
        }
    }
}

void PauseMenuUpdate(void) {
    s32 value;
    s32 mode;

    if (g_ScriptGlobals.vars.levelEnd == 0 &&
        g_ScriptGlobals.vars.irisNotOpen == 0 &&
        g_ScriptGlobals.vars.irisRequest == 0) {
        if (g_ScriptGlobals.vars.pauseRequest == 1 ||
            g_ScriptGlobals.vars.pauseRequest < 0) {
            RequestedPauseStart();
            g_ScriptGlobals.vars.pauseRequest *= 2;
            goto check_state;
        }
    } else if (g_ScriptGlobals.vars.pauseRequest < 0) {
        goto check_state;
    }
    value = g_ScriptGlobals.vars.pauseRequest;
    if (value >= 2 && !(g_ScriptGlobals.vars.pauseFlags & 1) &&
        (g_Pads[0].defaultButtons & 0x500000)) {
        if ((g_ScriptGlobals.vars.pauseRequest = value - 2) == 0) {
            RequestedPauseEnd();
        }
    }

check_state:
    if ((u32)(g_ScriptGlobals.vars.padStatus - 2) < 2) {
        s_PauseMenuDelay = 1;
    }
    if (s_PauseMenuDelay > 0 && g_ScriptGlobals.vars.irisNotOpen == 0 &&
        g_ScriptGlobals.vars.levelEnd == 0 &&
        g_ScriptGlobals.vars.irisRequest == 0) {
        s_PauseMenuDelay--;
        if (s_PauseMenuDelay != 0) {
            return;
        }
        s_ScreenshotDelay = 0;
        s_PauseMenuBlink = 0;
        s_PauseMenuState = 0;
        s_PauseMenuChoice = 0;
        PauseMenuOpen();
    } else if (
        s_PauseMenuDelay != 0 && !(g_ScriptGlobals.vars.levelFlags & 0x10) &&
        (g_Pads[0].defaultButtons & 0x20000000) &&
        g_ScriptGlobals.vars.levelEnd == 0 &&
        g_ScriptGlobals.vars.irisNotOpen == 0 &&
        g_ScriptGlobals.vars.irisRequest == 0) {
        s_PauseMenuDelay = 2;
    }
    if (s_PauseMenuDelay != 0) {
        return;
    }

    mode = g_ScriptGlobals.vars.padStatus;
    if (mode == 2) {
        TextBoxDraw(0x19, 0x3C, 0x10E, 0x42, 2);
        switch (g_ScriptGlobals.vars.language) {
        case 0:
            TextQueue(
                "CONTROLLER NON SUPPORTATO RILEVATO", 0x23, 0x46, 8, 0x56);
            TextQueue("NELL'INGRESSO CONTROLLER 1.", 0x23, 0x54, 8, 0x56);
            TextQueue("INSERIRE CONTROLLER VALIDO.", 0x23, 0x70, 8, 0x56);
            break;
        case 1:
            TextQueue("DETECTADO MANDO INCOMPATIBLE", 0x23, 0x46, 8, 0x56);
            TextQueue("EN EL PUERTO DEL MANDO 1.", 0x23, 0x54, 8, 0x56);
            TextQueue("INTRODUCIR MANDO APROPIADO.", 0x23, 0x70, 8, 0x56);
            break;
        case 3:
            TextQueue(
                "CONTROLLER IN CONTROLLER STECKPLATZ 1", 0x23, 0x46, 8, 0x56);
            TextQueue("NICHT UNTERST\334TZT.", 0x23, 0x54, 8, 0x56);
            TextQueue("BITTE UNTERST\334TZTEN CONTROLLER", 0x23, 0x62, 8, 0x56);
            TextQueue("ANSCHLIE\337EN.", 0x23, 0x70, 8, 0x56);
            break;
        case 4:
            TextQueue(
                "LE PORT DE MANETTE N\2601 NE SUPPORTE", 0x23, 0x46, 8, 0x56);
            TextQueue("PAS LA MANETTE ACTUELLE.", 0x23, 0x54, 8, 0x56);
            TextQueue(
                "VEUILLEZ INS\311RER UNE MANETTE VALIDE.", 0x23, 0x70, 8, 0x56);
            break;
        default:
            TextQueue("THE CONTROLLER PLUGGED INTO", 0x23, 0x46, 8, 0x56);
            TextQueue(
                "CONTROLLER PORT 1 IS NOT SUPPORTED.", 0x23, 0x54, 8, 0x56);
            TextQueue(
                "PLEASE INSERT A SUPPORTED CONTROLLER.", 0x23, 0x70, 8, 0x56);
            break;
        }
    } else if (mode == 3) {
        TextBoxDraw(0x19, 0x3C, 0x10E, 0x42, 2);
        switch (g_ScriptGlobals.vars.language) {
        case 0:
            TextQueue("NESSUN CONTROLLER RILEVATO", 0x23, 0x46, 8, 0x56);
            TextQueue("NELL'INGRESSO CONTROLLER 1.", 0x23, 0x54, 8, 0x56);
            TextQueue("INSERIRE CONTROLLER VALIDO.", 0x23, 0x70, 8, 0x56);
            break;
        case 1:
            TextQueue(
                "NO SE HA DETECTADO NING\332N MANDO", 0x23, 0x46, 8, 0x56);
            TextQueue("EN EL PUERTO DEL MANDO 1.", 0x23, 0x54, 8, 0x56);
            TextQueue("INTRODUCIR MANDO APROPIADO.", 0x23, 0x70, 8, 0x56);
            break;
        case 3:
            TextQueue("KEIN CONTROLLER IN CONTROLLER ", 0x23, 0x46, 8, 0x56);
            TextQueue("STECKPLATZ 1.", 0x23, 0x54, 8, 0x56);
            TextQueue("BITTE UNTERST\334TZTEN CONTROLLER", 0x23, 0x62, 8, 0x56);
            TextQueue("ANSCHLIE\337EN.", 0x23, 0x70, 8, 0x56);
            break;
        case 4:
            TextQueue(
                "LE PORT DE MANETTE N\2601 NE D\311TECTE", 0x23, 0x46, 8, 0x56);
            TextQueue("AUCUNE MANETTE.", 0x23, 0x54, 8, 0x56);
            TextQueue(
                "VEUILLEZ INS\311RER UNE MANETTE VALIDE.", 0x23, 0x70, 8, 0x56);
            break;
        default:
            TextQueue(
                "THERE IS NO CONTROLLER PLUGGED INTO", 0x23, 0x46, 8, 0x56);
            TextQueue("CONTROLLER PORT 1.", 0x23, 0x54, 8, 0x56);
            TextQueue(
                "PLEASE INSERT A SUPPORTED CONTROLLER.", 0x23, 0x70, 8, 0x56);
            break;
        }
    } else {
        if (g_ScriptGlobals.vars.levelFlags & 0x10) {
            goto quit;
        }
        if (s_ScreenshotDelay != 0) {
            s_ScreenshotDelay--;
            if (s_ScreenshotDelay == 0) {
                SaveScreenshot();
            }
        }
        if (s_ScreenshotDelay == 0) {
            TextBoxDraw(0x78, 0x28, 0x5A, 0x64, 2);
        }
        switch (s_PauseMenuState) {
        case 0:
            if (s_ScreenshotDelay == 0) {
                SpriteFrameDraw(
                    0x82, 0x32, 0x26, g_ScriptGlobals.vars.language);
                SpriteFrameDraw(0x96, 0x5A, 0x26, 0xF);
            }
            if (g_Pads[0].defaultButtons & 0x10000000) {
                SfxPlayVoice(
                    0x2E, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                s_PauseMenuState = 1;
            }
            break;
        case 1:
            if (g_Pads[0].defaultButtons & 0x30000) {
                SfxPlayVoice(
                    0x2D, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
            }
            if (g_Pads[0].defaultButtons & 0x10000) {
                s_PauseMenuChoice--;
                if (s_PauseMenuChoice < 0) {
                    s_PauseMenuChoice = 1;
                }
            }
            if (g_Pads[0].defaultButtons & 0x20000) {
                s_PauseMenuChoice++;
                if (s_PauseMenuChoice >= 2) {
                    s_PauseMenuChoice = 0;
                }
            }
            if (g_Pads[0].defaultButtons & 0x400000) {
                SfxPlayVoice(
                    0x2E, SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
                if (s_PauseMenuChoice != 1) {
                    goto quit;
                }
                s_PauseMenuState = 2;
            }
            if (s_ScreenshotDelay == 0) {
                if (!(s_PauseMenuBlink & 8)) {
                    if (s_PauseMenuChoice == 0) {
                        SpriteFrameDraw(0x87, 0x44, 0x26, 0x10);
                    } else if (s_PauseMenuChoice == 1) {
                        SpriteFrameDraw(0x88, 0x50, 0x26, 0x10);
                    }
                }
                SpriteFrameDraw(
                    0x82, 0x32, 0x26, g_ScriptGlobals.vars.language + 5);
                SpriteFrameDraw(0x96, 0x5A, 0x26, 0xF);
            }
            break;
        case 2:
            if (g_ScriptGlobals.vars.levelEnd == 0) {
                if (g_Pads[0].defaultButtons & 0x30000) {
                    SfxPlayVoice(0x2D, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                                 SFX_NOT_POSITIONAL);
                    s_PauseMenuChoice ^= 1;
                }
                if (g_ScriptGlobals.vars.levelEnd == 0 &&
                    (g_Pads[0].defaultButtons & 0x400000)) {
                    SfxPlayVoice(0x2E, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                                 SFX_NOT_POSITIONAL);
                    if (s_PauseMenuChoice != 0) {
                        goto quit;
                    }
                    g_ScriptGlobals.vars.stage = -1;
                    g_ScriptGlobals.vars.levelEnd = 1;
                    g_ScriptGlobals.vars.nextLevel = LEVEL_MAIN_MENU;
                    g_ScriptGlobals.vars.levelResult = 0;
                }
            }
            if (s_ScreenshotDelay == 0) {
                if (!(s_PauseMenuBlink & 8) ||
                    g_ScriptGlobals.vars.levelEnd != 0) {
                    if (s_PauseMenuChoice == 0) {
                        SpriteFrameDraw(0x87, 0x44, 0x26, 0x10);
                    } else if (s_PauseMenuChoice == 1) {
                        SpriteFrameDraw(0x88, 0x50, 0x26, 0x10);
                    }
                }
                SpriteFrameDraw(
                    0x82, 0x32, 0x26, g_ScriptGlobals.vars.language + 10);
                SpriteFrameDraw(0x96, 0x5A, 0x26, 0xF);
            }
            break;
        }
        s_PauseMenuBlink++;
        if (g_ScriptGlobals.vars.levelEnd == 0 &&
            (g_Pads[0].defaultButtons & 0x20000000)) {
            goto quit;
        }
    }
    return;

quit:
    PauseMenuClose();
    s_PauseMenuDelay = -1;
}

void DebugOverlayDraw(void) {
    u32 stat1;
    u32 stat0;
    s32 row = 0xA;
    s32 y;
    EntityData* data;
    PathPoint* frame;
    PathHeader* anim;

    stat0 = HeapFreeBytes();
    stat1 = (u32)HeapTotalBytes() >> 10;
    sprintf(g_PrintBuffer, "MEMORY LEFT: %ldK/%ldK (%ld)", stat0 >> 10, stat1,
            HeapAllocCount());
    TextPrint(g_PrintBuffer, row, row, 2);
    sprintf(g_PrintBuffer, "PROCESSOR USAGE : %3ld%% (%ld)",
            (g_FrameHblanks * 0x64 + 0x80) >> 9, g_FrameHblanks);
    TextPrint(g_PrintBuffer, row, 0x19, 2);
    sprintf(g_PrintBuffer, "GPU USAGE : %3ld%% (%5ld) WAIT %ld",
            g_GpuDrawTime / 320, g_GpuDrawTime, g_DrawSyncWait);
    TextPrint(g_PrintBuffer, row, 0x23, 2);
    sprintf(g_PrintBuffer, "MODELS PROCESSED: %d", g_DbgModelsProcessed);
    TextPrint(g_PrintBuffer, row, 0x32, 2);
    sprintf(g_PrintBuffer, "MODELS ON SCREEN: %d", g_DbgModelsOnScreen);
    TextPrint(g_PrintBuffer, row, 0x3C, 2);
    sprintf(g_PrintBuffer, "ACTORS PROCESSED: %d/%ld", g_DbgActorsProcessed,
            g_EntityPoolSize);
    TextPrint(g_PrintBuffer, row, 0x50, 2);
    sprintf(
        g_PrintBuffer, "ACTOR POLYS ON SCREEN: %d", g_DbgActorPolysOnScreen);
    TextPrint(g_PrintBuffer, row, 0x64, 2);
    sprintf(
        g_PrintBuffer, "WORLD POLYS ON SCREEN: %d", g_DbgWorldPolysOnScreen);
    TextPrint(g_PrintBuffer, row, 0x6E, 2);
    sprintf(g_PrintBuffer, "POLYS IN WORLD: %d(%dT + %dQ)", g_WorldPolyCount,
            g_WorldTriCount, g_WorldQuadCount);
    TextPrint(g_PrintBuffer, row, 0x7D, 2);
    sprintf(g_PrintBuffer, "MODELS IN WORLD: %d*%d = %dK", g_WorldInstanceCount,
            0x24, ((u32)g_WorldInstanceCount * 0x24 + 0x3FF) >> 10);
    TextPrint(g_PrintBuffer, row, 0x87, 2);
    sprintf(g_PrintBuffer, "TOTAL PATH POINTS: %ld", g_PathPointCount);
    TextPrint(g_PrintBuffer, row, 0x91, 2);

    if (g_PlayerEntity != NULL) {
        data = g_PlayerEntity->data;
        anim = data->pathState.path;
        if (anim != NULL) {
            y = 0xA0;
            frame = &anim->points[data->pathState.point];

            sprintf(g_PrintBuffer, "%s",
                    frame->surface < 12 ? s_SurfaceNames[frame->surface]
                                        : s_SurfaceNames[11]);
            TextPrint(g_PrintBuffer, row, y, 0);
            y += 0xA;

            //! @bug Flags above 3 print "3 WOOD": both fallbacks are [3], not
            //! "**UNKNOWN**" at [4].
            sprintf(g_PrintBuffer, "%s",
                    frame->flags[0] < 3 ? s_PathFlagNames[frame->flags[0]]
                                        : s_PathFlagNames[3]);
            TextPrint(g_PrintBuffer, row, y, 0);
            y += 0xA;

            sprintf(g_PrintBuffer, "%s",
                    frame->flags[1] < 3 ? s_PathFlagNames[frame->flags[1]]
                                        : s_PathFlagNames[3]);
            TextPrint(g_PrintBuffer, row, y, 0);
            y += 0xF;

            TextPrint("WEX: PATH  COARSE FINE POS", row, y, 2);
            y += 0xA;
            sprintf(g_PrintBuffer, "%d", g_FocusPathState->path->id);
            TextPrint(g_PrintBuffer, row + 0x28, y, 0);
            sprintf(g_PrintBuffer, "%d", data->pathState.point);
            TextPrint(g_PrintBuffer, row + 0x58, y, 0);
            sprintf(g_PrintBuffer, "%d", data->pathState.step);
            TextPrint(g_PrintBuffer, row | 0x90, y, 0);
            sprintf(g_PrintBuffer, "%ld", data->pathState.distance >> 12);
            TextPrint(g_PrintBuffer, row + 0xB8, y, 0);
        }
    }
}

#define SWAP_RB(p)                                                             \
    ((((p) & 0x1F) << 10) | ((p) & 0x3E0) | (((p) & 0x7C00) >> 10))

#define WRITE_ALL(fd, data, size)                                              \
    {                                                                          \
        s32 done = 0;                                                          \
        s32 total = (size);                                                    \
                                                                               \
        do {                                                                   \
            done += PCwrite(fd, (data) + done, total - done);                  \
        } while (done != total);                                               \
    }

// Saves the displayed frame buffer to the PC as the next free
// "<g_PcPathPrefix>SONYnnnn.TGA", 16 rows at a time, bottom up.
void SaveScreenshot(void) {
    RECT rect;
    u16 pixel[2];
    char name[0x80];
    s32 i;
    s32 fd;
    s32 rows;
    s32 size;
    s32 left;
    s32 j;
    void* buf;
    u16* top;
    u16* bottom;

    for (i = 0; i < 9999; i++) {
        sprintf(name, "%sSONY%4.4ld.TGA", g_PcPathPrefix, i);
        if ((fd = PCopen(name, 0, 0)) == -1) {
            break;
        }
        while (PCclose(fd) != 0) {
        }
    }
    if (fd != -1) {
        return;
    }
    fd = PCcreat(name, 0);
    if (fd == -1) {
        return;
    }
    rows = 16;
    size = g_Screen.width * 32;
    buf = HeapAlloc(size);
    if (buf == NULL) {
        return;
    }
    WRITE_ALL(fd, s_TgaHeader, 18);
    switch (g_DrawBufferIndex & 1) {
    case 0:
        rect.x = 0;
        rect.y = 0;
        break;
    case 1:
        rect.x = 0;
        rect.y = 0x100;
        break;
    }
    left = g_Screen.height;
    rect.y += left - rows;
    rect.w = g_Screen.width;
    rect.h = rows;
    do {
        if (left < rows) {
            rows = left;
        }
        StoreImage(&rect, buf);
        DrawSync(0);
        top = buf;
        bottom = top + rect.w * (rect.h - 1);
        for (j = 0; j < rect.h; j += 2) {
            for (i = 0; i < rect.w; i++) {
                pixel[0] = SWAP_RB(*top);
                pixel[1] = SWAP_RB(*bottom);
                *top++ = pixel[1];
                *bottom++ = pixel[0];
            }
            bottom -= rect.w * 2;
        }
        WRITE_ALL(fd, (char*)buf, size);
        left -= rows;
        rect.y -= rows;
    } while (left > 0);
    while (PCclose(fd) != 0) {
    }
    HeapFree(buf);
}
