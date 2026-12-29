// SPDX-License-Identifier: AGPL-3.0-or-later
// The results module (HudPositionGet to ContinueScreenStep): see results.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "heap.h"
#include "hud.h"
#include "level.h"
#include "prim.h"
#include "sound.h"
#include "sprite.h"
#include "sprite_table.h"
#include "results.h"

// The slots of g_SpriteTable with the sheets of the two screens.
#define CONTINUE_SHEET 114
#define RESULTS_SHEET 115

// Frames of RESULTS_SHEET. The three texts have one per language.
enum {
    RESULTS_FRAME_CONTINUES = 0,
    RESULTS_FRAME_TORTURE = 5,
    RESULTS_FRAME_GEARS = 10,
    // A column with the figures 0 to 9 and 0 again.
    RESULTS_FRAME_DIGITS = 15,
    // The shading over a digit: the tens of the continues, and the others.
    RESULTS_FRAME_SHADE_LEFT = 16,
    RESULTS_FRAME_SHADE = 17,
    RESULTS_FRAME_TORTURE_PICTURE = 18,
    RESULTS_FRAME_GEARS_PICTURE = 19
};

// Frames of CONTINUE_SHEET, each followed by its glow. The three texts have a
// pair per language.
enum {
    CONTINUE_FRAME_GAME_OVER = 0,
    CONTINUE_FRAME_PRESS_X = 10,
    CONTINUE_FRAME_NO_CONTINUES = 20,
    // The figures 0 to 10.
    CONTINUE_FRAME_DIGITS = 30,
    CONTINUE_FRAME_HEAD = 52,
    CONTINUE_FRAME_TIMES = 54
};

#define RESULTS_DIGIT_SIZE 23

// Sounds of bank 0. The two loops are held through g_ResultsVoice.
enum {
    SOUND_RESULT = 0x2F,
    // For a count of 99, and when a continue is used.
    SOUND_CONTINUE = 0x30,
    SOUND_COUNT_LOOP = 0x31,
    SOUND_CONTINUE_LOOP = 0x33
};

// Steps of the results screen: four for each of its two counts.
enum {
    RESULTS_STEP_START = 0,
    RESULTS_STEP_GEARS = 1,
    RESULTS_STEP_TORTURE = 5,
    RESULTS_STEP_END = 9,
    RESULTS_STEP_LEAVING = 10
};

// Steps of one count (ResultsCountStep).
enum {
    COUNT_STEP_UP = 0,
    COUNT_STEP_HOLD = 1,
    COUNT_STEP_AWAY = 2,
    COUNT_STEP_PAUSE = 3
};

// Steps of the continue screen. CONTINUING is only a value of g_ResultsStep,
// for which ContinueDraw shows no text: the script is then at GAME_OVER, which
// waits and leaves for both.
enum {
    CONTINUE_STEP_START = 0,
    CONTINUE_STEP_ASK = 1,
    CONTINUE_STEP_GAME_OVER = 2,
    CONTINUE_STEP_CONTINUING = 3
};

// g_ResultsSkip: skip the running count, or all that is left.
enum { RESULTS_SKIP_NONE = 0, RESULTS_SKIP_COUNT = 1, RESULTS_SKIP_ALL = 2 };

// A count with this result, the most a counter shows, earns a continue.
#define RESULT_MAX 99

// Words of g_ScriptGlobals with the results: vars.resultGears,
// vars.resultTorture.
#define RESULT_WORD_GEARS 21
#define RESULT_WORD_TORTURE 22

// Frames that a step waits, and that a second of the countdown lasts.
#define RESULTS_WAIT 90
#define CONTINUE_WAIT 150
#define CONTINUE_WAIT_ASK 300
#define CONTINUE_SECOND 30

// Along the needle of the health dial, from empty to full.
static HudPosition s_HudHealthPositions[3] = {{35, 35}, {42, 48}, {54, 54}};

// The two screens share these. g_ResultsStep is the step the drawing shows, and
// g_ResultsTimer the frames left of it.
s32 g_ResultsStep;
s32 g_ResultsVoice;
s32 g_ResultsTimer;
s32 g_ResultsSkip;
s32 g_ContinuesDigits[3];
s32 g_ResultsDigits[3];

// Gives the position of a HUD element (HUD_POSITION_*, any other the panel)
// from the centre of the screen, as a SPRITE_SCREEN sprite takes it.
void HudPositionGet(s32 element, s32* outX, s32* outY) {
    s32 x;
    s32 y;

    switch (element) {
    case HUD_POSITION_ENERGY:
        x = 37;
        y = 9;
        break;
    case HUD_POSITION_GEARS:
        x = 55;
        y = 26;
        break;
    case HUD_POSITION_WEAPON:
        x = 35;
        y = 205;
        break;
    case HUD_POSITION_HEALTH:
        // The clamped counter lives in x: a local of its own swaps x and y.
        x = g_Hud.health;
        if (x > HUD_GAUGE_MAX) {
            x = HUD_GAUGE_MAX;
        }
        if (x < 0) {
            x = 0;
        }
        if (x >= 556) {
            x = s_HudHealthPositions[2].x;
            y = s_HudHealthPositions[2].y;
        } else if (x >= 223) {
            x = s_HudHealthPositions[1].x;
            y = s_HudHealthPositions[1].y;
        } else {
            x = s_HudHealthPositions[0].x;
            y = s_HudHealthPositions[0].y;
        }
        break;
    case HUD_POSITION_TOP_LEFT:
        x = 20;
        y = 20;
        break;
    case HUD_POSITION_TOP_RIGHT:
        x = 300;
        y = 20;
        break;
    case HUD_POSITION_PANEL:
    default:
        x = 64;
        y = 34;
        break;
    }
    *outX = x - g_Screen.centerX;
    *outY = y - g_Screen.centerY;
}

// Draws a counter of HudCounterUpdate as HudDigitsDraw does, larger: the units
// at (x, y) and the tens to their left. `buf` is where the first packet goes,
// the second below it; returns the bytes used.
s32 ResultsDigitsDraw(s32 x, s32 y, s32* digits, void* buf) {
    SpriteFrame* frame;
    HudQuad* prim;
    s16 u[4];
    s16 v[2];
    u32* ot;
    s32 i;

    if (g_SpriteTable[RESULTS_SHEET].sheet == NULL) {
        return 0;
    }
    //! @bug Off by one: a sheet of 15 frames has no frame 15. The sheet on the
    //! disc has 20.
    if (g_SpriteTable[RESULTS_SHEET].sheet->frameCount < RESULTS_FRAME_DIGITS) {
        return 0;
    }
    frame = &g_SpriteTable[RESULTS_SHEET].sheet->frames[RESULTS_FRAME_DIGITS];
    prim = buf;
    for (i = 0; i < 2; i++) {
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        u[0] = frame->u0;
        u[1] = frame->u1;
        v[0] = frame->v0 + digits[i + 1] * RESULTS_DIGIT_SIZE / 256;
        v[1] = frame->v0 + digits[i + 1] * RESULTS_DIGIT_SIZE / 256 +
               RESULTS_DIGIT_SIZE;
        prim->uv0 = u[0] | (v[0] << 8);
        prim->uv2 = u[0] | (v[1] << 8);
        prim->uv1 = u[1] | (v[0] << 8);
        prim->uv3 = u[1] | (v[1] << 8);
        prim->xy0 = x | (y << 16);
        prim->xy2 = x | ((y + RESULTS_DIGIT_SIZE) << 16);
        prim->xy1 = (x + RESULTS_DIGIT_SIZE) | (y << 16);
        prim->xy3 = (x + RESULTS_DIGIT_SIZE) | ((y + RESULTS_DIGIT_SIZE) << 16);
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            prim->rgbc.c.code = 0x3F;
        } else {
            prim->rgbc.c.code = 0x3D;
        }
        ot = g_CurOt;
        prim->tag = ot[2] | 0x0C000000;
        ot[2] = (u32)prim & 0xFFFFFF;
        x -= RESULTS_DIGIT_SIZE;
        prim--;
    }
    return sizeof(HudQuad) * 2;
}

// Draws the results screen for g_ResultsStep: the continues, the result being
// counted, its blinking text and its picture. In front come the packets linked
// first. Also EntityData.pauseDraw, which draws it while the game is paused.
void ResultsDraw(Entity* ent) {
    Sprite sprite;
    MATRIX m;
    u8* packets;
    u8* prim;
    s32 size = 50 * sizeof(POLY_FT4);

    packets = HeapAllocTop(size);
    prim = packets + size - sizeof(POLY_FT4);
    if (packets == NULL) {
        return;
    }
    sprite.scale = 0x100;
    sprite.flags = SPRITE_SCREEN;
    m.m[0][0] = 0x1000;
    m.m[1][1] = 0x1000;
    m.m[2][2] = 0x1000;
    sprite.color.c.r = 128;
    sprite.color.c.g = 128;
    sprite.color.c.b = 128;
    sprite.frame = 0;
    m.m[1][0] = 0;
    m.m[2][0] = 0;
    m.m[0][1] = 0;
    m.m[2][1] = 0;
    m.m[0][2] = 0;
    m.m[1][2] = 0;
    // HudWeaponDraw's position: replaced before anything is drawn.
    m.t[0] = 35 - g_Screen.centerX;
    m.t[1] = 205 - g_Screen.centerY;
    sprite.sheet = g_SpriteTable[RESULTS_SHEET].sheet;
    if (g_ResultsSkip == RESULTS_SKIP_NONE) {
        if (g_ResultsStep < RESULTS_STEP_TORTURE) {
            sprite.frame = RESULTS_FRAME_GEARS_PICTURE;
        } else {
            sprite.frame = RESULTS_FRAME_TORTURE_PICTURE;
        }
        if (g_ResultsStep < RESULTS_STEP_END) {
            m.t[0] = 187 - g_Screen.centerX;
            m.t[1] = 76 - g_Screen.centerY;
            prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
        }
    }
    sprite.frame = RESULTS_FRAME_SHADE;
    m.t[0] = 203 - g_Screen.centerX;
    m.t[1] = 191 - g_Screen.centerY;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    m.t[0] = 178 - g_Screen.centerX;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    m.t[0] = 76 - g_Screen.centerX;
    m.t[1] = 172 - g_Screen.centerY;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    sprite.frame = RESULTS_FRAME_SHADE_LEFT;
    m.t[0] = 51 - g_Screen.centerX;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    prim -= sizeof(HudQuad) - sizeof(POLY_FT4);
    prim -= ResultsDigitsDraw(64, 162, g_ContinuesDigits, prim);
    prim -= ResultsDigitsDraw(191, 181, g_ResultsDigits, prim);
    prim += sizeof(HudQuad) - sizeof(POLY_FT4);
    sprite.frame = g_ScriptGlobals.vars.language + RESULTS_FRAME_CONTINUES;
    m.t[0] = 114 - g_Screen.centerX;
    m.t[1] = 133 - g_Screen.centerY;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    if ((g_LogicFrameCount & 8) && g_ResultsStep < RESULTS_STEP_END &&
        g_ResultsSkip == RESULTS_SKIP_NONE) {
        if (g_ResultsStep < RESULTS_STEP_TORTURE) {
            sprite.frame = g_ScriptGlobals.vars.language + RESULTS_FRAME_GEARS;
        } else {
            sprite.frame =
                g_ScriptGlobals.vars.language + RESULTS_FRAME_TORTURE;
        }
        m.t[0] = 239 - g_Screen.centerX;
        m.t[1] = 139 - g_Screen.centerY;
        prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    }
    if (prim == packets + size - sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
}

// What every step but the first does: steps the counter of continues, draws,
// reads the pad (cross skips the running count, start all of them) and counts
// the timer down.
void ResultsUpdate(Entity* ent, EntityData* data) {
    HudCounterUpdate(g_ContinuesDigits, g_ScriptGlobals.vars.continues, 5);
    data->pauseDraw = ResultsDraw;
    ResultsDraw(ent);
    if (g_Pads[0].defaultButtons & PRESSED_CROSS) {
        g_ResultsSkip = RESULTS_SKIP_COUNT;
    }
    if (g_Pads[0].defaultButtons & PRESSED_START) {
        g_ResultsSkip = RESULTS_SKIP_ALL;
    }
    if (g_ResultsTimer != 0) {
        g_ResultsTimer--;
    }
}

// A step (COUNT_STEP_*) of the count of the result in words[word]: counts up to
// it, holds it, counts it away and pauses. Returns 1 when the step is over.
// RESULT_MAX earns a continue, skipped or not, and rolls on to 100 instead of
// back to 0.
s32 ResultsCountStep(s32 step, Entity* ent, EntityData* data, s32 word) {
    switch (step) {
    case COUNT_STEP_UP:
        if (g_ResultsSkip == RESULTS_SKIP_COUNT) {
            g_ResultsSkip = RESULTS_SKIP_NONE;
        }
        ResultsUpdate(ent, data);
        HudCounterUpdate(g_ResultsDigits, g_ScriptGlobals.words[word], 7);
        if (g_ResultsSkip != RESULTS_SKIP_NONE ||
            g_ResultsDigits[0] >= (g_ScriptGlobals.words[word] << 8)) {
            g_ResultsDigits[0] = g_ScriptGlobals.words[word] << 8;
            if (g_ResultsSkip != RESULTS_SKIP_NONE) {
                g_ResultsDigits[0] = 0;
            }
            g_ResultsTimer = RESULTS_WAIT;
            if (g_ScriptGlobals.words[word] == RESULT_MAX) {
                g_ScriptGlobals.vars.continues++;
            }
            return 1;
        }
        SfxVoiceUpdate(g_ResultsVoice, SOUND_COUNT_LOOP, SFX_VOLUME_FULL,
                       SFX_PAN_CENTER, SFX_PITCH_NORMAL);
        return 0;
    case COUNT_STEP_HOLD:
        ResultsUpdate(ent, data);
        if (g_ResultsTimer == RESULTS_WAIT - 30) {
            SfxPlayVoice(g_ScriptGlobals.words[word] < RESULT_MAX
                             ? SOUND_RESULT
                             : SOUND_CONTINUE,
                         SFX_VOLUME_FULL, SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        if (g_ResultsTimer <= 0 && g_ScriptGlobals.words[word] != 0 &&
            g_ScriptGlobals.words[word] < RESULT_MAX) {
            g_ResultsVoice = SfxPlayVoice(SOUND_COUNT_LOOP, SFX_VOLUME_FULL,
                                          SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        if (g_ResultsSkip == RESULTS_SKIP_NONE && g_ResultsTimer > 0) {
            break;
        }
        return 1;
    case COUNT_STEP_AWAY:
        ResultsUpdate(ent, data);
        if (g_ScriptGlobals.words[word] == RESULT_MAX) {
            HudCounterUpdate(g_ResultsDigits, 100, -5);
        } else {
            SfxVoiceUpdate(g_ResultsVoice, SOUND_COUNT_LOOP, SFX_VOLUME_FULL,
                           SFX_PAN_CENTER, SFX_PITCH_NORMAL);
            HudCounterUpdate(g_ResultsDigits, 0, 9);
        }
        if (g_ResultsSkip != RESULTS_SKIP_NONE || g_ResultsDigits[0] == 0 ||
            g_ResultsDigits[0] == (100 << 8)) {
            g_ResultsDigits[0] = 0;
            g_ResultsTimer = RESULTS_WAIT;
            return 1;
        }
        return 0;
    case COUNT_STEP_PAUSE:
        ResultsUpdate(ent, data);
        if (g_ResultsSkip != RESULTS_SKIP_NONE || g_ResultsTimer <= 0) {
            g_ResultsTimer = RESULTS_WAIT;
            return 1;
        }
        return 0;
    }
    return 0;
}

// Runs a step (RESULTS_STEP_*) of the results screen: gears, then torture
// percentage, then back to the main menu. Returns 1 when it is over; the last
// one never is, and draws until the level ends.
s32 ResultsScreenStep(s32 step, Entity* ent, EntityData* data) {
    s32 result;

    g_ResultsStep = step;
    switch (step) {
    case RESULTS_STEP_START:
        g_ResultsSkip = RESULTS_SKIP_NONE;
        g_ContinuesDigits[0] = g_ScriptGlobals.vars.continues << 8;
        if (g_ScriptGlobals.vars.resultGears != 0) {
            g_ResultsVoice = SfxPlayVoice(SOUND_COUNT_LOOP, SFX_VOLUME_FULL,
                                          SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        return 1;
    case RESULTS_STEP_GEARS + COUNT_STEP_UP:
    case RESULTS_STEP_GEARS + COUNT_STEP_HOLD:
    case RESULTS_STEP_GEARS + COUNT_STEP_AWAY:
    case RESULTS_STEP_GEARS + COUNT_STEP_PAUSE:
        result = ResultsCountStep(
            step - RESULTS_STEP_GEARS, ent, data, RESULT_WORD_GEARS);
        if (result == 1 && step == RESULTS_STEP_GEARS + COUNT_STEP_PAUSE &&
            g_ScriptGlobals.vars.resultTorture != 0) {
            g_ResultsVoice = SfxPlayVoice(SOUND_COUNT_LOOP, SFX_VOLUME_FULL,
                                          SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        }
        return result;
    case RESULTS_STEP_TORTURE + COUNT_STEP_UP:
    case RESULTS_STEP_TORTURE + COUNT_STEP_HOLD:
    case RESULTS_STEP_TORTURE + COUNT_STEP_AWAY:
    case RESULTS_STEP_TORTURE + COUNT_STEP_PAUSE:
        return ResultsCountStep(
            step - RESULTS_STEP_TORTURE, ent, data, RESULT_WORD_TORTURE);
    case RESULTS_STEP_END:
        ResultsUpdate(ent, data);
        //! @bug HudCounterUpdate stops at 99: with more continues than that the
        //! counter never gets there, and the screen never ends.
        if (g_ResultsTimer > 0 ||
            g_ContinuesDigits[0] != g_ScriptGlobals.vars.continues << 8) {
            return 0;
        }
        g_ScriptGlobals.vars.levelEnd = 1;
        g_ScriptGlobals.vars.nextLevel = LEVEL_MAIN_MENU;
        return 1;
    case RESULTS_STEP_LEAVING:
        ResultsUpdate(ent, data);
        break;
    }
    return 0;
}

// Draws a frame of sheet `slot` at (x, y), in pixels from the top left. The
// packet goes right below `buf`; returns its address, or `buf` if there is
// none.
void* ContinueSpriteDraw(s32 x, s32 y, s32 slot, s32 frameIndex, void* buf) {
    SpritePrim* prim = buf;
    SpriteSheet* sheet;
    SpriteFrame* frame;
    u32* ot;

    sheet = g_SpriteTable[slot].sheet;
    if (sheet == NULL) {
        return prim;
    }
    if (frameIndex >= sheet->frameCount) {
        return prim;
    }
    frame = &sheet->frames[frameIndex];
    prim--;
    prim->sprt.x0 = frame->x0 + x;
    prim->sprt.y0 = frame->y0 + y;
    prim->sprt.w = frame->x1 - frame->x0;
    prim->sprt.h = frame->y1 - frame->y0;
    copyUV0Clut(&prim->sprt, frame);
    if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
        setRGBC0(&prim->sprt, 0x67808080);
    } else {
        setRGBC0(&prim->sprt, 0x65808080);
    }
    addPrimLen(g_CurOt + 1, &prim->sprt, 4);
    setlen(&prim->tpage, 1);
    // The ROM reads the OT between the two DR_TPAGE stores.
    ot = g_CurOt;
    prim->tpage.code[0] = _get_mode(1, 1, frame->tpage);
    prim->tpage.tag = ot[1] | (prim->tpage.tag & 0xFF000000);
    ot[1] = (u32)&prim->tpage & 0xFFFFFF;
    return prim;
}

// Draws a digit of the continues left and its glow. Written out in the caller
// instead of inlined, GCC swaps the tens and digit registers.
static inline void* ContinueDigitDraw(s32 x, s32 digit, void* p) {
    p = ContinueSpriteDraw(
        x, 215, CONTINUE_SHEET, digit * 2 + CONTINUE_FRAME_DIGITS, p);
    return ContinueSpriteDraw(
        x, 215, CONTINUE_SHEET, digit * 2 + CONTINUE_FRAME_DIGITS + 1, p);
}

// Draws the continue screen for g_ResultsStep: a text, with the seconds left if
// there is a continue to use, and at the bottom the head, the times sign and
// the continues left. Also EntityData.pauseDraw.
void ContinueDraw(Entity* ent) {
    u8* packets;
    void* prim;
    s32 count;
    s32 tens;

    packets = HeapAllocTop(50 * sizeof(POLY_FT4));
    if (packets == NULL) {
        return;
    }
    prim = packets + 50 * sizeof(POLY_FT4);
    switch (g_ResultsStep) {
    case CONTINUE_STEP_ASK:
        if (g_ScriptGlobals.vars.continues == 0) {
            prim = ContinueSpriteDraw(
                227, 65, CONTINUE_SHEET,
                (g_ScriptGlobals.vars.language +
                 CONTINUE_FRAME_NO_CONTINUES / 2) *
                    2,
                prim);
            prim = ContinueSpriteDraw(
                227, 65, CONTINUE_SHEET,
                (g_ScriptGlobals.vars.language +
                 CONTINUE_FRAME_NO_CONTINUES / 2) *
                        2 +
                    1,
                prim);
        } else {
            prim = ContinueSpriteDraw(
                229, 63, CONTINUE_SHEET,
                (g_ScriptGlobals.vars.language + CONTINUE_FRAME_PRESS_X / 2) *
                    2,
                prim);
            prim = ContinueSpriteDraw(
                229, 63, CONTINUE_SHEET,
                (g_ScriptGlobals.vars.language + CONTINUE_FRAME_PRESS_X / 2) *
                        2 +
                    1,
                prim);
            prim = ContinueSpriteDraw(
                224, 101, CONTINUE_SHEET,
                g_ResultsTimer / CONTINUE_SECOND * 2 + CONTINUE_FRAME_DIGITS,
                prim);
            prim = ContinueSpriteDraw(
                224, 101, CONTINUE_SHEET,
                g_ResultsTimer / CONTINUE_SECOND * 2 + CONTINUE_FRAME_DIGITS +
                    1,
                prim);
        }
        break;
    case CONTINUE_STEP_GAME_OVER:
        prim = ContinueSpriteDraw(
            225, 60, CONTINUE_SHEET,
            g_ScriptGlobals.vars.language * 2 + CONTINUE_FRAME_GAME_OVER, prim);
        prim = ContinueSpriteDraw(
            225, 60, CONTINUE_SHEET,
            g_ScriptGlobals.vars.language * 2 + CONTINUE_FRAME_GAME_OVER + 1,
            prim);
        break;
    }
    prim =
        ContinueSpriteDraw(46, 214, CONTINUE_SHEET, CONTINUE_FRAME_HEAD, prim);
    prim = ContinueSpriteDraw(
        46, 214, CONTINUE_SHEET, CONTINUE_FRAME_HEAD + 1, prim);
    prim =
        ContinueSpriteDraw(84, 216, CONTINUE_SHEET, CONTINUE_FRAME_TIMES, prim);
    prim = ContinueSpriteDraw(
        84, 216, CONTINUE_SHEET, CONTINUE_FRAME_TIMES + 1, prim);
    count = g_ScriptGlobals.vars.continues;
    if (count < 0) {
        count = 0;
    }
    if (count >= 100) {
        count = 99;
    }
    if (count >= 10) {
        tens = count / 10;
        prim = ContinueDigitDraw(110, tens, prim);
        prim = ContinueDigitDraw(125, count - tens * 10, prim);
    } else {
        prim = ContinueDigitDraw(110, count, prim);
    }
    if (prim == packets + 50 * sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
}

// Runs a step (CONTINUE_STEP_*) of the continue screen; returns 1 when it is
// over, which the last one never is. Using a continue takes 1 off vars.stage
// too, which GameMain left at 0: the main menu finds STAGE_NONE, no stage won.
// Not using one also locks the stages again.
s32 ContinueScreenStep(s32 step, Entity* ent, EntityData* data) {
    switch (step) {
    case CONTINUE_STEP_START:
        g_ResultsVoice = SfxPlayVoice(SOUND_CONTINUE_LOOP, SFX_VOLUME_FULL,
                                      SFX_PAN_CENTER, SFX_NOT_POSITIONAL);
        g_ResultsSkip = RESULTS_SKIP_NONE;
        g_ResultsStep = CONTINUE_STEP_START;
        g_ResultsTimer = CONTINUE_WAIT;
        if (g_ScriptGlobals.vars.continues > 0) {
            g_ResultsTimer = CONTINUE_WAIT_ASK;
        }
        return 1;
    case CONTINUE_STEP_ASK:
        SfxVoiceUpdate(g_ResultsVoice, SOUND_CONTINUE_LOOP, SFX_VOLUME_FULL,
                       SFX_PAN_CENTER, SFX_PITCH_NORMAL);
        g_ResultsStep = CONTINUE_STEP_ASK;
        data->pauseDraw = ContinueDraw;
        ContinueDraw(ent);
        if (g_ResultsTimer != 0) {
            g_ResultsTimer--;
        }
        if (g_ScriptGlobals.vars.continues > 0) {
            if (g_Pads[0].defaultButtons & (PRESSED_START | PRESSED_CROSS)) {
                SfxPlayVoice(SOUND_CONTINUE, SFX_VOLUME_FULL, SFX_PAN_CENTER,
                             SFX_NOT_POSITIONAL);
                g_ResultsTimer = CONTINUE_WAIT;
                g_ResultsStep = CONTINUE_STEP_CONTINUING;
                g_ScriptGlobals.vars.stage--;
                g_ScriptGlobals.vars.continues--;
                return 1;
            }
        } else if (g_Pads[0].defaultButtons & (PRESSED_START | PRESSED_CROSS)) {
            g_ResultsSkip = RESULTS_SKIP_COUNT;
        }
        if (g_ResultsSkip != RESULTS_SKIP_NONE || g_ResultsTimer <= 0) {
            g_ScriptGlobals.vars.stage = STAGE_NONE;
            g_ScriptGlobals.vars.continues = 0;
            g_ScriptGlobals.vars.stagesUnlocked = 1;
            g_ResultsTimer = CONTINUE_WAIT;
            g_ResultsStep = CONTINUE_STEP_GAME_OVER;
            return 1;
        }
        return 0;
    case CONTINUE_STEP_GAME_OVER:
        data->pauseDraw = ContinueDraw;
        ContinueDraw(ent);
        if (g_ResultsTimer != 0) {
            g_ResultsTimer--;
        }
        if (g_Pads[0].defaultButtons & (PRESSED_START | PRESSED_CROSS)) {
            g_ResultsSkip = RESULTS_SKIP_COUNT;
        }
        if (g_ResultsSkip != RESULTS_SKIP_NONE || g_ResultsTimer <= 0) {
            g_ScriptGlobals.vars.levelEnd = 1;
            g_ScriptGlobals.vars.nextLevel = LEVEL_MAIN_MENU;
        } else {
            SfxVoiceUpdate(g_ResultsVoice, SOUND_CONTINUE_LOOP, SFX_VOLUME_FULL,
                           SFX_PAN_CENTER, SFX_PITCH_NORMAL);
        }
        return 0;
    }
    return 0;
}
