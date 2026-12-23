#include "main/code_020b5bec.h"
#include "main/code_020b5504.h"
#include "main/code_020621d8.h"
#include "main/code_020b6508.h"
#include "code_020c833c.h"
#include "code_020c52ec.h"
#include "main/code_020b62ac.h"
#include "main/code_020b60f8.h"
#include "main/code_02001184.h"

#pragma thumb off
#pragma optimize_for_size off

void func_020b603c(TextureVram *a, VramRef *b, const void *c, u32 d) {
    u32 e;
    if ((a->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (d > 0x80) {
            d = 0x80;
        }
    }
    e = b->mBlock->mStart;
    if ((a->mFlags & TEXTURE_VRAM_UPLOAD_NOW) == 0) {
        func_020b6750(data_020f5008, 0x88);
        func_020b6674(data_020f5008, 0x89, (s32) c, e, d);
        func_020b6750(data_020f5008, 0x8a);
    } else {
        MI_WaitDma(GXi_DmaId);
        GX_BeginLoadTexPltt();
        LoadTexPltt(c, e, d);
        EndLoadTexPltt();
        a->mFlags |= TEXTURE_VRAM_PALETTE_UPLOADED;
    }
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5fcc(TextureVram *a, s32 b, const void *c, u32 d, TexturePiece *e, s32 f) {
    if ((a->mFlags & TEXTURE_VRAM_RESERVED) != 0) {
        return func_020b5c34(a, b, c, d, e, f);
    } else if ((a->mFlags & TEXTURE_VRAM_FROM_START) != 0) {
        return func_020b5ec0(a, b, c, d, e, f);
    } else {
        return func_020b5d48(a, b, c, d, e, f);
    }
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

u32 func_020b5f7c(TextureVram *a, const void *b, u32 c) {
    u32 d = a->mFlags;

    if ((d & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    if ((d & TEXTURE_VRAM_RESERVED) != 0) {
        return func_020b5bec(a, b, c);
    }
    if ((d & TEXTURE_VRAM_FROM_START) != 0) {
        return func_020b5e04(a, b, c);
    }
    return func_020b5c8c(a, b, c);
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

static inline VramRef *func_020b5ec0_inline(TextureVramMgr *const *l, const void *b) {
    VramRef *n = (*l)->mTextureRefs;
    if (n != 0) {
        do {
            if (n->mSource == b) {
                break;
            }
            n = n->mNext;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5ec0(TextureVram *a, s32 b, const void *c, u32 d, TexturePiece *e, s32 f) {
    VramRef *n;
    ReleaseVramTexture(a);
    n = func_020b5ec0_inline(&gTextureVramMgr, c);
    if (n == 0) {
        n = AllocTextureRefFromStart(gTextureVramMgr, d);
        if (n == 0) {
            return 0;
        }
        UploadOrQueueTexture(a, n, b, c, d, e, f);
    }
    n->mSource = c;
    AddVramRefUse(n);
    a->mTexture = n;
    return n->mBlock->mStart;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline VramRef *func_020b5e04_inline(TextureVramMgr *const *l, const void *b) {
    VramRef *n = (*l)->mPaletteRefs;
    if (n != 0) {
        do {
            if (n->mSource == b) {
                break;
            }
            n = n->mNext;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5e04(TextureVram *a, const void *b, u32 c) {
    VramRef *n;
    if ((a->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    ReleaseVramPalette(a);
    n = func_020b5e04_inline(&gTextureVramMgr, b);
    if (n == 0) {
        n = AllocPaletteRefFromStart(gTextureVramMgr, c);
        if (n == 0) {
            return 0;
        }
        func_020b603c(a, n, b, c);
    }
    n->mSource = b;
    AddVramRefUse(n);
    a->mPalette = n;
    return n->mBlock->mStart;
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

static inline VramRef *func_020b5d48_inline(TextureVramMgr *const *l, const void *b) {
    VramRef *n = (*l)->mTextureRefs;
    if (n != 0) {
        do {
            if (n->mSource == b) {
                break;
            }
            n = n->mPrev;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5d48(TextureVram *a, s32 b, const void *c, u32 d, TexturePiece *e, s32 f) {
    VramRef *n;
    ReleaseVramTexture(a);
    n = func_020b5d48_inline(&gTextureVramMgr, c);
    if (n == 0) {
        n = AllocTextureRefFromEnd(gTextureVramMgr, d);
        if (n == 0) {
            return 0;
        }
        UploadOrQueueTexture(a, n, b, c, d, e, f);
    }
    n->mSource = c;
    AddVramRefUse(n);
    a->mTexture = n;
    return n->mBlock->mStart;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

static inline VramRef *func_020b5c8c_inline(TextureVramMgr *const *l, const void *b) {
    VramRef *n = (*l)->mPaletteRefs;
    if (n != 0) {
        do {
            if (n->mSource == b) {
                break;
            }
            n = n->mPrev;
        } while (n != 0);
    }
    return n;
}

u32 func_020b5c8c(TextureVram *a, const void *b, u32 c) {
    VramRef *n;
    if ((a->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    ReleaseVramPalette(a);
    n = func_020b5c8c_inline(&gTextureVramMgr, b);
    if (n == 0) {
        n = AllocPaletteRefFromEnd(gTextureVramMgr, c);
        if (n == 0) {
            return 0;
        }
        func_020b603c(a, n, b, c);
    }
    n->mSource = b;
    AddVramRefUse(n);
    a->mPalette = n;
    return n->mBlock->mStart;
}
#pragma thumb on

#pragma optimize_for_size off
#pragma thumb off

u32 func_020b5c34(TextureVram *a, s32 b, const void *c, u32 d, TexturePiece *e, s32 f) {
    VramRef *g = a->mTexture;
    if (g == 0) {
        return 0;
    }
    UploadOrQueueTexture(a, g, b, c, d, e, f);
    return g->mBlock->mStart;
}
#pragma thumb on

#pragma thumb off

u32 func_020b5bec(TextureVram *a, const void *b, u32 c) {
    if ((a->mFlags & TEXTURE_VRAM_LARGE_PALETTE) == 0) {
        if (c > 0x80) {
            c = 0x80;
        }
    }
    VramRef *d = a->mPalette;
    if (d == 0) {
        return 0;
    }
    func_020b603c(a, d, b, c);
    return d->mBlock->mStart;
}
#pragma thumb on
