#include "texture_and_clear_image_loading.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "display_mode_and_brightness.h"
#include "cpu_copy_fill.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "background_screen_and_character_addresses.h"

void LoadTexToBank(s32 bankMask, const void *src, u32 offset, u32 size) {
    u32 firstBlock = gTextureBlockTable[bankMask].mFirstBlock << 12;
    u32 secondBlock = gTextureBlockTable[bankMask].mSecondBlock << 12;
    u32 firstSize = gTextureBlockTable[bankMask].mFirstSize << 12;
    u32 dest;
    u32 headSize;

    if (secondBlock == 0) {
        dest = firstBlock + offset;
    } else if (offset + size < firstSize) {
        dest = firstBlock + offset;
    } else if (offset >= firstSize) {
        dest = secondBlock + offset - firstSize;
    } else {
        headSize = firstSize - offset;
        dest = firstBlock + offset;
        if (GXi_DmaId != -1 && headSize > 0x30) {
            MI_DmaCopy32(GXi_DmaId, src, (void *) dest, headSize);
        } else {
            MIi_CpuCopy32(src, (void *) dest, headSize);
        }
        if (GXi_DmaId != -1) {
            MI_DmaCopy32Async(GXi_DmaId, src + headSize, (void *) secondBlock, size - headSize, 0, 0);
        } else {
            MIi_CpuCopy32(src + headSize, (void *) secondBlock, size - headSize);
        }
        return;
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}

static u32 gTexturePaletteLoadBankMask;
static u32 sTexPltt;
static u32 sTexLCDCBlk1;
static u32 sTexLCDCBlk2;
static u32 gClearImageLoadBankMask;
static u8 *gClearImageLoadBase;
static u32 gTextureLoadBankMask;
static u32 sTex;

static const u16 gTexturePaletteBaseTable[8] = {0, 0x6880, 0x6890, 0x6880, 0x6894, 0, 0x6890, 0x6880};

const TextureBlockLayout gTextureBlockTable[16] = {
    {0, 0, 0},      {0x6800, 0, 0},         {0x6820, 0, 0},         {0x6800, 0, 0},
    {0x6840, 0, 0}, {0x6800, 0x6840, 0x20}, {0x6820, 0, 0},         {0x6800, 0, 0},
    {0x6860, 0, 0}, {0x6800, 0x6860, 0x20}, {0x6820, 0x6860, 0x20}, {0x6800, 0x6860, 0x40},
    {0x6840, 0, 0}, {0x6800, 0x6840, 0x20}, {0x6820, 0, 0},         {0x6800, 0, 0},
};

void GX_BeginLoadTex(void) {
    s32 bankMask = GX_ResetBankForTex();

    gTextureLoadBankMask = bankMask;
    sTexLCDCBlk1 = gTextureBlockTable[bankMask].mFirstBlock << 12;
    sTex = gTextureBlockTable[bankMask].mSecondBlock << 12;
    sTexLCDCBlk2 = gTextureBlockTable[bankMask].mFirstSize << 12;
}

void GX_LoadTex(const void *src, u32 offset, u32 size) {
    u32 firstSize;
    u32 dest;
    u8 *secondBlock = (u8 *) sTex;

    if (secondBlock == 0) {
        dest = sTexLCDCBlk1 + offset;
    } else {
        firstSize = sTexLCDCBlk2;
        if (offset + size < firstSize) {
            dest = sTexLCDCBlk1 + offset;
        } else if (offset >= firstSize) {
            dest = (u32) secondBlock + offset - firstSize;
        } else {
            u32 headSize = firstSize - offset;

            dest = sTexLCDCBlk1 + offset;
            if (GXi_DmaId != -1 && headSize > 0x30) {
                MI_DmaCopy32(GXi_DmaId, src, (void *) dest, headSize);
            } else {
                MIi_CpuCopy32(src, (void *) dest, headSize);
            }
            if (GXi_DmaId != -1) {
                MI_DmaCopy32Async(GXi_DmaId, src + headSize, secondBlock, size - headSize, 0, 0);
            } else {
                MIi_CpuCopy32(src + headSize, secondBlock, size - headSize);
            }
            return;
        }
    }
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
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

void LoadTexPlttToBank(s32 bankMask, const void *src, u32 offset, u32 size) {
    u32 base = gTexturePaletteBaseTable[bankMask >> 4] << 12;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (base + offset), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}

void GX_BeginLoadTexPltt(void) {
    s32 bankMask = GX_ResetBankForTexPltt();

    gTexturePaletteLoadBankMask = bankMask;
    sTexPltt = gTexturePaletteBaseTable[bankMask >> 4] << 12;
}

void LoadTexPltt(const void *src, u32 offset, u32 size) {
    u32 dest = sTexPltt + offset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(src, (void *) dest, size);
}

void EndLoadTexPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(gTexturePaletteLoadBankMask);
    gTexturePaletteLoadBankMask = 0;
    sTexPltt = 0;
}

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

void EndLoadClearImage(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForClearImage(gClearImageLoadBankMask);
    gClearImageLoadBankMask = 0;
    gClearImageLoadBase = 0;
}
