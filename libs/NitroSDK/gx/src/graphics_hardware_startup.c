#include "graphics_hardware_startup.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "display_mode_and_brightness.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "terminate_by_endless_halt.h"
#include "processor_copy_and_fill_loops.h"
#include "lock_id_and_cartridge_unlock.h"

void GX_InitGXState(void) {
    gVramBankMasks.mLcdc = 0;
    gVramBankMasks.mBg = 0;
    gVramBankMasks.mObj = 0;
    gVramBankMasks.mUnk_06 = 0;
    gVramBankMasks.mTex = 0;
    gVramBankMasks.mTexPltt = 0;
    gVramBankMasks.mClearImage = 0;
    gVramBankMasks.mBgExtPltt = 0;
    gVramBankMasks.mObjExtPltt = 0;
    gVramBankMasks.mSubBg = 0;
    gVramBankMasks.mSubObj = 0;
    gVramBankMasks.mSubBgExtPltt = 0;
    gVramBankMasks.mSubObjExtPltt = 0;
    *(vu32 *) 0x4000240 = 0;
    reg_GX_VRAMCNT_E = 0;
    reg_GX_VRAMCNT_F = 0;
    reg_GX_VRAMCNT_G = 0;
    *(vu16 *) 0x4000248 = 0;
}

void GX_Init(void) {
    s32 newLockId;

    reg_GX_POWCNT |= 0x8000;
    reg_GX_POWCNT = (reg_GX_POWCNT & ~0x20e) | 0x20e;
    reg_GX_POWCNT |= 0x1;
    GX_InitGXState();
    while (gVramLockId == 0) {
        newLockId = OS_GetLockID();
        if (newLockId == -3) {
            OS_Terminate();
        }
        gVramLockId = newLockId;
    }
    reg_GX_DISPSTAT = 0;
    reg_GX_DISPCNT = 0;
    if (GXi_DmaId != -1) {
        MI_DmaFill32(GXi_DmaId, (void *) 0x4000008, 0, 0x60);
        reg_GX_MASTER_BRIGHT = 0;
        MI_DmaFill32(GXi_DmaId, (void *) 0x4001000, 0, 0x70);
    } else {
        volatile u32 zeroFirst = 0;
        volatile u32 zeroSecond;

        FillWords(zeroFirst, (void *) 0x4000008, 0x60);
        reg_GX_MASTER_BRIGHT = 0;
        zeroSecond = 0;
        FillWords(zeroSecond, (void *) 0x4001000, 0x70);
    }
    reg_G2_BG2PA = 0x100;
    reg_G2_BG2PD = 0x100;
    reg_G2_BG3PA = 0x100;
    reg_G2_BG3PD = 0x100;
    reg_G2S_DB_BG2PA = 0x100;
    reg_G2S_DB_BG2PD = 0x100;
    reg_G2S_DB_BG3PA = 0x100;
    reg_G2S_DB_BG3PD = 0x100;
}
