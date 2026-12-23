#include "background_sprite_and_palette_loading.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "display_mode_and_brightness.h"
#include "cpu_copy_fill.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "background_screen_and_character_addresses.h"

void GX_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000000 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000000 + offset), size);
    }
}

void GXS_LoadBGPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000400 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000400 + offset), size);
    }
}

void GX_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000200 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000200 + offset), size);
    }
}

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, (void *) (0x5000600 + offset), size);
    } else {
        MIi_CpuCopy16(src, (void *) (0x5000600 + offset), size);
    }
}

void GX_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (0x7000000 + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (0x7000000 + offset), size);
    }
}

void GXS_LoadOAM(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (0x7000400 + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (0x7000400 + offset), size);
    }
}

void GX_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { OBJ_VRAM_BASE_NONE } base = 0x6400000;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}

void GXS_LoadOBJ(const void *src, u32 offset, u32 size) {
    enum { SUB_OBJ_BASE_ADDRESS_TYPE } base = 0x6600000;

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, (void *) (base + offset), size);
    } else {
        MIi_CpuCopy32(src, (void *) (base + offset), size);
    }
}

void LoadBG0Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG0ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG0ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG1Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG1ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG1ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG2Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG2ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG2ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG3Scr(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG3ScrSub(const void *src, u32 offset, u32 size) {
    u8 *screenBase = G2S_GetBG3ScrPtr();

    if (GXi_DmaId != -1 && size > 0x1c) {
        MI_DmaCopy16(GXi_DmaId, src, screenBase + offset, size);
    } else {
        MIi_CpuCopy16(src, screenBase + offset, size);
    }
}

void LoadBG0Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG0CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG0CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG0CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG1Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG1CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG1CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG1CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG2Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG2CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG2CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG2CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG3Char(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2_GetBG3CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

void LoadBG3CharSub(const void *src, u32 offset, u32 size) {
    u8 *charBase = G2S_GetBG3CharPtr();

    if (GXi_DmaId != -1 && size > 0x30) {
        MI_DmaCopy32(GXi_DmaId, src, charBase + offset, size);
    } else {
        MIi_CpuCopy32(src, charBase + offset, size);
    }
}

static u32 gSubObjExtPlttBank;
static u32 gSubBgExtPlttBank;
static u32 gObjExtPaletteLoadBase;
static u32 sOBJExtPltt;
static u32 gBgExtPaletteLoadBaseOffset;
static u32 gBgExtPaletteLoadBase;
static u32 sBGExtPltt;

void GX_BeginLoadBGExtPltt(void) {
    s32 bankMask = GX_ResetBankForBGExtPltt();

    sBGExtPltt = bankMask;
    switch (bankMask) {
        case 0:
            break;
        case 16:
            gBgExtPaletteLoadBase = 0x06880000;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
        case 64:
            gBgExtPaletteLoadBase = 0x06894000;
            gBgExtPaletteLoadBaseOffset = 0x4000;
            break;
        case 32:
        case 96:
            gBgExtPaletteLoadBase = 0x06890000;
            gBgExtPaletteLoadBaseOffset = 0;
            break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    u32 dest = gBgExtPaletteLoadBase + offset - gBgExtPaletteLoadBaseOffset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}

void GX_EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForBGExtPltt(sBGExtPltt);
    sBGExtPltt = 0;
    gBgExtPaletteLoadBase = 0;
    gBgExtPaletteLoadBaseOffset = 0;
}

void GX_BeginLoadOBJExtPltt(void) {
    s32 bankMask = GX_ResetBankForOBJExtPltt();

    sOBJExtPltt = bankMask;
    if (bankMask == 0) {
        return;
    }
    switch (bankMask) {
        case 32:
            gObjExtPaletteLoadBase = 0x06890000;
            break;
        case 64:
            gObjExtPaletteLoadBase = 0x06894000;
            break;
    }
}

void LoadOBJExtPltt(const void *src, u32 offset, u32 size) {
    u32 dest = gObjExtPaletteLoadBase + offset;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) dest, size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) dest, size);
    }
}

void EndLoadOBJExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void BeginLoadBGExtPltt(void) {
    gSubBgExtPlttBank = GX_ResetBankForSubBGExtPltt();
}

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x6898000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x6898000), size);
    }
}

void EndLoadBGExtPltt(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubBGExtPltt(gSubBgExtPlttBank);
    gSubBgExtPlttBank = 0;
}

void BeginLoadOBJExtPltt(void) {
    gSubObjExtPlttBank = GX_ResetBankForSubOBJExtPltt();
}

void GXS_LoadOBJExtPltt(const void *src, u32 offset, u32 size) {
    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, src, (void *) (offset + 0x68a0000), size, 0, 0);
    } else {
        MIi_CpuCopy32(src, (void *) (offset + 0x68a0000), size);
    }
}

void EndLoadOBJExtPlttSub(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubOBJExtPltt(gSubObjExtPlttBank);
    gSubObjExtPlttBank = 0;
}
