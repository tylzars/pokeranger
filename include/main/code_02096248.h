#pragma once

#include "types.h"
#include "main/code_0201d69c.h"

#define MAP_BG_ANIM_COUNT 16
// tint color that leaves the palette as it is
#define MAP_BG_TINT_NONE 0x7fff
struct RegionBlock;

struct BgAnimCommand;

struct MapBgParams {
    union {
        struct {
            /* 00 */ u8 mAnimsWriteCopies;
            /* 01 */ u8 mIsBlank;
            /* 02 */ s16 mBgNumber;
            /* 04 */ s16 mPriority;
            /* 06 */ u8 pad_06[0x2];
            /* 08 */ s32 mChars;
            /* 0c */ s32 mCharsSize;
            /* 10 */ u16 mTileBytes;
            /* 12 */ u8 pad_12[0x2];
            /* 14 */ const u8 *mPalette;
            /* 18 */ u32 mPaletteSize;
            /* 1c */ u16 *mScreenMap;
            /* 20 */ s16 mMapWidth;
            /* 22 */ s16 mMapHeight;
            /* 24 */ s16 mMapCellWidth;
            /* 26 */ s16 mMapCellHeight;
            /* 28 */ s16 mCellTiles;
            /* 2a */ u8 pad_2a[0x2];
            /* 2c */ BgAnimCommand **mAnimScripts;
        };
        u32 mWords[12];
    };
};

struct BgAnimRect {
    /* 00 */ s16 mEdges[4];
};

struct BgAnimBounds {
    union {
        struct {
            /* 00 */ s16 mFirstColor;
            /* 02 */ s16 mLastColor;
        };
        /* 00 */ s16 mColorRange[2];
    };
    union {
        /* 04 */ s16 mMapRect[4];
        /* 04 */ BgAnimRect mMapRectBlock;
    };
    union {
        /* 0c */ s16 mTileRect[4];
        /* 0c */ BgAnimRect mTileRectBlock;
    };
};

struct BgAnimDest {
    /* 00 */ void *mPalette;
    /* 04 */ void *mScreenMap;
    /* 08 */ void *mChars;
    /* 0c */ u16 mMapWidth;
    /* 0e */ u16 mTileBytes;
};

struct Unk02096248E {
    /* 00 */ const void *mSourcePalette;
    /* 04 */ const u16 *mSourceScreenMap;
    /* 08 */ u32 mSourceChars;
    /* 0c */ BgAnimBounds mBounds;
    /* 20 */ BgAnimDest mDest;
    /* 30 */ BgAnimCommand *mScript;
    /* 34 */ BgAnimCommand *mCommand;
    /* 38 */ s32 mRunFrames;
    /* 3c */ s32 mWaitTimer;
};

struct FontData {
    /* 00 */ u8 *mGlyphs;
    /* 04 */ u8 *mWidths;
    /* 08 */ u8 mCellWidth;
    /* 09 */ u8 mGlyphHeight;
    /* 0a */ u8 pad_0a[0x2];
};

void *operator new(unsigned long size);

// A scrolling map background on BG2 or BG3, streamed around the scroll position, with animations and tint.
class MapBg : public BgHandle {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    MapBg(MapBgParams *b);
    virtual ~MapBg();
    virtual void vfunc_2();
    virtual void ReleaseBg();
    /* 00c */ RegionBlock *mCharsBlock;
    /* 010 */ MapBgParams mParams;
    /* 040 */ u8 mIsActivated;
    /* 041 */ u8 mFullUploadPending;
    /* 042 */ u8 mPaletteUploadPending;
    /* 043 */ u8 mScreenMapUploadPending;
    /* 044 */ u8 mColorsInverted;
    /* 045 */ u8 pad_045[0x1];
    /* 046 */ s16 mBgNumber;
    /* 048 */ s16 mVramMapWidth;
    /* 04a */ s16 mVramMapHeight;
    /* 04c */ s32 mCharsVramSize;
    /* 050 */ s16 mScrollX;
    /* 052 */ s16 mScrollY;
    /* 054 */ s16 mWindowOffsetX;
    /* 056 */ s16 mWindowOffsetY;
    /* 058 */ s16 mLoadedScrollX;
    /* 05a */ s16 mLoadedScrollY;
    /* 05c */ s16 mWindowCol;
    /* 05e */ s16 mWindowRow;
    /* 060 */ void *mCharsCopy;
    /* 064 */ void *mPaletteCopy;
    /* 068 */ u16 *mScreenMapCopy;
    /* 06c */ void *mCurrentChars;
    /* 070 */ u16 *mCurrentScreenMap;
    /* 074 */ void *mWindowScreenMap;
    /* 078 */ s16 *mUploadedSlotCells;
    /* 07c */ s16 *mSlotCells;
    /* 080 */ s16 *mCellSlots;
    /* 084 */ s16 mWindowCellWidth;
    /* 086 */ s16 mWindowCellHeight;
    /* 088 */ const void *mCurrentPalette;
    /* 08c */ s32 mWaveAmplitude;
    /* 090 */ s32 mWaveFrequencyShift;
    /* 094 */ s32 mWaveSpeed;
    /* 098 */ u8 mBlankTile[0x40];
    /* 0d8 */ u16 mTintColor;
    /* 0da */ u8 pad_0da[0x2];
    /* 0dc */ void *mTintedPalette;
    /* 0e0 */ s32 mScale;
    /* 0e4 */ BgAnimBounds mAnimBounds;
    /* 0f8 */ Unk02096248E mAnims[MAP_BG_ANIM_COUNT];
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
