// SPDX-License-Identifier: AGPL-3.0-or-later

// The text module (src/game/text.c): strings queued during a frame and drawn
// with a font sheet of g_SpriteTable, one POLY_GT4 per character.

#ifndef WILD9_TEXT_H
#define WILD9_TEXT_H

#include "types.h"

// A TEXT_COLOR_TOP string is drawn in the front slot of the ordering table,
// over everything; the other colours in the slot behind it.
#define TEXT_COLOR_COUNT 9
#define TEXT_COLOR_TOP 8

// The four vertex colours of a glyph's POLY_GT4.
typedef struct {
    u32 rgb[4]; /* 0x00 */
} TextColor;

// A string queued for TextDraw. `str` is its copy in the frame's character
// buffer, `color` an index into g_TextColors, `font` a slot of g_SpriteTable.
typedef struct {
    u8* str;   /* 0x00 */
    s32 x;     /* 0x04 */
    s32 y;     /* 0x08 */
    u32 color; /* 0x0C */
    s32 font;  /* 0x10 */
} TextString;

// DrawBox and DrawWorldBox also take their line colours from it.
extern TextColor g_TextColors[TEXT_COLOR_COUNT];

void TextInit(s32 count);
u8 TextCharFrame(u8 c);
s32 TextWidth(u8* str, s32 font);
s32 TextCharDraw(u8 c, s32 x, s32 y, TextColor* colors, s32 font);
void TextDraw(void);
void TextReset(void);
void TextQueue(u8* str, s32 x, s32 y, u32 color, s32 font);
void TextPrint(u8* str, s32 x, s32 y, s32 color);
void StopSignDraw(s32 value);

#endif
