#include "Message/message_bitmap.h"
#include "Message/glyph_bit_spread.h"
#include "Message/message_bitmap_class.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "processor_copy_and_fill_loops.h"
#include "Message/message_colors.h"
#include "Message/message_window.h"
#include "Message/text_printer.h"

static const u16 gSpreadNibbleBits[16] = {
    0,      0x1000, 0x0100, 0x1100, 0x0010, 0x1010, 0x0110, 0x1110,
    0x0001, 0x1001, 0x0101, 0x1101, 0x0011, 0x1011, 0x0111, 0x1111,
};

s32 SpreadByteBits(s32 bits) {
    return (gSpreadNibbleBits[bits & 15] << 16) | gSpreadNibbleBits[(bits & 0xff) >> 4];
}

MessageTextMgr *gMessageTextMgr;
MessageBitmap *gMessageBitmap;

MessageBitmap::MessageBitmap() {
    gMessageBitmap = this;
    mFlags = MESSAGE_BITMAP_PROPORTIONAL;
}

MessageBitmap::~MessageBitmap() {
    if ((mFlags & MESSAGE_BITMAP_OWNS_PIXELS) != 0) {
        FreeBlock(mPixels);
    }
}

void SetMessageProportional(MessageBitmap *bitmap, BOOL proportional) {
    if (proportional != 0) {
        bitmap->mFlags |= MESSAGE_BITMAP_PROPORTIONAL;
    } else {
        bitmap->mFlags &= ~MESSAGE_BITMAP_PROPORTIONAL;
    }
}

void InitMessageBitmap(MessageBitmap *bitmap, s32 tileWidth, s32 tileHeight, u32 *pixels) {
    bitmap->mFlags = MESSAGE_BITMAP_PROPORTIONAL;
    bitmap->mTileWidth = tileWidth;
    bitmap->mTileHeight = tileHeight;
    if (pixels == NULL) {
        bitmap->mPixels = (u32 *) new PixelByte[bitmap->GetPixelsSize()];
        bitmap->mFlags |= MESSAGE_BITMAP_OWNS_PIXELS;
    } else {
        bitmap->mPixels = pixels;
    }
}

void MessageBitmap::Reset() {
    u8 color = mBackColor;
    s32 size = GetPixelsSize();
    MI_CpuFill8(mPixels, (u8) (color | (color << 4)), size);
    mPenX = 0;
    mPenY = 0;
}

s32 MessageBitmap::GetPixelsSize() {
    return mTileWidth * mTileHeight * 32;
}

void SetMessageColors(MessageBitmap *bitmap, MessageColors colors) {
    bitmap->mTextColor = colors.mTextColor;
    bitmap->mSecondColor = colors.mSecondColor;
    bitmap->mBackColor = colors.mBackColor;
}

// Draws one 16 pixel wide glyph at the pen, two bytes per row in each of its two color planes.
void DrawMessageGlyph(MessageBitmap *bitmap, s32 code) {
    s32 j;
    s32 shift = 8 - (bitmap->mPenX & 7);
    u8 *glyph;
    FontData *font = bitmap->mFont;
    u32 mask;
    u32 kept;
    s32 keep;
    if (code < 32) {
        glyph = font->mGlyphs;
    } else {
        glyph = font->mGlyphs + (code - 32 << 6);
    }
    for (j = 0; j < bitmap->mFont->mGlyphHeight; j++, glyph += 2) {
        u32 textBits = glyph[1] + (glyph[0] << 8);
        u32 secondBits;
        u32 x;
        u32 *dest;
        textBits = textBits << shift;
        secondBits = glyph[0x21] + (glyph[0x20] << 8);
        secondBits = secondBits << shift;
        x = textBits;
        x = x | secondBits;
        if (x != 0) {
            s32 y = bitmap->mPenY + j;
            dest = bitmap->mPixels + (bitmap->mTileWidth * (y >> 3) << 3) + (bitmap->mPenX & ~7) + (y & 7);
            if ((x & 0x00ff0000) != 0) {
                u32 textMask = SpreadByteBits(textBits >> 16);
                u32 secondMask = SpreadByteBits(secondBits >> 16);
                mask = (textMask | secondMask) * 15;
                dest[0] = dest[0] & ~mask | textMask * bitmap->mTextColor | secondMask * bitmap->mSecondColor;
            }
            if ((x & 0x0000ff00) != 0) {
                u32 textMask = SpreadByteBits(textBits >> 8);
                u32 secondMask = SpreadByteBits(secondBits >> 8);
                kept = dest[8] & ~((textMask | secondMask) * 15);
                dest[8] = kept | textMask * bitmap->mTextColor | secondMask * bitmap->mSecondColor;
            }
            x = x & 0xff;
            if (x != 0) {
                u32 textMask = SpreadByteBits(textBits);
                u32 secondMask = SpreadByteBits(secondBits);
                keep = ~((textMask | secondMask) * 15);
                dest[16] = dest[16] & keep | textMask * bitmap->mTextColor | secondMask * bitmap->mSecondColor;
            }
        }
    }
}

void EraseMessageGlyph(MessageBitmap *bitmap, s32 code) {
    u8 textColor = bitmap->mTextColor;
    u8 secondColor = bitmap->mSecondColor;
    bitmap->mTextColor = bitmap->mBackColor;
    bitmap->mSecondColor = bitmap->mBackColor;
    DrawMessageGlyph(bitmap, code);
    bitmap->mTextColor = textColor;
    bitmap->mSecondColor = secondColor;
}

// moves a block of pixel rows up and fills the bottom rows with the back color
void ScrollMessageRows(MessageBitmap *bitmap, s32 destY, s32 srcY, s32 rows, s32 clearRows) {
    s32 i;
    s32 j;
    u32 *source;
    u32 *dest;
    s32 line;
    for (line = 0; line < rows; line++) {
        u32 *base = bitmap->mPixels + (bitmap->mTileWidth * (line + srcY >> 3) << 3);
        source = base + (line + srcY & 7);
        base = bitmap->mPixels + (bitmap->mTileWidth * (line + destY >> 3) << 3);
        dest = base + (line + destY & 7);
        for (j = 0; j < bitmap->mTileWidth; j++) {
            *dest = *source;
            source += 8;
            dest += 8;
        }
    }

    u32 color = bitmap->mBackColor;
    color = color | color << 4;
    u32 fill = color << 24 | (color << 16 | (color | color << 8));
    for (i = 0; i < clearRows; i++) {
        u32 *clearBase = bitmap->mPixels + (bitmap->mTileWidth * (i + rows >> 3) << 3);
        dest = clearBase + (i + rows & 7);
        for (j = 0; j < bitmap->mTileWidth; j++) {
            *dest = fill;
            dest += 8;
        }
    }
}
