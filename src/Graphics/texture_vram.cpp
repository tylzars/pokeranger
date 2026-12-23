#include "Graphics/texture_vram.h"
#include "Graphics/texture_vram_mgr.h"
#include "Mode/sound_mgr_and_game.h"

#pragma thumb off

void InitVramRef(VramRef *ref, HeapBlock *block) {
    ref->mBlock = block;
    ref->mRefCount = 0;
    ref->mNext = NULL;
    ref->mPrev = NULL;
    ref->mSource = NULL;
}

u32 AddVramRefUse(VramRef *ref) {
    if (ref->mRefCount < 0xffff) {
        ref->mRefCount = ref->mRefCount + 1;
    }
    return ref->mRefCount;
}

u32 RemoveVramRefUse(VramRef *ref) {
    if (ref->mRefCount != 0) {
        ref->mRefCount = ref->mRefCount - 1;
    }
    return ref->mRefCount;
}

TextureVram::TextureVram() {
    mFlags = 0;
    mTexture = NULL;
    mPalette = NULL;
    mFlags = mFlags | TEXTURE_VRAM_FROM_START;
}
#pragma thumb on

#pragma thumb off

TextureVram::~TextureVram() {
    ReleaseTextureVram(this);
}
#pragma thumb on

#pragma thumb off

void ReleaseTextureVram(TextureVram *handle) {
    ReleaseVramTexture(handle);
    ReleaseVramPalette(handle);
}
#pragma thumb on

#pragma thumb off

void ReleaseVramTexture(TextureVram *handle) {
    if (handle->mTexture == NULL) {
        return;
    }
    if (RemoveVramRefUse(handle->mTexture) == 0) {
        ReleaseTextureRef(gTextureVramMgr, handle->mTexture);
    }
    handle->mTexture = NULL;
    handle->mFlags &= ~TEXTURE_VRAM_TEXTURE_UPLOADED;
}
#pragma thumb on

#pragma thumb off

void ReleaseVramPalette(TextureVram *handle) {
    if (handle->mPalette == NULL) {
        return;
    }
    if (RemoveVramRefUse(handle->mPalette) == 0) {
        ReleasePaletteRef(gTextureVramMgr, handle->mPalette);
    }
    handle->mPalette = NULL;
    handle->mFlags &= ~TEXTURE_VRAM_PALETTE_UPLOADED;
}
#pragma thumb on

#pragma thumb off

u32 GetVramTextureOffset(TextureVram *handle) {
    VramRef *ref = handle->mTexture;
    if (ref != NULL) {
        return ref->mBlock->mStart;
    }
    return 0;
}

u32 GetVramPaletteOffset(TextureVram *handle) {
    VramRef *ref = handle->mPalette;
    if (ref != NULL) {
        return ref->mBlock->mStart;
    }
    return 0;
}
#pragma thumb on

#pragma thumb off

BOOL AllocTextureVram(TextureVram *handle, u32 textureSize, u32 paletteSize) {
    VramRef *ref;
    if ((handle->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (paletteSize > 0x80) {
            paletteSize = 0x80;
        }
    }
    ReleaseTextureVram(handle);
    if (textureSize != 0 && handle->mTexture == NULL) {
        if ((handle->mFlags & TEXTURE_VRAM_FROM_START) != 0) {
            ref = AllocTextureRefFromStart(gTextureVramMgr, textureSize);
        } else {
            ref = AllocTextureRefFromEnd(gTextureVramMgr, textureSize);
        }
        if (ref == NULL) {
            return FALSE;
        }
        handle->mTexture = ref;
        AddVramRefUse(ref);
    }
    if (paletteSize != 0 && handle->mPalette == NULL) {
        if ((handle->mFlags & TEXTURE_VRAM_FROM_START) != 0) {
            ref = AllocPaletteRefFromStart(gTextureVramMgr, paletteSize);
        } else {
            ref = AllocPaletteRefFromEnd(gTextureVramMgr, paletteSize);
        }
        if (ref == NULL) {
            return FALSE;
        }
        handle->mPalette = ref;
        AddVramRefUse(ref);
    }
    handle->mFlags |= TEXTURE_VRAM_RESERVED;
    return TRUE;
}
#pragma thumb on
