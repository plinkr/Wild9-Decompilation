// SPDX-License-Identifier: AGPL-3.0-or-later

// The tiles module (src/game/tiles.c): the background clear colour and the
// three background layers of g_ScriptGlobals.vars.bgLayers, drawn by type
// behind everything else (at the back of the ordering table).

#ifndef WILD9_TILES_H
#define WILD9_TILES_H

#include "types.h"
#include "decomp.h"

// The flashing of one layer (LayerFlashTick): while `lit` the layer is at
// full brightness; after it, its brightness drops by `fadeStep` each frame.
typedef struct {
    s16 timer;   /* 0x00 */
    s8 lit;      /* 0x02 */
    s8 fadeStep; /* 0x03 */
} LayerFlash;

// One of the six strips of a type 6 layer (StripLayerDraw): a stretched copy
// of the sheet's first frame that moves `speed` pixels a frame and wraps
// around the layer's width, in the grey level `shade`.
typedef struct {
    s16 width;  /* 0x00 */
    s16 height; /* 0x02 */
    s16 x;      /* 0x04 */
    s16 y;      /* 0x06 */
    s16 speed;  /* 0x08 */
    s16 unkA;   /* 0x0A */
    s16 shade;  /* 0x0C */
} LayerStrip;

void BgColorReset(void);
void BgColorSet(s32 r, s32 g, s32 b);
void LayerFlashTick(s32 index, BgLayer* layer);
void StripLayerDraw(BgLayer* layer);
void StripLayerInit(BgLayer* layer);
void TiledLayerDraw(BgLayer* layer);
void ReflectLayerDraw(BgLayer* layer);
void WaveLayerDraw(BgLayer* layer);
void WarpLayerDraw(BgLayer* layer);
void BgLayersDraw(void);

#endif
