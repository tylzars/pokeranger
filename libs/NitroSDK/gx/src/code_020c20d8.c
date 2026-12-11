#include "code_020c20d8.h"
#include "code_020c833c.h"

extern u16 gVramBankMasks[13];
extern u16 gVramLockId;
s32 OS_GetLockID(void);
void func_020c80ec(void);
void func_020c87c4(u32 data, void *destp, u32 size);
extern u32 GXi_DmaId;

void GX_InitGXState(void) {
    gVramBankMasks[0] = 0;
    gVramBankMasks[1] = 0;
    gVramBankMasks[2] = 0;
    gVramBankMasks[3] = 0;
    gVramBankMasks[4] = 0;
    gVramBankMasks[5] = 0;
    gVramBankMasks[6] = 0;
    gVramBankMasks[7] = 0;
    gVramBankMasks[8] = 0;
    gVramBankMasks[9] = 0;
    gVramBankMasks[10] = 0;
    gVramBankMasks[11] = 0;
    gVramBankMasks[12] = 0;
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
            func_020c80ec();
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

        func_020c87c4(zeroFirst, (void *) 0x4000008, 0x60);
        reg_GX_MASTER_BRIGHT = 0;
        zeroSecond = 0;
        func_020c87c4(zeroSecond, (void *) 0x4001000, 0x70);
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
