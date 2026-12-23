#pragma once

#include "types.h"

struct FontData {
    /* 00 */ u8 *mGlyphs;
    /* 04 */ u8 *mWidths;
    /* 08 */ u8 mCellWidth;
    /* 09 */ u8 mGlyphHeight;
    /* 0a */ u8 pad_0a[0x2];
};

#define TEXT_PRINTER_NO_WRAP 1
#define TEXT_PRINTER_FIXED_WIDTH 2
struct TextPrinter {
    TextPrinter();
    ~TextPrinter();
    /* 0x00 */ u8 mFlags;
    /* 0x01 */ u8 pad_01[0x3];
    /* 0x04 */ u32 *mPixels;
    /* 0x08 */ u16 mPixelsSize;
    /* 0x0a */ u8 mOwnsPixels;
    /* 0x0b */ u8 mPenX;
    /* 0x0c */ u8 mPenY;
    /* 0x0d */ u8 mStartX;
    /* 0x0e */ u8 mStartY;
    /* 0x0f */ u8 mCharSpacing;
    /* 0x10 */ u8 mLineSpacing;
    /* 0x11 */ u8 mTextColor;
    /* 0x12 */ u8 mSecondColor;
    /* 0x13 */ u8 mBackColor;
    /* 0x14 */ u8 mTileWidth;
    /* 0x15 */ u8 mTileHeight;
    /* 0x16 */ u16 mWidth;
    /* 0x18 */ u16 mHeight;
    /* 0x1a */ u8 mCellWidth;
    /* 0x1b */ u8 mGlyphHeight;
    /* 0x1c */ u8 mScrollRemaining;
    /* 0x1d */ u8 pad_1d[0x3];
    /* 0x20 */ FontData *mFont;
};

u8 GetGlyphWidth(TextPrinter *printer, s32 code);
u8 *GetGlyphImage(TextPrinter *printer, s32 code);
void ScrollTextUpOneRow(TextPrinter *printer);
void SetTextFont(TextPrinter *printer, FontData *font);
void SetTextSpacing(TextPrinter *printer, u8 charSpacing, u8 lineSpacing);
void SetTextStart(TextPrinter *printer, u8 x, u8 y);
void SetTextColors(TextPrinter *printer, u8 textColor, u8 secondColor, u8 backColor);

void DrawTextGlyph(TextPrinter *printer, s32 code);

void PrintCharWithWrap(TextPrinter *printer, s32 code);

u16 GetTextLineWidth(TextPrinter *printer, u16 *text);
void ScrollRemainingTextRows(TextPrinter *printer);

void PrintTextNewline(TextPrinter *printer);

void ClearTextBuffer(TextPrinter *printer);

void PrintChar(TextPrinter *printer, s32 code);

void PrintTextRightAligned(TextPrinter *printer, u16 *text);

void PrintTextCentered(TextPrinter *printer, u16 *text);

void PrintText(TextPrinter *printer, u16 *text);

void SetTextPos(TextPrinter *printer, u8 x, u8 y);

void SetTextBuffer(TextPrinter *printer, u8 tileWidth, u8 tileHeight, u32 *pixels);
