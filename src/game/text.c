// SPDX-License-Identifier: AGPL-3.0-or-later
// The text module (TextInit to StopSignDraw): see text.h.

#include "types.h"
#include "decomp.h"
#include "functions.h"
#include "globals.h"
#include "frame.h"
#include "heap.h"
#include "prim.h"
#include "text.h"

// The strings a frame can queue. Each character buffer holds g_TextMaxChars
// characters and a terminator for each string.
#define TEXT_STRING_MAX 50

// Flag of a font sheet's unk12: each character advances by its frame's width
// instead of by unk10 (8 when that is 0). A tile layer's sheet uses unk10 and
// unk12 as its column and row counts.
#define FONT_PROPORTIONAL 1

TextColor g_TextColors[TEXT_COLOR_COUNT] = {
    {{0x808080, 0x808080, 0x000080, 0x000080}},
    {{0x808080, 0x808080, 0x008000, 0x008000}},
    {{0x808080, 0x808080, 0x800000, 0x800000}},
    {{0x808080, 0x808080, 0x800080, 0x800080}},
    {{0x808080, 0x808080, 0x008080, 0x008080}},
    {{0x004A70, 0x004A70, 0x00B8C2, 0x00B8C2}},
    {{0x005E00, 0x005E70, 0x219627, 0x219627}},
    {{0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF}},
    {{0x808080, 0x808080, 0x008000, 0x008000}},
};

static s32 D_800775B4 = 0;

s32 g_TextStringCount;
u8* g_TextBuffer;
POLY_GT4* g_TextPrimNext;
s32 g_TextBufferUsed;
u8* g_TextBuffers[2];
POLY_GT4* g_TextPrims[2];
s32 g_TextMaxChars;
s32 g_TextCharCount;
TextString g_TextStrings[TEXT_STRING_MAX];

// Allocates a glyph buffer and a character buffer for each draw buffer, for
// `count` characters a frame.
void TextInit(s32 count) {
    POLY_GT4* prims =
        HeapAlloc(count * 2 * sizeof(POLY_GT4) + (count + TEXT_STRING_MAX) * 2);
    u8* bytes;

    g_TextPrims[0] = prims;
    prims += count;
    g_TextPrims[1] = prims;
    bytes = (u8*)(prims + count);
    g_TextBuffers[0] = bytes;
    g_TextMaxChars = count;
    g_TextBuffers[1] = bytes + count + TEXT_STRING_MAX;
    g_TextStringCount = 0;
    g_TextBufferUsed = 0;
    g_TextCharCount = 0;
}

// Maps a character code to its frame in a font sheet: ASCII from the space
// at frame 0, then the Windows-1252 punctuation and accented capitals the
// font has from frame 0x5B.
u8 TextCharFrame(u8 c) {
    if (c >= 0x80) {
        switch (c) {
        case 0x92:
            return 0x5B;
        case 0xAB:
            return 0x5C;
        case 0xBB:
            return 0x5D;
        case 0xBF:
            return 0x5E;
        case 0xC0:
            return 0x5F;
        case 0xC1:
            return 0x60;
        case 0xC2:
            return 0x61;
        case 0xC3:
            return 0x62;
        case 0xC4:
            return 0x63;
        case 0xC7:
            return 0x64;
        case 0xC8:
            return 0x65;
        case 0xC9:
            return 0x66;
        case 0xCA:
            return 0x67;
        case 0xCB:
            return 0x68;
        case 0xCC:
            return 0x69;
        case 0xCD:
            return 0x6A;
        case 0xCE:
            return 0x6B;
        case 0xCF:
            return 0x6C;
        case 0xD1:
            return 0x6D;
        case 0xD2:
            return 0x6E;
        case 0xD3:
            return 0x6F;
        case 0xD4:
            return 0x70;
        case 0xD6:
            return 0x71;
        case 0xD9:
            return 0x72;
        case 0xDA:
            return 0x73;
        case 0xDB:
            return 0x74;
        case 0xDC:
            return 0x75;
        case 0xA1:
            return 0x76;
        case 0xB0:
            return 0x77;
        case 0xDF:
            return 0x78;
        }
    }
    return c - ' ';
}

// The width of `str` in the font of slot `font`, as TextCharDraw advances.
s32 TextWidth(u8* str, s32 font) {
    func_80026B20_Sheet* sheet = D_8007C8C0[font].obj;
    s32 width;
    s8 c;

    if (sheet == NULL) {
        return 0;
    }
    width = 0;
    while ((c = *str++) != 0) {
        c = TextCharFrame(c);
        if ((sheet->unk12 & FONT_PROPORTIONAL) && c > 0 && c < sheet->unk4) {
            func_80026B20_Frame* frame = &sheet->frames[c];

            width += frame->u1 - frame->u0 + 1;
        } else if (sheet->unk10 != 0) {
            width += sheet->unk10;
        } else {
            width += 8;
        }
    }
    return width;
}

// Adds character `c` in the font of slot `font` at (x, y) as the frame's next
// glyph and returns how far it advances.
s32 TextCharDraw(u8 c, s32 x, s32 y, TextColor* colors, s32 font) {
    func_80026B20_Sheet* sheet;
    func_80026B20_Frame* frame;

    if (g_TextCharCount >= g_TextMaxChars) {
        return 0;
    }
    sheet = D_8007C8C0[font].obj;
    if (sheet == NULL) {
        return 8;
    }
    c = TextCharFrame(c);
    if (c != 0 && c < sheet->unk4) {
        frame = &sheet->frames[c];
        copyUV0Clut(g_TextPrimNext, frame);
        copyUV1TPage(g_TextPrimNext, frame);
        // copyUV1TPage also copied the frame's v1: the top right is (u1, v0).
        g_TextPrimNext->v1 = frame->v0;
        g_TextPrimNext->u2 = frame->u0;
        g_TextPrimNext->v2 = frame->v1;
        copyUV3(g_TextPrimNext, &frame->u1);
        setRGBC0(g_TextPrimNext, colors->rgb[0]);
        setRGBP1(g_TextPrimNext, colors->rgb[1]);
        setRGBP2(g_TextPrimNext, colors->rgb[2]);
        setRGBP3(g_TextPrimNext, colors->rgb[3]);
        // setPolyGT4's code; the link below stores its length.
        setcode(g_TextPrimNext, 0x3C);
        if (colors == &g_TextColors[TEXT_COLOR_TOP]) {
            addPrimLen(&g_CurOt[0], g_TextPrimNext, 12);
        } else {
            addPrimLen(&g_CurOt[1], g_TextPrimNext, 12);
        }
        if (!(sheet->unk12 & FONT_PROPORTIONAL)) {
            g_TextPrimNext->x0 = frame->x0 + x;
            g_TextPrimNext->y0 = frame->y0 + y;
            g_TextPrimNext->x1 = frame->x1 + x;
            g_TextPrimNext->y1 = frame->y0 + y;
            g_TextPrimNext->x2 = frame->x0 + x;
            g_TextPrimNext->y2 = frame->y1 + y;
            g_TextPrimNext->x3 = frame->x1 + x;
            g_TextPrimNext->y3 = frame->y1 + y;
        } else {
            g_TextPrimNext->x0 = x;
            g_TextPrimNext->y0 = frame->y0 + y;
            g_TextPrimNext->x1 = frame->x1 + x - frame->x0;
            g_TextPrimNext->y1 = frame->y0 + y;
            g_TextPrimNext->x2 = x;
            g_TextPrimNext->y2 = frame->y1 + y + 1;
            g_TextPrimNext->x3 = frame->x1 + x - frame->x0;
            g_TextPrimNext->y3 = frame->y1 + y + 1;
        }
        g_TextPrimNext++;
        g_TextCharCount++;
        if (sheet->unk12 & FONT_PROPORTIONAL) {
            return frame->u1 - frame->u0 + 1;
        }
    }
    if (sheet->unk10 != 0) {
        return sheet->unk10;
    }
    return 8;
}

void TextDraw(void) {
    s32 i;

    if (D_8007C8C0[0].obj == NULL) {
        return;
    }
    for (i = 0; i < g_TextStringCount; i++) {
        s32 x = g_TextStrings[i].x;
        u8* str = g_TextStrings[i].str;
        s32 y = g_TextStrings[i].y;
        TextColor* colors = &g_TextColors[g_TextStrings[i].color];
        s32 font = g_TextStrings[i].font;

        if (D_8007C8C0[font].obj != NULL) {
            while (*str != 0) {
                x += TextCharDraw(*str++, x, y, colors, font);
            }
        }
    }
}

// Must follow FrameBeginSwapOt: takes the glyph and character buffers of the
// draw buffer it selected.
void TextReset(void) {
    g_TextCharCount = 0;
    g_TextStringCount = 0;
    g_TextBufferUsed = 0;
    g_TextPrimNext = g_TextPrims[g_DrawBufferIndex];
    g_TextBuffer = g_TextBuffers[g_DrawBufferIndex];
}

// Queues a copy of `str` for TextDraw, cut short when the frame's character
// buffer is full.
void TextQueue(u8* str, s32 x, s32 y, u32 color, s32 font) {
    if (color < TEXT_COLOR_COUNT && D_8007C8C0[font].obj != NULL &&
        g_TextStringCount < TEXT_STRING_MAX &&
        g_TextBufferUsed < g_TextMaxChars + TEXT_STRING_MAX - 1) {
        g_TextStrings[g_TextStringCount].str = g_TextBuffer + g_TextBufferUsed;
        g_TextStrings[g_TextStringCount].x = x;
        g_TextStrings[g_TextStringCount].y = y;
        g_TextStrings[g_TextStringCount].color = color;
        g_TextStrings[g_TextStringCount].font = font;
        g_TextStringCount++;
        while (*str != 0 &&
               g_TextBufferUsed < g_TextMaxChars + TEXT_STRING_MAX - 1) {
            g_TextBuffer[g_TextBufferUsed++] = *str++;
        }
        g_TextBuffer[g_TextBufferUsed++] = 0;
    }
}

void TextPrint(u8* str, s32 x, s32 y, s32 color) {
    TextQueue(str, x, y, color, 0);
}

// Meant to clear the screen and show a red octagon, 46 pixels across, at its
// centre: a stop sign. Nothing calls it, and nothing reads D_800775B4, where
// it stores `value`.
//! @bug The three quads are filled on the stack, but the packet linked is
//! g_TextPrimNext, with only its code and tag written, three times: the
//! second link points it at itself, and the GPU's walk of the ordering
//! table never ends.
void StopSignDraw(s32 value) {
    POLY_F4 poly[3];

    D_800775B4 = value;
    DrawSync(0);
    g_CurDrawEnv->draw.isbg = 0;
    FrameBeginSwapOt();
    g_CurDrawEnv->draw.isbg = 1;
    PutDrawEnv(&g_CurDrawEnv->draw);
    PutDispEnv(&g_CurDrawEnv->disp);

    setXY4(&poly[0], 151, 97, 169, 97, 137, 111, 183, 111);
    setRGB0(&poly[0], 255, 0, 0);
    setcode(g_TextPrimNext, 0x28);
    addPrimLen(g_CurOt, g_TextPrimNext, 5);

    setXY4(&poly[1], 151, 143, 169, 143, 137, 129, 183, 129);
    setRGB0(&poly[1], 255, 0, 0);
    setcode(g_TextPrimNext, 0x28);
    addPrimLen(g_CurOt, g_TextPrimNext, 5);

    setXY4(&poly[2], 137, 111, 183, 111, 137, 129, 183, 129);
    setRGB0(&poly[2], 255, 0, 0);
    setcode(g_TextPrimNext, 0x28);
    addPrimLen(g_CurOt, g_TextPrimNext, 5);

    DrawOTag(&g_CurOt[OT_LENGTH - 1]);
    DrawSync(0);
    g_CurDrawEnv->draw.isbg = 0;
    FrameBeginSwapOt();
    PutDrawEnv(&g_CurDrawEnv->draw);
    PutDispEnv(&g_CurDrawEnv->disp);
    SetDispMask(1);
}
