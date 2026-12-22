#include "code_020c52ec.h"
#include "code_020c2540.h"
#include "code_020c833c.h"
#include "code_020c2678.h"
#include "code_020c26b0.h"
#include "code_020c273c.h"
#include "code_020c2910.h"
#include "code_020c2b08.h"

extern u32 sTexLCDCBlk1;
extern u32 sTexLCDCBlk2;
extern Unk020c5678 gTextureBlockTable[16];
extern u32 sTex;
extern u32 gTextureLoadBankMask;
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GX_BeginLoadTex(void) {
    s32 r = GX_ResetBankForTex();

    gTextureLoadBankMask = r;
    sTexLCDCBlk1 = gTextureBlockTable[r].mUnk_00 << 12;
    sTex = gTextureBlockTable[r].mUnk_02 << 12;
    sTexLCDCBlk2 = gTextureBlockTable[r].mUnk_04 << 12;
}

void GX_LoadTex(const void *src, u32 offset, u32 size) {
    u32 e;
    u32 f;
    u8 *d = (u8 *) sTex;

    if (d == 0) {
        f = sTexLCDCBlk1 + offset;
    } else {
        e = sTexLCDCBlk2;
        if (offset + size < e) {
            f = sTexLCDCBlk1 + offset;
        } else if (offset >= e) {
            f = (u32) d + offset - e;
        } else {
            u32 n = e - offset;

            f = sTexLCDCBlk1 + offset;
            if (GXi_DmaId != -1 && n > 0x30) {
                MI_DmaCopy32(GXi_DmaId, src, (void *) f, n);
            } else {
                MIi_CpuCopy32(src, (void *) f, n);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, src + n, d, size - n, 0, 0);
            } else {
                MIi_CpuCopy32(src + n, d, size - n);
            }
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) f, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) f, size);
    }
}

void GX_EndLoadTex(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTex(gTextureLoadBankMask);
    sTexLCDCBlk2 = 0;
    sTex = 0;
    sTexLCDCBlk1 = 0;
    gTextureLoadBankMask = 0;
}

extern u32 GXi_DmaId;
extern u16 gTexturePaletteBaseTable[];
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void func_020c5604(s32 a, const void *b, u32 c, u32 d) {
    u32 e = gTexturePaletteBaseTable[a >> 4] << 12;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, b, (void *) (e + c), d, 0, 0);
    } else {
        MIi_CpuCopy32(b, (void *) (e + c), d);
    }
}

extern u32 gTexturePaletteLoadBankMask;
extern u16 gTexturePaletteBaseTable[];

void GX_BeginLoadTexPltt(void) {
    s32 r = GX_ResetBankForTexPltt();

    gTexturePaletteLoadBankMask = r;
    sTexPltt = gTexturePaletteBaseTable[r >> 4] << 12;
}

extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void func_020c54f0(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(gTexturePaletteLoadBankMask);
    gTexturePaletteLoadBankMask = 0;
    sTexPltt = 0;
}

void func_020c5548(const void *src, u32 offset, u32 size) {
    u32 d = sTexPltt + offset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) d, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(src, (void *) d, size);
}

extern u32 gClearImageLoadBankMask;
extern u8 *gClearImageLoadBase;
extern u32 GXi_DmaId;
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);

void GX_BeginLoadClearImage(void) {
    u32 mask = GX_ResetBankForClearImage();
    gClearImageLoadBankMask = mask;
    switch (mask) {
        case VRAM_BANK_B:
        case VRAM_BANK_A | VRAM_BANK_B:
            gClearImageLoadBase = (u8 *) 0x6800000;
            break;
        case VRAM_BANK_D:
        case VRAM_BANK_C | VRAM_BANK_D:
            gClearImageLoadBase = (u8 *) 0x6840000;
            break;
        case VRAM_BANK_A:
            gClearImageLoadBase = (u8 *) 0x67e0000;
            break;
        case VRAM_BANK_C:
            gClearImageLoadBase = (u8 *) 0x6820000;
            break;
    }
}

void GX_LoadClearImageColor(const void *src, u32 size) {
    u8 *dest = gClearImageLoadBase;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, dest, size);
    }
}

void GX_LoadClearImageDepth(const void *src, u32 size) {
    u8 *dest = gClearImageLoadBase + 0x20000;
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, dest, size);
    }
}

extern u32 GXi_DmaId;
extern u32 gClearImageLoadBankMask;
extern u8 *gClearImageLoadBase;

void func_020c52ec(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForClearImage(gClearImageLoadBankMask);
    gClearImageLoadBankMask = 0;
    gClearImageLoadBase = 0;
}
