#pragma once

#include "types.h"
#include "main/code_0201d69c.h"

struct RegionBlock;

struct Unk02096248F {
    /* 00 */ u16 mUnk_00;
};

struct Unk02096248C {
    union {
        struct {
            /* 00 */ u8 mUnk_00;
            /* 01 */ u8 mUnk_01;
            /* 02 */ s16 mUnk_02;
            /* 04 */ s16 mUnk_04;
            /* 06 */ u8 pad_06[0x2];
            /* 08 */ s32 mUnk_08;
            /* 0c */ s32 mUnk_0c;
            /* 10 */ u16 mUnk_10;
            /* 12 */ u8 pad_12[0x2];
            /* 14 */ const u8 *mUnk_14;
            /* 18 */ u32 mUnk_18;
            /* 1c */ s32 mUnk_1c;
            /* 20 */ s16 mUnk_20;
            /* 22 */ s16 mUnk_22;
            /* 24 */ s16 mUnk_24;
            /* 26 */ s16 mUnk_26;
            /* 28 */ s16 mUnk_28;
            /* 2a */ u8 pad_2a[0x2];
            /* 2c */ s32 mUnk_2c;
        };
        u32 mUnk_00x[12];
    };
};

struct Unk02096248G {
    /* 00 */ s16 mUnk_00[4];
};

struct Unk02096248D {
    union {
        struct {
            /* 00 */ s16 mUnk_00;
            /* 02 */ s16 mUnk_02;
        };
        /* 00 */ s16 mUnk_00a[2];
    };
    union {
        /* 04 */ s16 mUnk_04[4];
        /* 04 */ Unk02096248G mUnk_04G;
    };
    union {
        /* 0c */ s16 mUnk_0c[4];
        /* 0c */ Unk02096248G mUnk_0cG;
    };
};

struct Unk02096248H {
    /* 00 */ void *mUnk_00;
    /* 04 */ void *mUnk_04;
    /* 08 */ void *mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
};

struct Unk02096248E {
    /* 00 */ const void *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk02096248D mUnk_0c;
    /* 20 */ Unk02096248H mUnk_20;
    /* 30 */ Unk02096248F *mUnk_30;
    /* 34 */ Unk02096248F *mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct FontData {
    /* 00 */ u8 *mGlyphs;
    /* 04 */ u8 *mWidths;
    /* 08 */ u8 mCellWidth;
    /* 09 */ u8 mGlyphHeight;
    /* 0a */ u8 pad_0a[0x2];
};

void *operator new(unsigned long size);

class MapBg : public BgHandle {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapBg(Unk02096248C *b);
    virtual ~MapBg();
    virtual void vfunc_2();
    virtual void ReleaseBg();
    /* 00c */ RegionBlock *mUnk_0c;
    /* 010 */ Unk02096248C mUnk_10;
    /* 040 */ u8 mUnk_40;
    /* 041 */ u8 mUnk_41;
    /* 042 */ u8 mUnk_42;
    /* 043 */ u8 mUnk_43;
    /* 044 */ u8 mUnk_44;
    /* 045 */ u8 pad_045[0x1];
    /* 046 */ s16 mUnk_46;
    /* 048 */ s16 mUnk_48;
    /* 04a */ s16 mUnk_4a;
    /* 04c */ s32 mUnk_4c;
    /* 050 */ s16 mUnk_50;
    /* 052 */ s16 mUnk_52;
    /* 054 */ s16 mUnk_54;
    /* 056 */ s16 mUnk_56;
    /* 058 */ s16 mUnk_58;
    /* 05a */ s16 mUnk_5a;
    /* 05c */ s16 mUnk_5c;
    /* 05e */ s16 mUnk_5e;
    /* 060 */ void *mUnk_60;
    /* 064 */ void *mUnk_64;
    /* 068 */ s16 *mUnk_68;
    /* 06c */ void *mUnk_6c;
    /* 070 */ s16 *mUnk_70;
    /* 074 */ void *mUnk_74;
    /* 078 */ s16 *mUnk_78;
    /* 07c */ s16 *mUnk_7c;
    /* 080 */ s16 *mUnk_80;
    /* 084 */ s16 mUnk_84;
    /* 086 */ s16 mUnk_86;
    /* 088 */ const void *mUnk_88;
    /* 08c */ s32 mUnk_8c;
    /* 090 */ s32 mUnk_90;
    /* 094 */ s32 mUnk_94;
    /* 098 */ u8 mUnk_98[0x40];
    /* 0d8 */ u16 mUnk_d8;
    /* 0da */ u8 pad_0da[0x2];
    /* 0dc */ void *mUnk_dc;
    /* 0e0 */ s32 mUnk_e0;
    /* 0e4 */ Unk02096248D mUnk_e4;
    /* 0f8 */ Unk02096248E mUnk_f8[16];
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
