// SPDX-License-Identifier: AGPL-3.0-or-later
// The hud module (HudStatsReset to HudStatsUpdate): see hud.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"
#include "frame.h"
#include "heap.h"
#include "script_native.h"
#include "sprite.h"
#include "sprite_table.h"
#include "hud.h"
#include "results.h"

// The slots of g_SpriteTable with the HUD's sheets, and their frames.
enum {
    // Wex's portrait with its dial, and the glare on the dial.
    HUD_SHEET_PLAYER = 98,
    // The same for the enemy or boss of the level; two bosses have only the
    // dial.
    HUD_SHEET_ENEMY = 99,
    // Shadow, panel, glare on the digits, strip of the weapon icons.
    HUD_SHEET_WEAPON = 102,
    // The panel with both dials, its shadow, the hub of the needles.
    HUD_SHEET_PANEL = 150,
    HUD_SHEET_GLARE_LEFT = 151,
    // The glare on the right dial, and the cracks the red beam puts on it.
    HUD_SHEET_GLARE_RIGHT = 152,
    // Dark, lit.
    HUD_SHEET_HEART = 153,
    HUD_SHEET_NEEDLE = 154,
    // A column with the figures 0 to 9 and 0 again.
    HUD_SHEET_DIGITS = 155,
    // Off, blue, green, red.
    HUD_SHEET_LAMP = 156
};

#define HUD_ICON_WIDTH 22
#define HUD_ICON_HEIGHT 16
#define HUD_DIGIT_WIDTH 6
#define HUD_DIGIT_HEIGHT 8

// Below this, a third of a full gauge, the heart and the lamp blink, dark for
// longer the lower it is; under 111 (heart) and 42 (lamp) they stay dark.
#define HUD_LOW 334

#define HUD_MATRIX_IDENTITY(mat)                                               \
    {                                                                          \
        (mat).m[0][0] = 0x1000;                                                \
        (mat).m[1][0] = 0;                                                     \
        (mat).m[2][0] = 0;                                                     \
        (mat).m[0][1] = 0;                                                     \
        (mat).m[1][1] = 0x1000;                                                \
        (mat).m[2][1] = 0;                                                     \
        (mat).m[0][2] = 0;                                                     \
        (mat).m[1][2] = 0;                                                     \
        (mat).m[2][2] = 0x1000;                                                \
    }

// Rotation about z by `angle` at half scale, for the needle. HudStatsDraw
// reads the table through a pointer, the two gauge panels by index: each form
// changes the code of the other.
#define HUD_MATRIX_NEEDLE(mat, angle)                                          \
    {                                                                          \
        s32* sc = &g_SinCosTable[(angle) & 0xFFF];                             \
                                                                               \
        (mat).m[0][0] = (*sc << 16) >> 17;                                     \
        (mat).m[1][0] = *sc >> 17;                                             \
        (mat).m[2][0] = 0;                                                     \
        (mat).m[0][1] = -(*sc >> 16) >> 1;                                     \
        (mat).m[1][1] = (*sc << 16) >> 17;                                     \
        (mat).m[2][1] = 0;                                                     \
        (mat).m[0][2] = 0;                                                     \
        (mat).m[1][2] = 0;                                                     \
        (mat).m[2][2] = 0x1000;                                                \
    }

#define HUD_MATRIX_NEEDLE_INDEXED(mat, angle)                                  \
    {                                                                          \
        (mat).m[0][0] = (g_SinCosTable[(angle) & 0xFFF] << 16) >> 17;          \
        (mat).m[1][0] = g_SinCosTable[(angle) & 0xFFF] >> 17;                  \
        (mat).m[2][0] = 0;                                                     \
        (mat).m[0][1] = -SINE((angle) & 0xFFF) >> 1;                           \
        (mat).m[1][1] = (g_SinCosTable[(angle) & 0xFFF] << 16) >> 17;          \
        (mat).m[2][1] = 0;                                                     \
        (mat).m[0][2] = 0;                                                     \
        (mat).m[1][2] = 0;                                                     \
        (mat).m[2][2] = 0x1000;                                                \
    }

// The fastest a needle moves, per frame (24.8).
#define HUD_NEEDLE_SPEED_MAX (30 << 8)

// The angle of the needle at 0, on the left dial and on the right one, where it
// turns the other way.
#define HUD_NEEDLE_LEFT_ZERO (-0x2E3)
#define HUD_NEEDLE_RIGHT_ZERO 0x6E3

// A needle turns 40 degrees between 0 and `full`.
#define HUD_NEEDLE_TURN(value, full) ((value) * (40 * 4096) / ((full) * 360))

#define HUD_SPRITE_GRAY(sprite, level)                                         \
    {                                                                          \
        (sprite).color.c.r = (level);                                          \
        (sprite).color.c.g = (level);                                          \
        (sprite).color.c.b = (level);                                          \
    }

// A brightness that goes from 128 to 192 and back every 16 frames.
#define HUD_PULSE(level)                                                       \
    {                                                                          \
        (level) = g_LogicFrameCount & 0xF;                                     \
        if ((level) >= 8) {                                                    \
            (level) = 16 - (level);                                            \
        }                                                                      \
        (level) <<= 3;                                                         \
        (level) += 128;                                                        \
    }

s32 g_HudEnemyGaugeSlide;
Hud g_Hud;

void HudStatsReset(void) {
    memset(&g_Hud, 0, sizeof(g_Hud));
    memset(g_ContinuesDigits, 0, sizeof(g_ContinuesDigits));
    memset(g_ResultsDigits, 0, sizeof(g_ResultsDigits));
    g_Hud.energyGauge.phase = 11;
    g_ScriptGlobals.vars.rigEnergy = RIG_ENERGY_START;
    g_ScriptGlobals.vars.rigEnergyMax = RIG_ENERGY_START;
    g_HudEnemyGaugeSlide = 0;
}

s32 RigEnergyAdd(s32 delta) {
    g_ScriptGlobals.vars.rigEnergy += delta;
    if (g_ScriptGlobals.vars.rigEnergy < 0) {
        g_ScriptGlobals.vars.rigEnergy = 0;
    } else if (
        g_ScriptGlobals.vars.rigEnergy > g_ScriptGlobals.vars.rigEnergyMax) {
        g_ScriptGlobals.vars.rigEnergy = g_ScriptGlobals.vars.rigEnergyMax;
    }
    return g_ScriptGlobals.vars.rigEnergy;
}

// Returns the energy, not its maximum; no caller uses it.
s32 RigEnergyMaxAdd(s32 delta) {
    g_ScriptGlobals.vars.rigEnergyMax += delta;
    if (g_ScriptGlobals.vars.rigEnergyMax < RIG_ENERGY_START) {
        g_ScriptGlobals.vars.rigEnergyMax = RIG_ENERGY_START;
    } else if (g_ScriptGlobals.vars.rigEnergyMax >= RIG_ENERGY_LIMIT) {
        g_ScriptGlobals.vars.rigEnergyMax = RIG_ENERGY_LIMIT;
        g_ScriptGlobals.vars.rigRedBeam = 1;
    }
    if (g_ScriptGlobals.vars.rigEnergy > g_ScriptGlobals.vars.rigEnergyMax) {
        g_ScriptGlobals.vars.rigEnergy = g_ScriptGlobals.vars.rigEnergyMax;
    }
    return g_ScriptGlobals.vars.rigEnergy;
}

// Draws the two digits of a counter (HudCounterUpdate) with the units at (x, y)
// and the tens to their left, each a window on the column of figures. `buf` is
// where the first packet goes, the second below it; returns the bytes used.
s32 HudDigitsDraw(s32 x, s32 y, s32* digits, void* buf) {
    SpriteFrame* frame;
    HudQuad* prim;
    s16 u[4];
    s16 v[2];
    u32* ot;
    s32 i;

    if (g_SpriteTable[HUD_SHEET_DIGITS].sheet == NULL) {
        return 0;
    }
    frame = g_SpriteTable[HUD_SHEET_DIGITS].sheet->frames;
    prim = buf;
    for (i = 0; i < 2; i++) {
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        prim->rgbc.word = 0xA0A0A0;
        prim->rgb1 = 0xA0A0A0;
        prim->rgb2 = 0x303030;
        prim->rgb3 = 0x303030;
        u[0] = frame->u0;
        u[1] = frame->u1;
        v[0] = frame->v0 + (digits[i + 1] >> 5);
        v[1] = frame->v0 + (digits[i + 1] >> 5) + HUD_DIGIT_HEIGHT;
        prim->uv0 = u[0] | (v[0] << 8);
        prim->uv2 = u[0] | (v[1] << 8);
        prim->uv1 = u[1] | (v[0] << 8);
        prim->uv3 = u[1] | (v[1] << 8);
        prim->xy0 = x | (y << 16);
        prim->xy2 = x | ((y + HUD_DIGIT_HEIGHT) << 16);
        prim->xy1 = (x + HUD_DIGIT_WIDTH) | (y << 16);
        prim->xy3 = (x + HUD_DIGIT_WIDTH) | ((y + HUD_DIGIT_HEIGHT) << 16);
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            prim->rgbc.c.code = 0x3E;
        } else {
            prim->rgbc.c.code = 0x3C;
        }
        ot = g_CurOt;
        prim->tag = ot[2] | 0x0C000000;
        ot[2] = (u32)prim & 0xFFFFFF;
        x -= HUD_DIGIT_WIDTH + 1;
        prim--;
    }
    return sizeof(HudQuad) * 2;
}

// Draws a window on the strip of weapon icons at (x, y), `scroll` (24.8) rows
// down.
void HudWeaponIconDraw(s32 x, s32 y, s32 scroll, void* buf) {
    HudQuad* prim = buf;
    SpriteSheet* sheet;
    SpriteFrame* frame;
    s16 u[4];
    s16 v[2];
    u32* ot;

    sheet = g_SpriteTable[HUD_SHEET_WEAPON].sheet;
    if ((sheet == NULL) || (sheet->frameCount < 4)) {
        return;
    }
    frame = &sheet->frames[3];
    prim->tpage = frame->tpage;
    prim->clut = frame->clut;
    prim->rgbc.word = 0x808080;
    prim->rgb1 = 0x808080;
    prim->rgb2 = 0x606060;
    prim->rgb3 = 0x606060;
    u[0] = frame->u0;
    u[1] = frame->u1;
    v[0] = frame->v0 + (scroll >> 8);
    v[1] = frame->v0 + (scroll >> 8) + HUD_ICON_HEIGHT;
    prim->uv0 = u[0] | (v[0] << 8);
    prim->uv2 = u[0] | (v[1] << 8);
    prim->uv1 = u[1] | (v[0] << 8);
    prim->uv3 = u[1] | (v[1] << 8);
    prim->xy0 = x | (y << 16);
    prim->xy2 = x | ((y + HUD_ICON_HEIGHT) << 16);
    prim->xy1 = (x + HUD_ICON_WIDTH) | (y << 16);
    prim->xy3 = (x + HUD_ICON_WIDTH) | ((y + HUD_ICON_HEIGHT) << 16);
    if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
        prim->rgbc.c.code = 0x3E;
    } else {
        prim->rgbc.c.code = 0x3C;
    }
    ot = g_CurOt;
    prim->tag = ot[2] | 0x0C000000;
    ot[2] = (u32)prim & 0xFFFFFF;
}

// Draws the panel at the top left: the lives, the needle and heart of the
// health, the needle and lamp of the Rig's energy, and the gears. The packets
// go back from the end of the block, each behind the one before.
void HudStatsDraw(void) {
    Sprite sprite;
    MATRIX m;
    MATRIX camera;
    MATRIX* savedCamera;
    u8* packets;
    u8* prim;
    s32 angle;
    s32 size = 50 * sizeof(POLY_FT4);
    Hud* hud;
    s32 level;

    if (g_PlayerData == NULL) {
        return;
    }
    packets = HeapAllocTop(size);
    prim = packets + size - sizeof(HudQuad);
    if (packets == NULL) {
        return;
    }
    hud = &g_Hud;
    savedCamera = g_CameraMatrix;
    g_CameraMatrix = &camera;
    camera = *savedCamera;
    prim -= HudDigitsDraw(103, 31, hud->gearsDigits, prim);
    prim -= HudDigitsDraw(25, 31, hud->livesDigits, prim);
    prim += sizeof(HudQuad) - sizeof(POLY_FT4);

    sprite.scale = 0x100;
    sprite.flags = SPRITE_SCREEN;
    sprite.frame = 0;
    HUD_MATRIX_IDENTITY(m);
    m.t[2] = 1;
    HUD_SPRITE_GRAY(sprite, 128);
    sprite.frame = 2;
    m.t[0] = 64 - g_Screen.centerX;
    m.t[1] = 34 - g_Screen.centerY;
    sprite.sheet = g_SpriteTable[HUD_SHEET_PANEL].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    HUD_SPRITE_GRAY(sprite, 48);
    sprite.frame = 0;
    sprite.sheet = g_SpriteTable[HUD_SHEET_GLARE_LEFT].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    if (g_ScriptGlobals.vars.rigRedBeam) {
        sprite.frame = 1;
        sprite.sheet = g_SpriteTable[HUD_SHEET_GLARE_RIGHT].sheet;
        prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    }
    sprite.frame = 0;
    sprite.sheet = g_SpriteTable[HUD_SHEET_GLARE_RIGHT].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    HUD_SPRITE_GRAY(sprite, 128);
    m.t[1] = 34 - g_Screen.centerY;
    angle = HUD_NEEDLE_TURN(hud->healthGauge.value, HUD_GAUGE_MAX) +
            HUD_NEEDLE_LEFT_ZERO;
    HUD_MATRIX_NEEDLE(m, angle);
    sprite.sheet = g_SpriteTable[HUD_SHEET_NEEDLE].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    m.t[1] = 34 - g_Screen.centerY;
    angle = HUD_NEEDLE_RIGHT_ZERO -
            HUD_NEEDLE_TURN(hud->energyGauge.value, RIG_ENERGY_LIMIT);
    HUD_MATRIX_NEEDLE(m, angle);
    sprite.sheet = g_SpriteTable[HUD_SHEET_NEEDLE].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    m.t[2] = 1;
    HUD_MATRIX_IDENTITY(m);
    m.t[0] = 64 - g_Screen.centerX;
    m.t[1] = 34 - g_Screen.centerY;
    if ((hud->health < HUD_LOW) &&
        !((g_LogicFrameCount >> 1) & (hud->health / 111))) {
        sprite.frame = 0;
    } else {
        HUD_PULSE(level);
        HUD_SPRITE_GRAY(sprite, level);
        sprite.frame = 1;
    }
    sprite.sheet = g_SpriteTable[HUD_SHEET_HEART].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    sprite.frame = 1;
    if (g_ScriptGlobals.vars.rigRedBeam) {
        sprite.frame = 3;
    }
    if (g_ScriptGlobals.vars.rigSwinging) {
        sprite.frame = 2;
    }
    if ((hud->energy < HUD_LOW) &&
        (g_LogicFrameCount % 8 >= hud->energy / 42)) {
        HUD_SPRITE_GRAY(sprite, 128);
        sprite.frame = 0;
    } else {
        HUD_PULSE(level);
        HUD_SPRITE_GRAY(sprite, level);
    }
    sprite.sheet = g_SpriteTable[HUD_SHEET_LAMP].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    HUD_SPRITE_GRAY(sprite, 128);
    sprite.frame = 0;
    sprite.sheet = g_SpriteTable[HUD_SHEET_PANEL].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    sprite.frame = 1;
    sprite.sheet = g_SpriteTable[HUD_SHEET_PANEL].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    g_CameraMatrix = savedCamera;
    if (prim == packets + size - sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
}

// Draws the panel at the bottom left, the selected weapon's icon and ammo,
// while it has any. WEAPON_POKKIT is shown without ammo too.
void HudWeaponDraw(void) {
    Sprite sprite;
    MATRIX m;
    MATRIX camera;
    MATRIX* savedCamera;
    u8* packets;
    u8* prim;
    Hud* hud;
    s32 size = 50 * sizeof(POLY_FT4);

    if (g_PlayerData == NULL) {
        return;
    }
    packets = HeapAllocTop(size);
    prim = packets + size - sizeof(POLY_FT4);
    if (packets == NULL) {
        return;
    }
    savedCamera = g_CameraMatrix;
    g_CameraMatrix = &camera;
    camera = *savedCamera;
    sprite.scale = 0x100;
    sprite.flags = SPRITE_SCREEN;
    sprite.frame = 0;
    HUD_MATRIX_IDENTITY(m);
    m.t[0] = 35 - g_Screen.centerX;
    m.t[1] = 205 - g_Screen.centerY;
    hud = &g_Hud;
    if (g_ScriptGlobals.words[g_Weapons[g_ScriptGlobals.vars.weapon].ammoVar] ||
        (g_ScriptGlobals.vars.weapon == WEAPON_POKKIT)) {
        prim = packets + size - sizeof(HudQuad);
        prim -= HudDigitsDraw(35, 215, hud->ammoDigits, prim);
        prim += sizeof(HudQuad) - sizeof(POLY_FT4);
        HUD_SPRITE_GRAY(sprite, 64);
        sprite.frame = 2;
        sprite.sheet = g_SpriteTable[HUD_SHEET_WEAPON].sheet;
        prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
        prim -= sizeof(HudQuad) - sizeof(POLY_FT4);
        HUD_SPRITE_GRAY(sprite, 128);
        HudWeaponIconDraw(24, 194, hud->iconScroll, prim);
        prim -= sizeof(POLY_FT4);
        sprite.frame = 1;
        sprite.sheet = g_SpriteTable[HUD_SHEET_WEAPON].sheet;
        prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
        sprite.frame = 0;
        sprite.sheet = g_SpriteTable[HUD_SHEET_WEAPON].sheet;
        prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);
    }
    g_CameraMatrix = savedCamera;
    if (prim == packets + size - sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
}

// Draws the panel of the enemy or boss on the right: portrait `icon` (always
// 0), `gauge` and, unless it is NULL, the counter `digits`. `mode` is
// HUD_PANEL_*; with `pulse` 1 the portrait pulses.
void HudEnemyGaugeDraw(
    s32 icon, s32 mode, s32* digits, HudGauge* gauge, s32 pulse) {
    Sprite sprite;
    MATRIX m;
    MATRIX camera;
    MATRIX* savedCamera;
    s32 atTop;
    s32 digitsX;
    u8* packets;
    u8* prim;
    s32 angle;
    s32 level;
    s32 size;

    if (g_PlayerData == NULL) {
        return;
    }
    atTop = 1;
    if (mode & HUD_PANEL_TOP) {
        mode &= ~HUD_PANEL_TOP;
    } else {
        atTop = 0;
    }
    digitsX = 2;
    if (mode & HUD_PANEL_DIGITS_RIGHT) {
        mode &= ~HUD_PANEL_DIGITS_RIGHT;
    } else {
        digitsX = 0;
    }
    // Set here, not at the declaration: there it takes `savedCamera`'s
    // register.
    size = 40 * sizeof(POLY_FT4);
    packets = HeapAllocTop(size);
    if (packets == NULL) {
        return;
    }
    savedCamera = g_CameraMatrix;
    g_CameraMatrix = &camera;
    camera = *savedCamera;
    prim = packets + size - sizeof(POLY_FT4);
    switch (mode) {
    case HUD_PANEL_IN:
        if (g_HudEnemyGaugeSlide > 0) {
            g_HudEnemyGaugeSlide -= 10;
        }
        break;
    case HUD_PANEL_OUT:
        if (g_HudEnemyGaugeSlide < 100) {
            g_HudEnemyGaugeSlide += 10;
        }
        break;
    default:
        g_HudEnemyGaugeSlide = 100;
        break;
    }
    if (digits != NULL) {
        prim -= sizeof(HudQuad) - sizeof(POLY_FT4);
        prim -= HudDigitsDraw(
            g_HudEnemyGaugeSlide + 258 + digitsX, 94, digits, prim);
        prim += sizeof(HudQuad) - sizeof(POLY_FT4);
    }

    sprite.scale = 0x100;
    sprite.flags = SPRITE_SCREEN;
    sprite.frame = 0;
    HUD_MATRIX_IDENTITY(m);
    m.t[2] = 1;
    m.t[0] = 268 + g_HudEnemyGaugeSlide - g_Screen.centerX;
    m.t[1] = 63 - g_Screen.centerY;
    if (atTop == 1) {
        m.t[0] -= 2;
        m.t[1] -= 53;
    }
    HUD_SPRITE_GRAY(sprite, 48);
    sprite.frame = 1;
    sprite.sheet = g_SpriteTable[HUD_SHEET_ENEMY].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    angle =
        HUD_NEEDLE_RIGHT_ZERO - HUD_NEEDLE_TURN(gauge->value, HUD_GAUGE_MAX);
    m.t[0] = 277 + g_HudEnemyGaugeSlide - g_Screen.centerX;
    m.t[1] = 88 - g_Screen.centerY;
    if (atTop == 1) {
        m.t[0] -= 1;
        m.t[1] -= 53;
    }
    HUD_MATRIX_NEEDLE_INDEXED(m, angle);
    HUD_SPRITE_GRAY(sprite, 128);
    sprite.frame = 0;
    sprite.sheet = g_SpriteTable[HUD_SHEET_NEEDLE].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    m.t[2] = 1;
    m.t[0] = 306 + g_HudEnemyGaugeSlide - g_Screen.centerX;
    m.t[1] = 89 - g_Screen.centerY;
    if (atTop == 1) {
        m.t[0] -= 2;
        m.t[1] -= 53;
    }
    HUD_MATRIX_IDENTITY(m);
    sprite.color.c.r = 0;
    sprite.color.c.b = 0;
    if ((gauge->value < HUD_LOW) &&
        !((g_LogicFrameCount >> 1) & (gauge->value / 111))) {
        sprite.frame = 0;
        sprite.color.c.g = 128;
    } else {
        HUD_PULSE(level);
        sprite.color.c.g = level;
        sprite.frame = 1;
    }
    sprite.sheet = g_SpriteTable[HUD_SHEET_HEART].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    if (pulse == 1) {
        HUD_PULSE(level);
        HUD_SPRITE_GRAY(sprite, level);
    } else {
        HUD_SPRITE_GRAY(sprite, 128);
    }
    m.t[0] = 268 + g_HudEnemyGaugeSlide - g_Screen.centerX;
    m.t[1] = 63 - g_Screen.centerY;
    if (atTop == 1) {
        m.t[0] += 20;
        m.t[1] -= 27;
    }
    sprite.frame = icon;
    sprite.sheet = g_SpriteTable[HUD_SHEET_ENEMY].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    if (prim == packets + size - sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
    g_CameraMatrix = savedCamera;
}

// Draws Wex's panel on the left as HudEnemyGaugeDraw does the enemy's, with
// `digits` the lives. It always gets 0 as `frame`, the first frame of its
// sheets: the needle's sheet has no other frame.
void HudPlayerGaugeDraw(s32 frame, s32* digits, HudGauge* gauge, s32 pulse) {
    Sprite sprite;
    MATRIX m;
    MATRIX camera;
    MATRIX* savedCamera;
    u8* packets;
    u8* prim;
    // Needle angle and blink level: dying in 3 places, t gets the ROM's $a2.
    s32 t;
    s32 size = 40 * sizeof(POLY_FT4);

    if (g_PlayerData == NULL) {
        return;
    }
    packets = HeapAllocTop(size);
    if (packets == NULL) {
        return;
    }
    savedCamera = g_CameraMatrix;
    g_CameraMatrix = &camera;
    camera = *savedCamera;
    prim = packets + size - sizeof(POLY_FT4);
    prim -= sizeof(HudQuad) - sizeof(POLY_FT4);
    prim -= HudDigitsDraw(58, 92, digits, prim);
    prim += sizeof(HudQuad) - sizeof(POLY_FT4);

    sprite.scale = 0x100;
    sprite.flags = SPRITE_SCREEN;
    sprite.frame = frame;
    HUD_MATRIX_IDENTITY(m);
    m.t[2] = 1;
    m.t[0] = 53 - g_Screen.centerX;
    m.t[1] = 61 - g_Screen.centerY;
    HUD_SPRITE_GRAY(sprite, 48);
    sprite.frame = frame + 1;
    sprite.sheet = g_SpriteTable[HUD_SHEET_PLAYER].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    t = HUD_NEEDLE_TURN(gauge->value, HUD_GAUGE_MAX) + HUD_NEEDLE_LEFT_ZERO;
    m.t[0] = 46 - g_Screen.centerX;
    m.t[1] = 86 - g_Screen.centerY;
    HUD_MATRIX_NEEDLE_INDEXED(m, t);
    HUD_SPRITE_GRAY(sprite, 128);
    sprite.frame = frame;
    sprite.sheet = g_SpriteTable[HUD_SHEET_NEEDLE].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    m.t[2] = 1;
    HUD_MATRIX_IDENTITY(m);
    m.t[0] = 49 - g_Screen.centerX;
    m.t[1] = 87 - g_Screen.centerY;
    if ((gauge->value < HUD_LOW) &&
        !((g_LogicFrameCount >> 1) & (gauge->value / 111))) {
        sprite.frame = frame;
    } else {
        HUD_PULSE(t);
        HUD_SPRITE_GRAY(sprite, t);
        sprite.frame = frame + 1;
    }
    sprite.sheet = g_SpriteTable[HUD_SHEET_HEART].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    if (pulse == 1) {
        HUD_PULSE(t);
        HUD_SPRITE_GRAY(sprite, t);
    } else {
        HUD_SPRITE_GRAY(sprite, 128);
    }
    HUD_MATRIX_IDENTITY(m);
    sprite.frame = frame;
    m.t[0] = 53 - g_Screen.centerX;
    m.t[1] = 61 - g_Screen.centerY;
    sprite.sheet = g_SpriteTable[HUD_SHEET_PLAYER].sheet;
    prim -= SpriteDraw(&sprite, &m, (POLY_FT4*)prim);

    if (prim == packets + size - sizeof(POLY_FT4)) {
        HeapFree(packets);
    } else {
        HeapFreeDeferred(HeapShrinkFront(packets, prim));
    }
    g_CameraMatrix = savedCamera;
}

// Moves the counter digits[0] (24.8) toward `target` by 1 << shift and splits
// it into digits[1], the units, and digits[2], the tens. The units roll with
// the fraction, and the tens with them only while the units go from 9 to 0. The
// target is kept in 0..99, unless `shift` is negative: the step is then
// 1 << -shift and the results' counter can go on to 100, where both digits roll
// to the 0 after the 9. While the screen opens or closes (vars.irisRequest) the
// counter gets there at once, and the target is kept in 0..99 whatever the
// shift.
void HudCounterUpdate(s32* digits, s32 target, s32 shift) {
    s32 value;
    s32 step;
    s32 frac;
    s32 i;

    if (g_ScriptGlobals.vars.irisRequest != IRIS_NONE) {
        shift = 16;
    }
    if (shift >= 0) {
        if (target < 0) {
            target = 0;
        }
        if (target >= 100) {
            target = 99;
        }
    } else {
        shift = -shift;
    }
    target <<= 8;
    step = 1 << shift;
    value = digits[0];
    if (target < value) {
        value -= step;
        if (value < target) {
            value = target;
        }
    } else if (value < target) {
        value += step;
        if (target < value) {
            value = target;
        }
    }
    digits[0] = value;
    frac = value & 0xFF;
    value >>= 8;
    for (i = 0; i < 2; i++) {
        digits[i + 1] = ((value % 10) << 8) + frac;
        if (digits[i + 1] <= 0x900) {
            frac = 0;
        }
        value /= 10;
    }
}

// Springs the needle toward `target` (0 to HUD_GAUGE_MAX): each call the speed
// (24.8) gains 1/256 per unit of distance, at most 2 units, and after the move
// loses 96/4096 of itself. With a target of 0 the needle does not tremble.
void HudGaugeUpdate(HudGauge* gauge, s32 target) {
    s32 goal;
    s32 cur;
    s32 diff;
    s32 step;
    s32 tremor;

    if (target < 0) {
        target = 0;
    }
    if (target > HUD_GAUGE_MAX) {
        target = HUD_GAUGE_MAX;
    }
    step = 512;
    goal = target << 8;
    cur = gauge->pos;
    diff = ABS(goal - cur) >> 8;
    gauge->target = goal;
    if (diff < step) {
        step = diff;
    }
    if (cur < goal) {
        if (goal == 0) {
            gauge->speed = 0;
            gauge->pos = gauge->target;
        } else {
            gauge->speed += step;
            if (gauge->speed > HUD_NEEDLE_SPEED_MAX) {
                gauge->speed = HUD_NEEDLE_SPEED_MAX;
            }
        }
    } else if (goal < cur) {
        gauge->speed -= step;
        if (gauge->speed < -HUD_NEEDLE_SPEED_MAX) {
            gauge->speed = -HUD_NEEDLE_SPEED_MAX;
        }
    }
    gauge->pos += gauge->speed;
    gauge->speed = (gauge->speed * 4000) >> 12;
    gauge->value = gauge->pos >> 8;
    if (target != 0) {
        tremor = (g_LogicFrameCount + gauge->phase) & 0x1F;
        if (tremor >= 16) {
            tremor = 32 - tremor;
        }
        tremor = (tremor - 15) * 4;
        gauge->value += tremor;
    }
    if (gauge->value < 0) {
        gauge->value = 0;
    }
    if (gauge->value > HUD_GAUGE_MAX) {
        gauge->value = HUD_GAUGE_MAX;
    }
}

// Steps the ammo counter of the selected weapon, by 1/8 per frame, and scrolls
// its icon, by a row. WEAPON_POKKIT's counter rises by 1/4 and falls by 1.
void HudWeaponUpdate(void) {
    Hud* hud = &g_Hud;
    s32 value;

    if (g_PlayerData == NULL) {
        return;
    }
    if (g_ScriptGlobals.vars.weapon != WEAPON_POKKIT) {
        HudCounterUpdate(
            hud->ammoDigits,
            g_ScriptGlobals
                .words[g_Weapons[g_PlayerData->unk160[WEX_VAR_WEAPON]].ammoVar],
            5);
    } else {
        value =
            g_ScriptGlobals
                .words[g_Weapons[g_PlayerData->unk160[WEX_VAR_WEAPON]].ammoVar];
        if ((hud->ammoDigits[0] >> 8) < value) {
            HudCounterUpdate(hud->ammoDigits, value, 6);
        } else {
            HudCounterUpdate(hud->ammoDigits, value, 8);
        }
    }
    hud->iconScrollTarget =
        g_Weapons[g_PlayerData->unk160[WEX_VAR_WEAPON]].iconV << 8;
    if (hud->iconScroll < hud->iconScrollTarget) {
        hud->iconScroll += 0x100;
    }
    if (hud->iconScroll > hud->iconScrollTarget) {
        hud->iconScroll -= 0x100;
    }
}

// Steps what HudStatsDraw shows. Each energy pickup adds 8 to the Rig's energy
// and to its maximum, twice on easy. The energy comes back by 10 per frame
// unless Wex has the beam out (his script keeps WEX_VAR_BEAM_TIMER at -1 or
// less then), and drains by 10 once the health shown (`hud->health`) is 0.
void HudStatsUpdate(void) {
    Hud* hud = &g_Hud;

    if (g_PlayerData == NULL) {
        return;
    }
    if (g_ScriptGlobals.vars.rigEnergyPickups != 0) {
        RigEnergyMaxAdd(g_ScriptGlobals.vars.rigEnergyPickups * 8);
        RigEnergyAdd(g_ScriptGlobals.vars.rigEnergyPickups * 8);
        if (g_ScriptGlobals.vars.difficulty == DIFFICULTY_EASY) {
            RigEnergyMaxAdd(g_ScriptGlobals.vars.rigEnergyPickups * 8);
            RigEnergyAdd(g_ScriptGlobals.vars.rigEnergyPickups * 8);
        }
        g_ScriptGlobals.vars.rigEnergyPickups = 0;
    }
    if (g_PlayerData->props.hitPoints > HUD_GAUGE_MAX) {
        g_PlayerData->props.hitPoints = HUD_GAUGE_MAX;
    }
    if (hud->health < g_PlayerData->props.hitPoints) {
        hud->health += 20;
        if (g_PlayerData->props.hitPoints < hud->health) {
            hud->health = g_PlayerData->props.hitPoints;
        }
    } else if (g_PlayerData->props.hitPoints < hud->health) {
        hud->health -= 20;
        if (hud->health < g_PlayerData->props.hitPoints) {
            hud->health = g_PlayerData->props.hitPoints;
        }
    }
    if (hud->energy < g_ScriptGlobals.vars.rigEnergy) {
        hud->energy += 20;
        if (g_ScriptGlobals.vars.rigEnergy < hud->energy) {
            hud->energy = g_ScriptGlobals.vars.rigEnergy;
        }
    } else if (g_ScriptGlobals.vars.rigEnergy < hud->energy) {
        hud->energy -= 20;
        if (hud->energy < g_ScriptGlobals.vars.rigEnergy) {
            hud->energy = g_ScriptGlobals.vars.rigEnergy;
        }
    }
    if (g_ScriptGlobals
            .words[g_Weapons[g_PlayerData->unk160[WEX_VAR_WEAPON]].ammoVar] ==
        0) {
        WeaponSelect(g_PlayerData, WEAPON_ANY);
    }
    HudCounterUpdate(hud->gearsDigits, g_ScriptGlobals.vars.gears, 5);
    HudCounterUpdate(hud->livesDigits, g_ScriptGlobals.vars.lives - 1, 5);
    HudGaugeUpdate(&hud->healthGauge, g_PlayerData->props.hitPoints);
    HudGaugeUpdate(&hud->energyGauge, g_ScriptGlobals.vars.rigEnergy);
    if (hud->health <= 0) {
        RigEnergyAdd(-10);
    } else if ((g_PlayerData == NULL) ||
               (g_PlayerData->unk160[WEX_VAR_BEAM_TIMER] >= 0)) {
        // The NULL test is in the ROM, though Wex was used above.
        RigEnergyAdd(10);
    }
}
