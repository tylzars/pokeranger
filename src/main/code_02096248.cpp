#include "main/code_02096248.h"
#include "main/code_020b20e8.h"
#include "cpu_copy_fill.h"

#pragma thumb on

static const u32 gByteToNibbles[256] = {
    0x00000000, 0x10000000, 0x01000000, 0x11000000, 0x00100000, 0x10100000, 0x01100000, 0x11100000, 0x00010000,
    0x10010000, 0x01010000, 0x11010000, 0x00110000, 0x10110000, 0x01110000, 0x11110000, 0x00001000, 0x10001000,
    0x01001000, 0x11001000, 0x00101000, 0x10101000, 0x01101000, 0x11101000, 0x00011000, 0x10011000, 0x01011000,
    0x11011000, 0x00111000, 0x10111000, 0x01111000, 0x11111000, 0x00000100, 0x10000100, 0x01000100, 0x11000100,
    0x00100100, 0x10100100, 0x01100100, 0x11100100, 0x00010100, 0x10010100, 0x01010100, 0x11010100, 0x00110100,
    0x10110100, 0x01110100, 0x11110100, 0x00001100, 0x10001100, 0x01001100, 0x11001100, 0x00101100, 0x10101100,
    0x01101100, 0x11101100, 0x00011100, 0x10011100, 0x01011100, 0x11011100, 0x00111100, 0x10111100, 0x01111100,
    0x11111100, 0x00000010, 0x10000010, 0x01000010, 0x11000010, 0x00100010, 0x10100010, 0x01100010, 0x11100010,
    0x00010010, 0x10010010, 0x01010010, 0x11010010, 0x00110010, 0x10110010, 0x01110010, 0x11110010, 0x00001010,
    0x10001010, 0x01001010, 0x11001010, 0x00101010, 0x10101010, 0x01101010, 0x11101010, 0x00011010, 0x10011010,
    0x01011010, 0x11011010, 0x00111010, 0x10111010, 0x01111010, 0x11111010, 0x00000110, 0x10000110, 0x01000110,
    0x11000110, 0x00100110, 0x10100110, 0x01100110, 0x11100110, 0x00010110, 0x10010110, 0x01010110, 0x11010110,
    0x00110110, 0x10110110, 0x01110110, 0x11110110, 0x00001110, 0x10001110, 0x01001110, 0x11001110, 0x00101110,
    0x10101110, 0x01101110, 0x11101110, 0x00011110, 0x10011110, 0x01011110, 0x11011110, 0x00111110, 0x10111110,
    0x01111110, 0x11111110, 0x00000001, 0x10000001, 0x01000001, 0x11000001, 0x00100001, 0x10100001, 0x01100001,
    0x11100001, 0x00010001, 0x10010001, 0x01010001, 0x11010001, 0x00110001, 0x10110001, 0x01110001, 0x11110001,
    0x00001001, 0x10001001, 0x01001001, 0x11001001, 0x00101001, 0x10101001, 0x01101001, 0x11101001, 0x00011001,
    0x10011001, 0x01011001, 0x11011001, 0x00111001, 0x10111001, 0x01111001, 0x11111001, 0x00000101, 0x10000101,
    0x01000101, 0x11000101, 0x00100101, 0x10100101, 0x01100101, 0x11100101, 0x00010101, 0x10010101, 0x01010101,
    0x11010101, 0x00110101, 0x10110101, 0x01110101, 0x11110101, 0x00001101, 0x10001101, 0x01001101, 0x11001101,
    0x00101101, 0x10101101, 0x01101101, 0x11101101, 0x00011101, 0x10011101, 0x01011101, 0x11011101, 0x00111101,
    0x10111101, 0x01111101, 0x11111101, 0x00000011, 0x10000011, 0x01000011, 0x11000011, 0x00100011, 0x10100011,
    0x01100011, 0x11100011, 0x00010011, 0x10010011, 0x01010011, 0x11010011, 0x00110011, 0x10110011, 0x01110011,
    0x11110011, 0x00001011, 0x10001011, 0x01001011, 0x11001011, 0x00101011, 0x10101011, 0x01101011, 0x11101011,
    0x00011011, 0x10011011, 0x01011011, 0x11011011, 0x00111011, 0x10111011, 0x01111011, 0x11111011, 0x00000111,
    0x10000111, 0x01000111, 0x11000111, 0x00100111, 0x10100111, 0x01100111, 0x11100111, 0x00010111, 0x10010111,
    0x01010111, 0x11010111, 0x00110111, 0x10110111, 0x01110111, 0x11110111, 0x00001111, 0x10001111, 0x01001111,
    0x11001111, 0x00101111, 0x10101111, 0x01101111, 0x11101111, 0x00011111, 0x10011111, 0x01011111, 0x11011111,
    0x00111111, 0x10111111, 0x01111111, 0x11111111,
};

void func_02096610(Unk02096248 *printer, u8 tileWidth, u8 tileHeight, u32 *pixels) {
    printer->mUnk_14 = tileWidth;
    printer->mUnk_15 = tileHeight;
    printer->mUnk_16 = tileWidth << 3;
    printer->mUnk_18 = tileHeight << 3;
    printer->mUnk_08 = (tileWidth * tileHeight) << 5;
    if (pixels != NULL) {
        printer->mUnk_04 = pixels;
        printer->mUnk_0a = FALSE;
    } else {
        printer->mUnk_04 = (u32 *) func_020b20e8(printer->mUnk_08);
        printer->mUnk_0a = TRUE;
    }
}

#pragma thumb on

void func_02096608(Unk02096248 *printer, u8 textColor, u8 secondColor, u8 backColor) {
    printer->mUnk_11 = textColor;
    printer->mUnk_12 = secondColor;
    printer->mUnk_13 = backColor;
}

void func_020965f8(Unk02096248 *printer, u8 x, u8 y) {
    printer->mUnk_0b = x;
    printer->mUnk_0d = printer->mUnk_0b;
    printer->mUnk_0c = y;
    printer->mUnk_0e = printer->mUnk_0c;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020965f0(Unk02096248 *printer, u8 x, u8 y) {
    printer->mUnk_0b = x;
    printer->mUnk_0c = y;
}

#pragma thumb on

void func_020965e8(Unk02096248 *printer, u8 charSpacing, u8 lineSpacing) {
    printer->mUnk_0f = charSpacing;
    printer->mUnk_10 = lineSpacing;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void func_020965c8(Unk02096248 *printer, u16 *text) {
    if (text != NULL) {
        while (*text != 0) {
            func_0209654c(printer, *text);
            text++;
        }
    }
}

#pragma thumb on

void func_02096594(Unk02096248 *printer, u16 *text) {
    u16 width;

    if (text != NULL) {
        width = GetTextLineWidth(printer, text);
        if (width >= printer->mUnk_16) {
            printer->mUnk_0b = 0;
        } else {
            printer->mUnk_0b = (printer->mUnk_16 - width) / 2;
        }
        func_020965c8(printer, text);
    }
}

#pragma thumb on

void func_02096568(Unk02096248 *printer, u16 *text) {
    u16 width;

    if (text != NULL) {
        width = GetTextLineWidth(printer, text);
        if (width >= printer->mUnk_16) {
            printer->mUnk_0b = 0;
        } else {
            printer->mUnk_0b = printer->mUnk_16 - width;
        }
        func_020965c8(printer, text);
    }
}

#pragma thumb on

void func_0209654c(Unk02096248 *printer, s32 code) {
    if (code != NULL) {
        if (code == '\n') {
            func_020964f8(printer);
        } else {
            PrintCharWithWrap(printer, code);
        }
    }
}

#pragma thumb on

void func_02096524(Unk02096248 *printer) {
    vu32 fill = printer->mUnk_13 * 0x11111111;
    MIi_CpuClearFast(fill, printer->mUnk_04, printer->mUnk_08);
    printer->mUnk_0b = printer->mUnk_0d;
    printer->mUnk_0c = printer->mUnk_0e;
}

#pragma thumb on

void func_020964f8(Unk02096248 *printer) {
    printer->mUnk_0b = printer->mUnk_0d;
    if (printer->mUnk_0c + printer->mUnk_1b < printer->mUnk_18 - printer->mUnk_1b) {
        printer->mUnk_0c += printer->mUnk_1b + printer->mUnk_10;
    } else {
        printer->mUnk_1c = printer->mUnk_1b + printer->mUnk_10;
        func_020964d4(printer);
    }
}

#pragma thumb on

void func_020964d4(Unk02096248 *printer) {
    while (printer->mUnk_1c != 0) {
        ScrollTextUpOneRow(printer);
        printer->mUnk_1c--;
    }
}

u16 GetTextLineWidth(Unk02096248 *printer, u16 *text) {
    u16 width;
    if (text == NULL) {
        return 0;
    }
    width = 0;
    if (printer->mUnk_00 & 2) {
        for (; *text != 0 && *text != '\n'; text++) {
            width = width + (printer->mUnk_1a + printer->mUnk_0f);
        }
    } else {
        for (; *text != 0 && *text != '\n'; text++) {
            width = width + (printer->mUnk_0f + func_02096248(printer, *text));
        }
    }
    return width - printer->mUnk_0f;
}

#pragma thumb on

void func_02096468(Unk02096248 *printer, Unk02096248B *font) {
    printer->mUnk_20 = font;
    printer->mUnk_1a = printer->mUnk_20->mUnk_08;
    printer->mUnk_1b = printer->mUnk_20->mUnk_09;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void PrintCharWithWrap(Unk02096248 *printer, s32 code) {
    u8 width;

    if ((printer->mUnk_00 & 2) != 0) {
        width = printer->mUnk_1a;
    } else {
        width = printer->mUnk_0f + func_02096248(printer, code);
    }
    if (printer->mUnk_0b + width > printer->mUnk_16) {
        if ((printer->mUnk_00 & TEXT_PRINTER_NO_WRAP) != 0) {
            return;
        }
        func_020964f8(printer);
    }
    DrawTextGlyph(printer, code);
    printer->mUnk_0b = printer->mUnk_0b + (width + printer->mUnk_0f);
}

#pragma thumb on

// a glyph has two bit planes, each with its own color
void DrawTextGlyph(Unk02096248 *printer, s32 code) {
    u8 *glyph = GetGlyphImage(printer, code);
    s32 rows;
    s32 row;
    s32 i;
    s32 rowSkip;
    s32 shift = (printer->mUnk_0b & 7) * 4;
    s32 backShift = 32 - shift;
    row = printer->mUnk_0c & 7;
    u32 *dest = (u32 *) ((u8 *) printer->mUnk_04 +
                         (((printer->mUnk_0b >> 3) + (printer->mUnk_0c >> 3) * printer->mUnk_14) << 5) + row * 4);
    rowSkip = (printer->mUnk_14 - 1) << 3;
    rows = printer->mUnk_1b;
    s32 height = printer->mUnk_18;
    if (printer->mUnk_0c + rows >= height) {
        rows = height - printer->mUnk_0c;
    }
    for (i = 0; i < rows; i++) {
        u32 plane = gByteToNibbles[glyph[0]];
        u32 plane2 = gByteToNibbles[glyph[0x20]];
        u32 color = printer->mUnk_12 * plane2 + printer->mUnk_11 * plane;
        u32 mask = (plane2 + plane) * 15;
        dest[8] = (dest[8] & ~(mask >> backShift)) + (color >> backShift);
        dest[0] = (dest[0] & ~(mask << shift)) + (color << shift);
        plane = gByteToNibbles[glyph[1]];
        plane2 = gByteToNibbles[glyph[0x21]];
        color = printer->mUnk_12 * plane2 + printer->mUnk_11 * plane;
        mask = (plane2 + plane) * 15;
        dest[16] = (dest[16] & ~(mask >> backShift)) + (color >> backShift);
        dest[8] = (dest[8] & ~(mask << shift)) + (color << shift);
        glyph += 2;
        row++;
        dest++;
        if ((row & 7) == 0) {
            dest += rowSkip;
        }
    }
}

#pragma thumb on

void ScrollTextUpOneRow(Unk02096248 *printer) {
    u32 *row = printer->mUnk_04;
    s32 count = printer->mUnk_14 * (printer->mUnk_15 - 1);
    s32 i;
    s32 j;
    for (i = 0; i < count; i++) {
        for (j = 0; j < 7; j++) {
            row[j] = row[j + 1];
        }
        row[7] = row[printer->mUnk_14 << 3];
        row += 8;
    }
    u32 fill = printer->mUnk_13 * 0x11111111;
    s32 col;
    s32 line;
    for (col = 0; col < printer->mUnk_14; col++) {
        for (line = 0; line < 7; line++) {
            row[line] = row[line + 1];
        }
        row[7] = fill;
        row += 8;
    }
}

u8 *GetGlyphImage(Unk02096248 *printer, s32 code) {
    Unk02096248B *font = printer->mUnk_20;
    if (code < 32) {
        return font->mUnk_00;
    }
    return font->mUnk_00 + ((code - 32) << 6);
}

u8 func_02096248(Unk02096248 *printer, s32 code) {
    Unk02096248B *font = printer->mUnk_20;
    if (code < 32) {
        return 0;
    }
    u8 width = (font->mUnk_04 + code)[-32];
    if (width == 0) {
        width = 3;
    }
    return width;
}

#pragma thumb off
#pragma thumb on
