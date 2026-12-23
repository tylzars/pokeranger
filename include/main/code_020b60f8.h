#pragma once

#include "types.h"
#include "main/code_020b62ac.h"
#define TEXTURE_FORMAT_TWO_PART 5

struct TexturePiece {
    /* 00 */ const void *mData;
    /* 04 */ u16 mSize;
    /* 06 */ u16 mOffset;
};

struct VramRef;

struct Unk020b60f8 : TextureVram {};

extern u32 GXi_DmaId;

void UploadOrQueueTexture(TextureVram *handle, VramRef *ref, s32 format, const void *texels, u32 size,
                          TexturePiece *pieces, s32 indexSize);
