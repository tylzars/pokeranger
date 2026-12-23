#include "Graphics/vram_upload.h"
#include "Graphics/texture_upload_or_queue.h"
#include "Graphics/texture_vram_mgr.h"
#include "Graphics/call_queue.h"
#include "Menu/menu_screens.h"
#include "texture_and_clear_image_loading.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "Menu/hp_gauge.h"
#include "Graphics/texture_vram.h"
#include "Mode/sound_mgr_and_game.h"

#pragma thumb off

#pragma optimize_for_size off

void UploadOrQueueTexture(TextureVram *handle, VramRef *ref, s32 format, const void *texels, u32 size,
                          TexturePiece *pieces, s32 indexSize) {
    u32 address = ref->mBlock->mStart;
    if (!(handle->mFlags & TEXTURE_VRAM_UPLOAD_NOW)) {
        gCallQueue->QueueCall(QUEUED_CALL_START_TEXTURE_UPLOAD);
        if (format == TEXTURE_FORMAT_TWO_PART) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE, texels, address, size);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE, pieces, (address >> 1) + 0x20000, indexSize);
        } else if (pieces != NULL) {
            do {
                gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE, pieces->mData, address + pieces->mOffset,
                                               pieces->mSize);
                if (pieces->mSize + pieces->mOffset >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE, texels, address, size);
        }
        gCallQueue->QueueCall(QUEUED_CALL_FINISH_TEXTURE_UPLOAD);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTex();
        if (format == TEXTURE_FORMAT_TWO_PART) {
            GX_LoadTex(texels, address, size);
            GX_LoadTex(pieces, (address >> 1) + 0x20000, indexSize);
        } else if (pieces != NULL) {
            do {
                GX_LoadTex(pieces->mData, address + pieces->mOffset, pieces->mSize);
                if (pieces->mSize + pieces->mOffset >= size) {
                    break;
                }
                pieces++;
            } while (1);
        } else {
            GX_LoadTex(texels, address, size);
        }
        GX_EndLoadTex();
        handle->mFlags |= TEXTURE_VRAM_TEXTURE_UPLOADED;
    }
}

#pragma optimize_for_size off

void UploadOrQueuePalette(TextureVram *handle, VramRef *ref, const void *source, u32 size) {
    u32 address;
    if ((handle->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (size > 0x80) {
            size = 0x80;
        }
    }
    address = ref->mBlock->mStart;
    if ((handle->mFlags & TEXTURE_VRAM_UPLOAD_NOW) == 0) {
        gCallQueue->QueueCall(QUEUED_CALL_START_TEXTURE_PALETTE_UPLOAD);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_TEXTURE_PALETTE, source, address, size);
        gCallQueue->QueueCall(QUEUED_CALL_FINISH_TEXTURE_PALETTE_UPLOAD);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTexPltt();
        LoadTexPltt(source, address, size);
        EndLoadTexPltt();
        handle->mFlags |= TEXTURE_VRAM_PALETTE_UPLOADED;
    }
}

#pragma thumb on

#pragma optimize_for_size off

#pragma thumb off

u32 UploadVramTexture(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                      s32 indexSize) {
    if ((handle->mFlags & TEXTURE_VRAM_RESERVED) != 0) {
        return UploadAllocatedTexture(handle, format, texels, size, pieces, indexSize);
    } else if ((handle->mFlags & TEXTURE_VRAM_FROM_START) != 0) {
        return UploadSharedTextureFromStart(handle, format, texels, size, pieces, indexSize);
    } else {
        return UploadSharedTextureFromEnd(handle, format, texels, size, pieces, indexSize);
    }
}

#pragma optimize_for_size off

u32 UploadVramPalette(TextureVram *handle, const void *source, u32 size) {
    u32 flags = handle->mFlags;

    if ((flags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (size > 0x80) {
            size = 0x80;
        }
    }
    if ((flags & TEXTURE_VRAM_RESERVED) != 0) {
        return UploadAllocatedPalette(handle, source, size);
    }
    if ((flags & TEXTURE_VRAM_FROM_START) != 0) {
        return UploadSharedPaletteFromStart(handle, source, size);
    }
    return UploadSharedPaletteFromEnd(handle, source, size);
}

#pragma optimize_for_size off

static inline VramRef *FindTextureRefForward(TextureVramMgr *const *manager, const void *source) {
    VramRef *ref = (*manager)->mTextureRefs;
    if (ref != NULL) {
        do {
            if (ref->mSource == source) {
                break;
            }
            ref = ref->mNext;
        } while (ref != NULL);
    }
    return ref;
}

u32 UploadSharedTextureFromStart(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                                 s32 indexSize) {
    VramRef *ref;
    ReleaseVramTexture(handle);
    ref = FindTextureRefForward(&gTextureVramMgr, texels);
    if (ref == NULL) {
        ref = AllocTextureRefFromStart(gTextureVramMgr, size);
        if (ref == NULL) {
            return 0;
        }
        UploadOrQueueTexture(handle, ref, format, texels, size, pieces, indexSize);
    }
    ref->mSource = texels;
    AddVramRefUse(ref);
    handle->mTexture = ref;
    return ref->mBlock->mStart;
}

#pragma thumb on

#pragma optimize_for_size off

#pragma thumb off

static inline VramRef *FindPaletteRefForward(TextureVramMgr *const *manager, const void *source) {
    VramRef *ref = (*manager)->mPaletteRefs;
    if (ref != NULL) {
        do {
            if (ref->mSource == source) {
                break;
            }
            ref = ref->mNext;
        } while (ref != NULL);
    }
    return ref;
}

u32 UploadSharedPaletteFromStart(TextureVram *handle, const void *source, u32 size) {
    VramRef *ref;
    if ((handle->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (size > 0x80) {
            size = 0x80;
        }
    }
    ReleaseVramPalette(handle);
    ref = FindPaletteRefForward(&gTextureVramMgr, source);
    if (ref == NULL) {
        ref = AllocPaletteRefFromStart(gTextureVramMgr, size);
        if (ref == NULL) {
            return 0;
        }
        UploadOrQueuePalette(handle, ref, source, size);
    }
    ref->mSource = source;
    AddVramRefUse(ref);
    handle->mPalette = ref;
    return ref->mBlock->mStart;
}

#pragma optimize_for_size off

// The head ref has no mPrev, so only the newest ref is compared.
static inline VramRef *FindTextureRefBackward(TextureVramMgr *const *manager, const void *source) {
    VramRef *ref = (*manager)->mTextureRefs;
    if (ref != NULL) {
        do {
            if (ref->mSource == source) {
                break;
            }
            ref = ref->mPrev;
        } while (ref != NULL);
    }
    return ref;
}

u32 UploadSharedTextureFromEnd(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                               s32 indexSize) {
    VramRef *ref;
    ReleaseVramTexture(handle);
    ref = FindTextureRefBackward(&gTextureVramMgr, texels);
    if (ref == NULL) {
        ref = AllocTextureRefFromEnd(gTextureVramMgr, size);
        if (ref == NULL) {
            return 0;
        }
        UploadOrQueueTexture(handle, ref, format, texels, size, pieces, indexSize);
    }
    ref->mSource = texels;
    AddVramRefUse(ref);
    handle->mTexture = ref;
    return ref->mBlock->mStart;
}

#pragma thumb on

#pragma optimize_for_size off

#pragma thumb off

// The head ref has no mPrev, so only the newest ref is compared.
static inline VramRef *FindPaletteRefBackward(TextureVramMgr *const *manager, const void *source) {
    VramRef *ref = (*manager)->mPaletteRefs;
    if (ref != NULL) {
        do {
            if (ref->mSource == source) {
                break;
            }
            ref = ref->mPrev;
        } while (ref != NULL);
    }
    return ref;
}

u32 UploadSharedPaletteFromEnd(TextureVram *handle, const void *source, u32 size) {
    VramRef *ref;
    if ((handle->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (size > 0x80) {
            size = 0x80;
        }
    }
    ReleaseVramPalette(handle);
    ref = FindPaletteRefBackward(&gTextureVramMgr, source);
    if (ref == NULL) {
        ref = AllocPaletteRefFromEnd(gTextureVramMgr, size);
        if (ref == NULL) {
            return 0;
        }
        UploadOrQueuePalette(handle, ref, source, size);
    }
    ref->mSource = source;
    AddVramRefUse(ref);
    handle->mPalette = ref;
    return ref->mBlock->mStart;
}

#pragma thumb on

#pragma optimize_for_size off

#pragma thumb off

u32 UploadAllocatedTexture(TextureVram *handle, s32 format, const void *texels, u32 size, TexturePiece *pieces,
                           s32 indexSize) {
    VramRef *ref = handle->mTexture;
    if (ref == NULL) {
        return 0;
    }
    UploadOrQueueTexture(handle, ref, format, texels, size, pieces, indexSize);
    return ref->mBlock->mStart;
}

u32 UploadAllocatedPalette(TextureVram *handle, const void *source, u32 size) {
    if ((handle->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (size > 0x80) {
            size = 0x80;
        }
    }
    VramRef *ref = handle->mPalette;
    if (ref == NULL) {
        return 0;
    }
    UploadOrQueuePalette(handle, ref, source, size);
    return ref->mBlock->mStart;
}

#pragma thumb on
