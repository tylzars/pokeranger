#pragma once

#include "types.h"
#include "Sprite/billboard.h"
#include "Character/character_mgr.h"

class MessageBitmap;

void ScrollMessageRows(MessageBitmap *bitmap, s32 destY, s32 srcY, s32 rows, s32 clearRows);
void EraseMessageGlyph(MessageBitmap *bitmap, s32 code);
void DrawMessageGlyph(MessageBitmap *bitmap, s32 code);

struct MessageColors;

void SetMessageColors(MessageBitmap *bitmap, MessageColors colors);

class MessageTextMgr;

extern MessageTextMgr *gMessageTextMgr;


struct PixelByte {
    static void *operator new[](unsigned long size) {
        return AllocBlock(size);
    }
    /* 00 */ u8 mValue;
};

void InitMessageBitmap(MessageBitmap *bitmap, s32 tileWidth, s32 tileHeight, u32 *pixels);
void SetMessageProportional(MessageBitmap *bitmap, BOOL proportional);

struct FontData;

#define MESSAGE_BITMAP_OWNS_PIXELS 1
#define MESSAGE_BITMAP_PROPORTIONAL 2
class MessageBitmap {
public:
    MessageBitmap();
    virtual void Reset();
    virtual s32 GetPixelsSize();
    ~MessageBitmap();

    /* 04 */ s32 mFlags;
    /* 08 */ u8 mTileWidth;
    /* 09 */ u8 mTileHeight;
    /* 0a */ u8 pad_0a[0x2];
    /* 0c */ u32 *mPixels;
    /* 10 */ u8 mTextColor;
    /* 11 */ u8 mBackColor;
    /* 12 */ u8 mSecondColor;
    /* 13 */ u8 mPenX;
    /* 14 */ u8 mPenY;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ FontData *mFont;
};

extern MessageBitmap *gMessageBitmap;

s32 SpreadByteBits(s32 bits);
