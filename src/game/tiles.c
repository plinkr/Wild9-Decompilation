// SPDX-License-Identifier: AGPL-3.0-or-later
// The tiles module (BgColorReset to BgLayersDraw): the background clear colour
// and the three background layers; see tiles.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "prim.h"
#include "frame.h"
#include "tiles.h"
#include "level.h"
#include "heap.h"
#include "rng.h"
#include "sprite_table.h"

static LayerFlash s_LayerFlash[3] = {{0, 0, 0x20}, {0, 0, 0x20}, {0, 0, 0x20}};
static u16 s_StripX[6] = {0, 160, 0, 80, 240, 0};
static u16 s_StripY[6] = {0, 30, 64, 96, 124, 140};

// No code writes it: a debugger's switch to fill the background in a fixed
// colour instead of the layers (BgLayersDraw).
static s32 s_BgDebugFill = 0;
static u8 s_BgColorR = 0;
static u8 s_BgColorG = 0;
static u8 s_BgColorB = 0;
static u8 s_StripWidthScale[6] = {8, 8, 6, 4, 6, 6};
static u8 s_StripHeightScale[6] = {1, 2, 3, 1, 3, 2};
static u8 s_StripSpeed[6] = {4, 6, 8, 10, 14, 16};
static u8 s_StripShade[6] = {48, 24, 16, 16, 8, 8};
static s32 s_ReflectLayerPhase = 0;
static s32 s_WaveLayerPhase = 0;

static s32 s_WarpPhaseX;
static s32 s_WarpPhaseY;

// Tentative definition: a common in the ROM.
LayerStrip g_LayerStrips[6];

// Turns on the background clear of the current draw environment, in the
// colour BgColorSet stores in s_BgColorR..s_BgColorB.
#define SET_BG_COLOR()                                                         \
    g_CurDrawEnv->draw.isbg = 1;                                               \
    g_CurDrawEnv->draw.r0 = s_BgColorR;                                        \
    g_CurDrawEnv->draw.g0 = s_BgColorG;                                        \
    g_CurDrawEnv->draw.b0 = s_BgColorB

void BgColorReset(void) { BgColorSet(0, 0, 0); }

void BgColorSet(s32 r, s32 g, s32 b) {
    s_BgColorR = r;
    s_BgColorG = g;
    s_BgColorB = b;
}

void LayerFlashTick(s32 index, BgLayer* layer) {
    LayerFlash* flash = &s_LayerFlash[index];

    if (flash->timer <= 0) {
        flash->lit = (flash->lit + 1) & 1;
        if (flash->lit) {
            flash->timer =
                (0x1000 - (s16)g_SinCosTable[RngNext() & 0x3FF]) >> 8;
        } else {
            flash->timer = (g_SinCosTable[RngNext() & 0x3FF] << 16) >> 21;
        }
    } else {
        flash->timer--;
    }
    if (flash->lit) {
        //! @bug The tile layers are coloured 0x80 + brightness, so 0x80
        //! carries into the command byte and sets its raw texture bit: while
        //! lit, the layer is drawn at its normal brightness, and only the
        //! fade after it is brighter.
        layer->brightness = 0x80;
    } else if (layer->brightness > 0) {
        layer->brightness -= flash->fadeStep;
        if (layer->brightness < -0x80) {
            layer->brightness = -0x80;
        }
    }
}

void StripLayerDraw(BgLayer* layer) {
    SpriteSheet* sheet;
    SpriteFrame* frame;
    LayerStrip* strip;
    POLY_FT4* prim;
    s32 i;
    s32 x;
    s32 y;
    s32 w;
    s32 u0;
    s32 u1;
    s32 over;
    s32 rgbc;
    s32 value;

    strip = g_LayerStrips;
    sheet = g_SpriteTable[layer->sheetIndex].sheet;
    if (sheet == NULL) {
        return;
    }
    frame = sheet->frames;
    prim = HeapAllocTop(6 * sizeof(POLY_FT4));
    if (prim == NULL) {
        return;
    }
    HeapFreeDeferred(prim);
    for (i = 0; i < 6; i++) {
        if (!g_ScriptGlobals.vars.pauseFlags) {
            strip->x += strip->speed;
            if (layer->unkC < strip->x) {
                strip->x = -strip->width;
            }
            if (strip->x + strip->width < 0) {
                strip->x = layer->unkC;
            }
        }
        x = strip->x;
        w = strip->width;
        u0 = frame->u0;
        y = strip->y + layer->scrollY;
        u1 = frame->u1;
        if (x < 0) {
            u0 -= (((x << 16) / w) * (u1 - u0)) >> 16;
            w += x;
            x = 0;
        }
        over = x + w;
        if (g_Screen.width < over) {
            over -= g_Screen.width;
            u1 -= (((over << 16) / w) * (u1 - u0)) >> 16;
            w -= over;
        }
        prim->x0 = x;
        prim->y0 = y;
        prim->x1 = x + w;
        prim->y1 = y;
        prim->x2 = x;
        prim->y2 = strip->height + y;
        prim->x3 = x + w;
        prim->y3 = strip->height + y;
        prim->u0 = u0;
        prim->v0 = frame->v0;
        prim->u1 = u1;
        prim->v1 = frame->v0;
        prim->u2 = u0;
        prim->v2 = frame->v1;
        prim->u3 = u1;
        prim->v3 = frame->v1;
        prim->tpage = frame->tpage;
        prim->clut = frame->clut;
        value = strip->shade;
        rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
        if (frame->flags & SPRITE_FRAME_SEMI_TRANS) {
            rgbc |= 0x02000000;
        }
        setRGBC0(prim, rgbc);
        if (prim->y2 > 0 && prim->y0 < g_Screen.height) {
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 9);
        }
        prim++;
        strip++;
    }
}

void StripLayerInit(BgLayer* layer) {
    SpriteFrame* frame = g_SpriteTable[layer->sheetIndex].sheet->frames;
    LayerStrip* strip = g_LayerStrips;
    s32 i;

    if (layer->unkC == 0) {
        layer->unkC = g_Screen.width;
    }
    if (layer->unk10 == 0) {
        layer->unk10 = g_Screen.height;
    }
    for (i = 0; i < 6; i++) {
        strip->x = s_StripX[i];
        strip->y = s_StripY[i];
        strip->width = s_StripWidthScale[i] * (frame->x1 - frame->x0 + 1);
        strip->height = s_StripHeightScale[i] * (frame->y1 - frame->y0 + 1);
        strip->speed = s_StripSpeed[i];
        strip->unkA = 0;
        strip->shade = s_StripShade[i];
        strip++;
    }
    layer->type = LAYER_STRIP;
    StripLayerDraw(layer);
}

void TiledLayerDraw(BgLayer* layer) {
    SpriteSheet* sheet;
    SpriteFrame* rowFrames;
    SpriteFrame* frame;
    SpritePrim* prim;
    s32 scrollX;
    s32 scrollY;
    s32 rgbc;
    s32 value;
    s32 cols;
    s32 rows;
    s32 flag;
    s32 row;
    s32 col;
    s32 index;
    u32* ot;
    u32* ot2;

    scrollX = layer->scrollX;
    scrollY = layer->scrollY;
    sheet = g_SpriteTable[layer->sheetIndex].sheet;
    if (sheet == NULL || sheet->use.layer.columns == 0 ||
        sheet->use.layer.rows == 0) {
        SET_BG_COLOR();
        return;
    }
    g_CurDrawEnv->draw.isbg = 0;
    value = layer->brightness + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x64000000;
    if (sheet->frames[0].flags & SPRITE_FRAME_SEMI_TRANS) {
        rgbc |= 0x02000000;
    }
    cols = ((g_Screen.width + 31) >> 5) + 1;
    if (sheet->use.layer.columns + 1 < cols) {
        cols = sheet->use.layer.columns;
        scrollX--;
    }
    flag = 0;
    if (layer->flags & BG_NO_REPEAT_Y) {
        if (scrollY > 0) {
            flag = 1;
            rows = ((g_Screen.height - scrollY + 31) >> 5) + 1;
        } else if ((sheet->use.layer.rows << 5) + scrollY >= g_Screen.height) {
            rows = ((g_Screen.height + 31) >> 5) + 1;
        } else {
            rows = sheet->use.layer.rows + (scrollY >> 5);
        }
        SET_BG_COLOR();
    } else {
        rows = ((g_Screen.height + 31) >> 5) + 1;
    }
    if (sheet->use.layer.rows + 1 < rows) {
        flag = 1;
        rows = sheet->use.layer.rows;
        SET_BG_COLOR();
    }
    prim = HeapAlloc(cols * rows * sizeof(SpritePrim));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    HeapFreeDeferred(prim);
    for (row = 0; row < rows; row++) {
        if (flag) {
            rowFrames = &sheet->frames[row * sheet->use.layer.columns];
        } else {
            index = row - 1 - (scrollY >> 5);
            if (index >= 0) {
                index %= sheet->use.layer.rows;
            } else {
                index = -index % sheet->use.layer.rows;
                if (index != 0) {
                    index = sheet->use.layer.rows - index;
                }
            }
            rowFrames = &sheet->frames[index * sheet->use.layer.columns];
        }
        for (col = 0; col < cols; col++) {
            index = col - 1 - (scrollX >> 5);
            if (index >= 0) {
                index %= sheet->use.layer.columns;
            } else {
                index = -index % sheet->use.layer.columns;
                if (index != 0) {
                    index = sheet->use.layer.columns - index;
                }
            }
            prim->sprt.x0 = (scrollX & 0x1F) + col * 32 - 32;
            frame = &rowFrames[index];
            if (flag) {
                prim->sprt.y0 = scrollY + row * 32;
            } else {
                prim->sprt.y0 = (scrollY & 0x1F) + row * 32 - 32;
            }
            prim->sprt.w = 32;
            prim->sprt.h = 32;
            copyUV0Clut(&prim->sprt, frame);
            setRGBC0(&prim->sprt, rgbc);
            // Linked by hand: addPrimLen schedules the g_CurOt load
            // differently.
            ot = g_CurOt;
            prim->sprt.tag = ot[OT_LENGTH - 1] | 0x04000000;
            ot[OT_LENGTH - 1] = (u32)&prim->sprt & 0xFFFFFF;
            setDrawTPage(&prim->tpage, 1, 1, frame->tpage);
            ot2 = g_CurOt;
            prim->tpage.tag =
                ot2[OT_LENGTH - 1] | (prim->tpage.tag & 0xFF000000);
            ot2[OT_LENGTH - 1] = (u32)&prim->tpage & 0xFFFFFF;
            prim++;
        }
    }
}

void ReflectLayerDraw(BgLayer* layer) {
    SpriteFrame* rowFrames;
    s32 rows;
    s32 height;
    s32 scrollY;
    s32 dim;
    SpriteSheet* sheet;
    SpriteFrame* frame;
    POLY_FT4* prim;
    s32 scrollX;
    s32 split;
    s32 rgbc;
    s32 rgbcDim;
    s32 value;
    s32 cols;
    s32 flag;
    s32 row;
    s32 col;
    s32 index;
    s32 phase;
    s32 wave;
    s32 slope;
    s32 offset;
    s32 x;

    scrollX = layer->scrollX;
    scrollY = layer->scrollY;
    split = layer->unkC;
    sheet = g_SpriteTable[layer->sheetIndex].sheet;
    dim = layer->unk10;
    if (sheet == NULL || sheet->use.layer.columns == 0 ||
        sheet->use.layer.rows == 0) {
        SET_BG_COLOR();
        return;
    }
    g_CurDrawEnv->draw.isbg = 0;
    value = layer->brightness + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
    value >>= 1;
    rgbcDim = value | (value << 8) | (value << 16) | 0x2C000000;
    if (sheet->frames[0].flags & SPRITE_FRAME_SEMI_TRANS) {
        rgbc |= 0x02000000;
        rgbcDim |= 0x02000000;
    }
    cols = ((g_Screen.width + 31) >> 5) + 3;
    rows = ((g_Screen.height + 31) >> 5) + 1;
    if (sheet->use.layer.columns + 1 < cols) {
        cols = sheet->use.layer.columns;
        scrollX--;
    }
    flag = 0;
    if (sheet->use.layer.rows + 1 < rows) {
        flag = 1;
        rows = sheet->use.layer.rows;
        SET_BG_COLOR();
    }
    prim = HeapAlloc(cols * 2 * rows * sizeof(POLY_FT4));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    HeapFreeDeferred(prim);
    phase = s_ReflectLayerPhase;
    height = rows * 64;
    for (row = 0; row < rows; row++) {
        if (flag) {
            rowFrames = &sheet->frames[row * sheet->use.layer.columns];
        } else {
            index = row - 1 - (scrollY >> 5);
            if (index >= 0) {
                index %= sheet->use.layer.rows;
            } else {
                index = -index % sheet->use.layer.rows;
                if (index != 0) {
                    index = sheet->use.layer.rows - index;
                }
            }
            rowFrames = &sheet->frames[index * sheet->use.layer.columns];
        }
        wave = g_SinCosTable[phase] >> 25;
        phase = (phase + 0x400) & 0xFFF;
        slope = (g_SinCosTable[phase] >> 25) - wave;
        for (col = 0; col < cols; col++) {
            index = col - 2 - (scrollX >> 5);
            x = (scrollX & 0x1F) + col * 32;
            if (index >= 0) {
                index %= sheet->use.layer.columns;
            } else {
                index = -index % sheet->use.layer.columns;
                if (index != 0) {
                    index = sheet->use.layer.columns - index;
                }
            }
            frame = &rowFrames[index];
            if (split == -1 || row < split) {
                prim->x2 = prim->x0 = (scrollX & 0x1F) + col * 32 - 0x40;
                prim->x3 = prim->x1 = prim->x0 + 32;
            } else {
                offset = wave - 0x40;
                prim->x0 = x + offset;
                prim->x2 = prim->x0 + slope;
                prim->x1 = prim->x0 + 32;
                prim->x3 = prim->x2 + 32;
            }
            if (flag) {
                prim->y0 = scrollY + row * 32;
                prim->y1 = scrollY + row * 32;
            } else {
                prim->y0 = (scrollY & 0x1F) + row * 32 - 32;
                prim->y1 = (scrollY & 0x1F) + row * 32 - 32;
            }
            prim->y2 = prim->y3 = prim->y0 + 32;
            copyUV0Clut(prim, frame);
            copyUV1TPage(prim, frame);
            prim->v1 = frame->v0;
            prim->u2 = frame->u0;
            prim->v2 = frame->v1;
            copyUV3(prim, &frame->u1);
            if (dim == 0 || split == -1 || row < split) {
                setRGBC0(prim, rgbc);
            } else {
                setRGBC0(prim, rgbcDim);
            }
            //! @bug The full colour overwrites the dimmed one: the rows past
            //! the split are never dimmed.
            setRGBC0(prim, rgbc);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 9);
            prim++;
            if (split == -1) {
                offset = wave - 0x20;
                prim->x0 = x + offset;
                prim->x2 = prim->x0 + slope;
                prim->x1 = prim->x0 + 32;
                prim->x3 = prim->x2 + 32;
                if (flag) {
                    prim->y0 = scrollY + height - row * 32;
                    prim->y1 = scrollY + height - row * 32;
                } else {
                    prim->y0 = (scrollY & 0x1F) + height - row * 32 + 32;
                    prim->y1 = (scrollY & 0x1F) + height - row * 32 + 32;
                }
                prim->y2 = prim->y3 = prim->y0 - 32;
                copyUV0Clut(prim, frame);
                copyUV1TPage(prim, frame);
                prim->v1 = frame->v0;
                prim->u2 = frame->u0;
                prim->v2 = frame->v1;
                copyUV3(prim, &frame->u1);
                if (dim == 0) {
                    setRGBC0(prim, rgbc);
                } else {
                    setRGBC0(prim, rgbcDim);
                }
                addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 9);
                prim++;
            }
        }
    }
    s_ReflectLayerPhase = (s_ReflectLayerPhase + 0x40) & 0xFFF;
}

void WaveLayerDraw(BgLayer* layer) {
    SpriteSheet* sheet;
    SpriteFrame* rowFrames;
    SpriteFrame* frame;
    POLY_FT4* prim;
    s32 scrollX;
    s32 scrollY;
    s32 rgbc;
    s32 value;
    s32 cols;
    s32 rows;
    s32 flag;
    s32 row;
    s32 col;
    s32 index;
    s32 phase;
    s32 wave;
    s32 slope;
    s32 offset;
    s32 x;

    scrollX = layer->scrollX;
    scrollY = layer->scrollY;
    sheet = g_SpriteTable[layer->sheetIndex].sheet;
    if (sheet == NULL || sheet->use.layer.columns == 0 ||
        sheet->use.layer.rows == 0) {
        SET_BG_COLOR();
        return;
    }
    g_CurDrawEnv->draw.isbg = 0;
    value = layer->brightness + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
    if (sheet->frames[0].flags & SPRITE_FRAME_SEMI_TRANS) {
        rgbc |= 0x02000000;
    }
    cols = ((g_Screen.width + 31) >> 5) + 3;
    rows = ((g_Screen.height + 31) >> 5) + 1;
    if (sheet->use.layer.columns + 1 < cols) {
        cols = sheet->use.layer.columns;
        scrollX--;
    }
    flag = 0;
    if (sheet->use.layer.rows + 1 < rows) {
        flag = 1;
        rows = sheet->use.layer.rows;
        SET_BG_COLOR();
    }
    prim = HeapAlloc(cols * 2 * rows * sizeof(POLY_FT4));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    HeapFreeDeferred(prim);
    phase = s_WaveLayerPhase;
    for (row = 0; row < rows; row++) {
        if (flag) {
            rowFrames = &sheet->frames[row * sheet->use.layer.columns];
        } else {
            index = row - 1 - (scrollY >> 5);
            if (index >= 0) {
                index %= sheet->use.layer.rows;
            } else {
                index = -index % sheet->use.layer.rows;
                if (index != 0) {
                    index = sheet->use.layer.rows - index;
                }
            }
            rowFrames = &sheet->frames[index * sheet->use.layer.columns];
        }
        wave = g_SinCosTable[phase] >> 25;
        if (row == 0) {
            wave = 0;
        }
        phase = (phase + 0x400) & 0xFFF;
        slope = g_SinCosTable[phase] >> 25;
        slope -= wave;
        for (col = 0; col < cols; col++) {
            index = col - (scrollX >> 5) - 2;
            x = (scrollX & 0x1F) + col * 32;
            if (index >= 0) {
                index %= sheet->use.layer.columns;
            } else {
                index = -index % sheet->use.layer.columns;
                if (index != 0) {
                    index = sheet->use.layer.columns - index;
                }
            }
            offset = wave - 0x40;
            prim->x0 = x + offset;
            prim->x2 = prim->x0 + slope;
            prim->x1 = prim->x0 + 32;
            prim->x3 = prim->x2 + 32;
            frame = &rowFrames[index];
            if (flag) {
                prim->y0 = scrollY + row * 32;
                prim->y1 = scrollY + row * 32;
            } else {
                prim->y0 = (scrollY & 0x1F) + row * 32 - 32;
                prim->y1 = (scrollY & 0x1F) + row * 32 - 32;
            }
            prim->y2 = prim->y3 = prim->y0 + 32;
            copyUV0Clut(prim, frame);
            copyUV1TPage(prim, frame);
            prim->v1 = frame->v0;
            prim->u2 = frame->u0;
            prim->v2 = frame->v1;
            copyUV3(prim, &frame->u1);
            setRGBC0(prim, rgbc);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 9);
            prim++;
        }
    }
    if (!g_ScriptGlobals.vars.pauseFlags) {
        s_WaveLayerPhase = (s_WaveLayerPhase + 0x40) & 0xFFF;
    }
}

// Sine of the phase (high half of a g_SinCosTable entry) as an x or y offset.
#define WAVE_X(phase) (g_SinCosTable[(phase) & 0xFFF] >> 24)
#define WAVE_Y(phase) (g_SinCosTable[(phase) & 0xFFF] >> 25)

void WarpLayerDraw(BgLayer* layer) {
    SpriteSheet* sheet;
    SpriteFrame* rowFrames;
    SpriteFrame* frame;
    POLY_FT4* prim;
    s32 rgbc;
    s32 value;
    s32 cols;
    s32 rows;
    s32 row;
    s32 col;
    s32 x;
    s32 y;
    s32 px;
    s32 py;
    s32 xp;

    sheet = g_SpriteTable[layer->sheetIndex].sheet;
    if (sheet == NULL || sheet->use.layer.columns == 0 ||
        sheet->use.layer.rows == 0) {
        SET_BG_COLOR();
        return;
    }
    SET_BG_COLOR();
    value = layer->brightness + 0x80;
    rgbc = value | (value << 8) | (value << 16) | 0x2C000000;
    if (sheet->frames[0].flags & SPRITE_FRAME_SEMI_TRANS) {
        rgbc |= 0x02000000;
    }
    cols = ((g_Screen.width + 31) >> 5) + 1;
    rows = ((g_Screen.height + 31) >> 5) + 1;
    prim = HeapAlloc(cols * rows * sizeof(POLY_FT4));
    if (prim == NULL) {
        SET_BG_COLOR();
        return;
    }
    HeapFreeDeferred(prim);
    s_WarpPhaseX += 0x20;
    s_WarpPhaseY += 0x40;
    py = 0;
    for (row = 0; row < rows; row++) {
        py += 0x40;
        px = 0;
        rowFrames = &sheet->frames[(row & 7) << 4];
        for (col = 0; col < cols; col++) {
            px += 0x80;
            x = col * 32;
            xp = px + s_WarpPhaseX;
            prim->x0 = x + WAVE_X(xp + py * 2);
            prim->x2 = x + WAVE_X(xp + (py + 0x40) * 2);
            prim->x1 = x + 32 + WAVE_X(xp + 0x80 + py * 2);
            prim->x3 = x + 32 + WAVE_X(xp + 0x80 + (py + 0x40) * 2);
            y = row * 32;
            prim->y0 = y + WAVE_Y(px * 2 + py + s_WarpPhaseY);
            prim->y1 = y + WAVE_Y((px + 0x80) * 2 + py + s_WarpPhaseY);
            prim->y2 = y + 32 + WAVE_Y(px * 2 + py + s_WarpPhaseY + 0x40);
            prim->y3 =
                y + 32 + WAVE_Y((px + 0x80) * 2 + py + s_WarpPhaseY + 0x40);
            frame = &rowFrames[col & 0xF];
            copyUV0Clut(prim, frame);
            copyUV1TPage(prim, frame);
            prim->v1 = frame->v0;
            prim->u2 = frame->u0;
            prim->v2 = frame->v1;
            copyUV3(prim, &frame->u1);
            setRGBC0(prim, rgbc);
            addPrimLen(&g_CurOt[OT_LENGTH - 1], prim, 9);
            prim++;
        }
    }
}

void BgLayersDraw(void) {
    CameraEntityData* data;
    BgLayer* layer;
    s32 flags;
    s32 i;

    // One variable for both ORs: a second local changes the register
    // allocation.
    flags = g_ScriptGlobals.vars.bgLayers[0].type |
            g_ScriptGlobals.vars.bgLayers[1].type |
            g_ScriptGlobals.vars.bgLayers[2].type;
    if (flags == 0) {
        SET_BG_COLOR();
    } else {
        g_CurDrawEnv->draw.isbg = 0;
    }
    flags = g_ScriptGlobals.vars.bgLayers[0].flags |
            g_ScriptGlobals.vars.bgLayers[1].flags |
            g_ScriptGlobals.vars.bgLayers[2].flags;
    data = g_CameraEntity->data;
    for (i = 0, layer = g_ScriptGlobals.vars.bgLayers; i < 3; i++, layer++) {
        if (!g_ScriptGlobals.vars.pauseFlags) {
            layer->scrollX = layer->originX;
            layer->scrollY = layer->originY;
            if (layer->flags & BG_AUTO_SCROLL) {
                layer->scrollX += -(data->rotY >> 3) + (g_LogicFrameCount >> 1);
            } else if (!(layer->flags & BG_NO_CAMERA_SCROLL)) {
                layer->scrollX -= data->rotY >> 3;
            }
            if (layer->flags & BG_BOB) {
                layer->scrollY +=
                    ((SINE((g_LogicFrameCount << 6) & 0xFC0) + 0x100) >> 9) - 8;
            }
            if (layer->flags & BG_PITCH_SCROLL) {
                layer->scrollY +=
                    g_SinCosTable[(data->rotX + 0xEC) & 0xFFF] >> 20;
            }
            if (flags & BG_FLASH) {
                LayerFlashTick(i, layer);
            }
        }
        switch (s_BgDebugFill) {
        case 1:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0xC8;
            g_CurDrawEnv->draw.g0 = 0x96;
            g_CurDrawEnv->draw.b0 = 0x8C;
            break;
        case 2:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0;
            g_CurDrawEnv->draw.g0 = 0;
            g_CurDrawEnv->draw.b0 = 0;
            break;
        case 3:
            g_CurDrawEnv->draw.isbg = 1;
            g_CurDrawEnv->draw.r0 = 0xFF;
            g_CurDrawEnv->draw.g0 = 0xFF;
            g_CurDrawEnv->draw.b0 = 0xFF;
            break;
        default:
            switch (layer->type) {
            case LAYER_TILED:
                TiledLayerDraw(layer);
                break;
            case LAYER_REFLECT:
                ReflectLayerDraw(layer);
                break;
            case LAYER_WARP:
                WarpLayerDraw(layer);
                break;
            case LAYER_WAVE:
                WaveLayerDraw(layer);
                break;
            case LAYER_STRIP_INIT:
                StripLayerInit(layer);
                break;
            case LAYER_STRIP:
                StripLayerDraw(layer);
                break;
            }
            break;
        }
    }
}
