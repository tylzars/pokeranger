#pragma once

#include "types.h"

#define TEXTURE_VRAM_FROM_START 1
#define TEXTURE_VRAM_RESERVED 2
#define TEXTURE_VRAM_PALETTE_UPLOADED 8
#define TEXTURE_VRAM_UPLOAD_NOW 0x10
#define TEXTURE_VRAM_LARGE_PALETTE 0x20
#define TEXTURE_VRAM_TEXTURE_UPLOADED 4
struct HeapBlock;
struct VramRef;

// Texture and palette VRAM held by one user.
struct TextureVram {
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ VramRef *mTexture;
    /* 0x08 */ VramRef *mPalette;
};

void ConstructTextureVram(TextureVram *handle);
TextureVram *DestructTextureVram(TextureVram *handle);
u32 RemoveVramRefUse(VramRef *ref);
u32 AddVramRefUse(VramRef *ref);
void InitVramRef(VramRef *ref, HeapBlock *block);

u32 AllocTextureVram(TextureVram *handle, u32 textureSize, u32 paletteSize);

struct Unk020b63a0 : TextureVram {};

struct Unk020b63a0C : Unk020b63a0 {
    Unk020b63a0C();
    ~Unk020b63a0C();
};

u32 GetVramPaletteOffset(Unk020b63a0 *handle);
u32 GetVramTextureOffset(Unk020b63a0 *handle);

void ReleaseVramPalette(TextureVram *handle);

void ReleaseVramTexture(TextureVram *handle);
