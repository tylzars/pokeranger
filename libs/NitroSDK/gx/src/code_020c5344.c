#include "code_020c5344.h"
#include "code_020c833c.h"
#include "code_020c2540.h"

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
