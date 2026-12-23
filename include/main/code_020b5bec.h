#pragma once

#include "types.h"
#include "main/code_020b60f8.h"
#include "main/code_020b62ac.h"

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
