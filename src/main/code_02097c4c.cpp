#include "main/code_02097c4c.h"
#include "main/code_02097f28.h"
#include "main/code_02096248.h"
#include "main/code_02097e70.h"

#pragma thumb on

void func_02097d10(MessageBitmap *bitmap, s32 code) {
    s32 j;
    s32 shift = 8 - (bitmap->mUnk_13 & 7);
    u8 *glyph;
    Unk02096248B *font = bitmap->mUnk_18;
    u32 mask;
    u32 kept;
    s32 keep;
    if (code < 32) {
        glyph = font->mUnk_00;
    } else {
        glyph = font->mUnk_00 + (code - 32 << 6);
    }
    for (j = 0; j < bitmap->mUnk_18->mUnk_09; j++, glyph += 2) {
        u32 v1 = glyph[1] + (glyph[0] << 8);
        u32 v2;
        u32 x;
        u32 *d;
        v1 = v1 << shift;
        v2 = glyph[0x21] + (glyph[0x20] << 8);
        v2 = v2 << shift;
        x = v1;
        x = x | v2;
        if (x != 0) {
            s32 y = bitmap->mUnk_14 + j;
            d = (u32 *) (bitmap->mUnk_0c + (bitmap->mUnk_08 * (y >> 3) << 5) + ((bitmap->mUnk_13 & ~7) << 2) +
                         ((y & 7) << 2));
            if ((x & 0x00ff0000) != 0) {
                u32 p = SpreadByteBits(v1 >> 16);
                u32 q = SpreadByteBits(v2 >> 16);
                mask = (p | q) * 15;
                d[0] = d[0] & ~mask | p * bitmap->mUnk_10 | q * bitmap->mUnk_12;
            }
            if ((x & 0x0000ff00) != 0) {
                u32 p = SpreadByteBits(v1 >> 8);
                u32 q = SpreadByteBits(v2 >> 8);
                kept = d[8] & ~((p | q) * 15);
                d[8] = kept | p * bitmap->mUnk_10 | q * bitmap->mUnk_12;
            }
            x = x & 0xff;
            if (x != 0) {
                u32 p = SpreadByteBits(v1);
                u32 q = SpreadByteBits(v2);
                keep = ~((p | q) * 15);
                d[16] = d[16] & keep | p * bitmap->mUnk_10 | q * bitmap->mUnk_12;
            }
        }
    }
}

void func_02097cf4(MessageBitmap *bitmap, s32 code) {
    u8 textColor = bitmap->mUnk_10;
    u8 secondColor = bitmap->mUnk_12;
    bitmap->mUnk_10 = bitmap->mUnk_11;
    bitmap->mUnk_12 = bitmap->mUnk_11;
    func_02097d10(bitmap, code);
    bitmap->mUnk_10 = textColor;
    bitmap->mUnk_12 = secondColor;
}

// moves a block of pixel rows up and fills the bottom rows with the back color
void func_02097c4c(MessageBitmap *bitmap, s32 destY, s32 srcY, s32 rows, s32 clearRows) {
    s32 i;
    s32 j;
    u32 *source;
    u32 *dest;
    s32 line;
    for (line = 0; line < rows; line++) {
        u8 *base = bitmap->mUnk_0c + (bitmap->mUnk_08 * (line + srcY >> 3) << 5);
        source = (u32 *) (base + ((line + srcY & 7) << 2));
        base = bitmap->mUnk_0c + (bitmap->mUnk_08 * (line + destY >> 3) << 5);
        dest = (u32 *) (base + ((line + destY & 7) << 2));
        for (j = 0; j < bitmap->mUnk_08; j++) {
            *dest = *source;
            source += 8;
            dest += 8;
        }
    }

    u32 color = bitmap->mUnk_11;
    color = color | color << 4;
    u32 fill = color << 24 | (color << 16 | (color | color << 8));
    for (i = 0; i < clearRows; i++) {
        u8 *clearBase = bitmap->mUnk_0c + (bitmap->mUnk_08 * (i + rows >> 3) << 5);
        dest = (u32 *) (clearBase + ((i + rows & 7) << 2));
        for (j = 0; j < bitmap->mUnk_08; j++) {
            *dest = fill;
            dest += 8;
        }
    }
}

#pragma thumb off
