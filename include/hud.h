// SPDX-License-Identifier: AGPL-3.0-or-later

// The hud module (src/game/hud.c): the in-game HUD. LevelLogicFrame steps it
// (HudStatsUpdate, HudWeaponUpdate) and draws its panels: HudStatsDraw at the
// top left and HudWeaponDraw at the bottom left. The ride levels draw
// HudPlayerGaugeDraw and HudEnemyGaugeDraw instead of the first (RideHudDraw),
// and a boss has the enemy's panel too (BossHealthBarDraw). In play the Rig's
// energy, vars.rigEnergy, changes only through RigEnergyAdd and
// RigEnergyMaxAdd.

#ifndef WILD9_HUD_H
#define WILD9_HUD_H

#include "types.h"

// The Rig's energy at the start of a level, which its maximum never goes below,
// and the most the maximum can be, which gives the red beam.
#define RIG_ENERGY_START 500
#define RIG_ENERGY_LIMIT 1000

// What a gauge can show: 0 to HUD_GAUGE_MAX.
#define HUD_GAUGE_MAX 999

// The `mode` of HudEnemyGaugeDraw: slide the panel in or out, 10 pixels per
// call (any other value hides it at once), and two flags: draw it at the top of
// the screen, and its digits 2 pixels to the right.
#define HUD_PANEL_IN 0
#define HUD_PANEL_OUT 1
#define HUD_PANEL_TOP 4
#define HUD_PANEL_DIGITS_RIGHT 8

// A needle that HudGaugeUpdate springs toward `target`: `pos` (24.8, as
// `target` and `speed`) chases it, and `value` is what is drawn: `pos` with a
// tremor of -60 to +4 over 32 frames, which `phase` offsets so that two needles
// differ.
typedef struct {
    s32 value;  /* 0x00 */
    s32 pos;    /* 0x04 */
    s32 target; /* 0x08 */
    s32 speed;  /* 0x0C */
    s32 phase;  /* 0x10 */
} HudGauge;

// The HUD's state. `health` and `energy` step by 20 toward the player's hit
// points and vars.rigEnergy; the heart and the energy lamp blink by them. The
// digits are counters of HudCounterUpdate: [0] the value, [1] the units and [2]
// the tens, all 24.8 (the fraction is how far a digit has rolled).
// `iconScroll` moves by one texture row (24.8) toward the row of the selected
// weapon's icon.
typedef struct {
    s32 health;           /* 0x00 */
    s32 energy;           /* 0x04 */
    HudGauge energyGauge; /* 0x08 */
    HudGauge healthGauge; /* 0x1C */
    s32 livesDigits[3];   /* 0x30 */
    s32 gearsDigits[3];   /* 0x3C */
    s32 ammoDigits[3];    /* 0x48 */
    s32 iconScroll;       /* 0x54 */
    s32 iconScrollTarget; /* 0x58 */
} Hud;

// POLY_GT4 packet as the HUD and the results screen fill it: each colour and
// each xy pair is written as a word, each u/v pair as a halfword, the GPU code
// alone.
typedef struct {
    u32 tag; /* 0x00 */
    union {
        struct {
            u8 r0;   /* 0x04 */
            u8 g0;   /* 0x05 */
            u8 b0;   /* 0x06 */
            u8 code; /* 0x07 */
        } c;
        u32 word; /* 0x04 */
    } rgbc;
    u32 xy0;   /* 0x08 */
    u16 uv0;   /* 0x0C */
    u16 clut;  /* 0x0E */
    u32 rgb1;  /* 0x10 */
    u32 xy1;   /* 0x14 */
    u16 uv1;   /* 0x18 */
    u16 tpage; /* 0x1A */
    u32 rgb2;  /* 0x1C */
    u32 xy2;   /* 0x20 */
    u16 uv2;   /* 0x24 */
    u16 pad26; /* 0x26 */
    u32 rgb3;  /* 0x28 */
    u32 xy3;   /* 0x2C */
    u16 uv3;   /* 0x30 */
    u16 pad32; /* 0x32 */
} HudQuad;

extern Hud g_Hud;

// The boss's gauge. Only script.c uses it; the bytes do not say who owns it.
extern HudGauge g_BossGauge;

void HudStatsReset(void);
s32 RigEnergyAdd(s32 delta);
s32 RigEnergyMaxAdd(s32 delta);
s32 HudDigitsDraw(s32 x, s32 y, s32* digits, void* buf);
void HudWeaponIconDraw(s32 x, s32 y, s32 scroll, void* buf);
void HudStatsDraw(void);
void HudWeaponDraw(void);
void HudEnemyGaugeDraw(
    s32 icon, s32 mode, s32* digits, HudGauge* gauge, s32 pulse);
void HudPlayerGaugeDraw(s32 frame, s32* digits, HudGauge* gauge, s32 pulse);
void HudCounterUpdate(s32* digits, s32 target, s32 shift);
void HudGaugeUpdate(HudGauge* gauge, s32 target);
void HudWeaponUpdate(void);
void HudStatsUpdate(void);

#endif
