#pragma once

#include "types.h"
#include "Graphics/texture_vram.h"

#define TEXTURE_FORMAT_TWO_PART 5

struct TexturePiece {
    /* 00 */ const u32 *mData;
    /* 04 */ u16 mSize;
    /* 06 */ u16 mOffset;
};

struct VramRef;

extern u32 GXi_DmaId;

void UploadOrQueueTexture(TextureVram *handle, VramRef *ref, s32 format, const void *texels, u32 size,
                          TexturePiece *pieces, s32 indexSize);

u32 UploadAllocatedPalette(TextureVram *handle, const void *source, u32 size);

u32 UploadAllocatedTexture(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                           s32 indexSize);

u32 UploadSharedPaletteFromEnd(TextureVram *handle, const void *source, u32 size);

struct TexturePiece;

u32 UploadSharedTextureFromEnd(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                               s32 indexSize);

u32 UploadSharedPaletteFromStart(TextureVram *handle, const void *source, u32 size);

u32 UploadSharedTextureFromStart(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                                 s32 indexSize);

u32 UploadVramPalette(TextureVram *handle, const void *source, u32 size);

u32 UploadVramTexture(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                      s32 indexSize);

void UploadOrQueuePalette(TextureVram *handle, VramRef *ref, const void *source, u32 size);
