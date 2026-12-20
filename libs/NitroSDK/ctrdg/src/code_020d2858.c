#include "code_020d2858.h"
#include "code_020d27bc.h"
#include "code_020d281c.h"
#include "code_020c833c.h"
#include "code_020c5c00.h"
#include "code_020ca19c.h"
#include "cpu_copy_fill.h"
#include "code_020d23c4.h"

extern u16 CTRDGi_Work[2];
extern s32 data_020f9d64;
extern s32 data_020f9d68;
extern Unk020f9d80 data_020f9d80;
extern u8 data_020f9d84[];
void DC_InvalidateRange(void *a, u32 b);
void DC_FlushAll(void);
void WaitByLoop(s32 a);
s32 PXI_IsCallbackReady(s32 a, s32 b);
void func_020c9fb8(void);

void func_020d2a24(void) {
    if (data_020f9d68 != 0) {
        return;
    }
    data_020f9d68 = 1;
    CTRDGi_InitCommon();
    func_020c9fb8();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, CTRDGi_CallbackForInitModuleInfo);
    func_020d2858();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, func_020d27bc);
    data_020f9d6c = 0;
}

// non-matching: pool, regs, order: the add of 0x80 to the data_020f9d80 address is a pool word here; the loop copying
// three bytes reloads the base; ime and x use r5 and r4 swapped; 4 bytes smaller
void func_020d2858(void) {
    CTRDGLockByProc a;
    CTRDGLockByProc b;
    u32 irq;
    u16 ime;
    s32 x;
    s32 i;
    CTRDGModuleInfo *m;
    Unk020f9d80 *d;

    if (data_020f9d64 != 0) {
        return;
    }
    data_020f9d64 = 1;
    if ((*(vu16 *) 0x04000300 & 1) == 0) {
        return;
    }
    irq = OS_SetIrqMask(0x40000);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &a);
    x = (reg_MI_EXMEMCNT & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(&b);
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x8000;
    d = &data_020f9d80;
    DC_InvalidateRange(d->mUnk_80, 0x40);
    MI_DmaCopy16(1, (void *) 0x08000080, d->mUnk_80, 0x40);
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(&b);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &a);
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    m->mIdHalfword = d->mUnk_be;
    for (i = 0; i < 3; i++) {
        m->mExLsiId[i] = d->mUnk_b5[i];
    }
    m->mMakerCode = d->mUnk_b0;
    m->mIdWord = d->mUnk_ac;
    MIi_CpuCopy32((void *) 0xffff0020, data_020f9d84, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32) &data_020f9d80 - 0x02000000) >> 5 << 6) | 1);
    while (CTRDGi_Work[0] != 1) {
        WaitByLoop(1);
    }
    reg_OS_IME;
    reg_OS_IME = ime;
    OS_SetIrqMask(irq);
}
