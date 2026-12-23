#include "main/code_02005450.h"
#include "main/code_02006fb8.h"
#include "main/code_020b62ac.h"

#pragma thumb on

// Texture memory sized for the largest of the ObjDesc entries.
void AllocBillboardDescTexture(Billboard *billboard, ObjDescEntry **entries, s32 count, s32 streamed) {
    u32 textureSize = 0;
    u32 paletteSize = 0;
    s32 entryIndex;
    if (streamed != 0) {
        for (entryIndex = 0; entryIndex < count; entryIndex++) {
            ObjDescEntry *entry = entries[entryIndex];
            if (entry != NULL) {
                u32 entryTextureSize = entry->mCells->mSize << 5;
                u32 entryPaletteSize = entry->mPalette->mSize;
                if (textureSize < entryTextureSize) {
                    textureSize = entryTextureSize;
                }
                if (paletteSize < entryPaletteSize) {
                    paletteSize = entryPaletteSize;
                }
            }
        }
        AllocTextureVram(GetBillboardTexture(*billboard), textureSize, paletteSize);
        billboard->mDrawFlags |= BILLBOARD_FLAG_STREAM_CHARS;
    } else {
        for (entryIndex = 0; entryIndex < count; entryIndex++) {
            ObjDescEntry *entry = entries[entryIndex];
            if (entry != NULL) {
                u32 entryTextureSize = entry->mTextures->mSize;
                u32 entryPaletteSize = entry->mPalette->mSize;
                if (textureSize < entryTextureSize) {
                    textureSize = entryTextureSize;
                }
                if (paletteSize < entryPaletteSize) {
                    paletteSize = entryPaletteSize;
                }
            }
        }
        AllocTextureVram(GetBillboardTexture(*billboard), textureSize, paletteSize);
    }
}
