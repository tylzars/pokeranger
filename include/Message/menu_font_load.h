#pragma once

#include "Message/msg_window_and_mgr.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "Memory/startup_memory_and_devices.h"

static FontTableRow gMenuFontTable[1] = {{0, "font10x11.dat", "ptbl10x11.dat", 10, 14}};

// Loads the glyphs and widths of a font.
static inline FontData *CreateFont(FontTableRow *fontRow) {
    CompressibleFile file;
    u32 size;
    const char *glyphFileName;
    const char *widthFileName;
    FontData *font = new FontData;
    if (font != NULL) {
        u8 glyphHeight = fontRow->mGlyphHeight;
        widthFileName = fontRow->mWidthFileName;
        glyphFileName = fontRow->mGlyphFileName;
        font->mCellWidth = fontRow->mCellWidth;
        font->mGlyphHeight = glyphHeight;
        InitAndOpenFile(&file, glyphFileName);
        size = GetFileDataSize(&file);
        font->mGlyphs = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mGlyphs, 0);
        DC_FlushRange(font->mGlyphs, size);
        OpenCompressibleFile(&file, widthFileName);
        size = GetFileDataSize(&file);
        font->mWidths = (u8 *) AllocBlock(size);
        ReadFileData(&file, font->mWidths, 0);
        DC_FlushRange(font->mWidths, size);
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
    return font;
}

// Gives a font, loaded at its first use.
static inline FontHolder *LoadFont(s32 fontId) {
    FontHolder *holder;
    FontTableRow *fontRow;
    s32 i;
    holder = &gFontHolder[fontId];
    if (holder->mFont == NULL) {
        fontRow = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            if (fontId == gMenuFontTable[i].mId) {
                fontRow = &gMenuFontTable[i];
                break;
            }
        }
        holder->mFont = CreateFont(fontRow);
    }
    return holder;
}
