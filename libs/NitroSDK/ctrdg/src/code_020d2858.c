#include "code_020d2858.h"
#include "code_020d27bc.h"
#include "code_020d281c.h"
#include "code_020c833c.h"
#include "code_020c5c00.h"
#include "code_020ca19c.h"
#include "cpu_copy_fill.h"
#include "code_020d23c4.h"
#include "cartridge_slot_access.h"

void DC_InvalidateRange(void *a, u32 b);
void DC_FlushAll(void);
void WaitByLoop(s32 a);
void func_020c9fb8(void);

static s32 data_020f9d64;
s32 (*data_020f9d6c)(void);
static s32 data_020f9d68;
static Unk020f9d80 data_020f9d80 __attribute__((aligned(32)));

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

void func_020d2858(void) {
    CTRDGLockByProc a;
    CTRDGLockByProc b;
    u32 irq;
    s32 x;
    u16 ime;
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
    DC_InvalidateRange((u8 *) &data_020f9d80 + 0x80, 0x40);
    MI_DmaCopy16(1, (void *) 0x08000080, (u8 *) &data_020f9d80 + 0x80, 0x40);
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x8000) | (x << 15);
    CTRDGi_RestoreAccessCycle(&b);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &a);
    d = &data_020f9d80;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    m->mIdHalfword = d->mUnk_be;
    for (i = 0; i < 3; i++) {
        m->mExLsiId[i] = d->mUnk_b5[i];
    }
    m->mMakerCode = d->mUnk_b0;
    m->mIdWord = d->mUnk_ac;
    MIi_CpuCopy32((void *) 0xffff0020, data_020f9d80.mUnk_04, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32) &data_020f9d80 - 0x02000000) >> 5 << 6) | 1);
    while (CTRDGi_Work[0] != 1) {
        WaitByLoop(1);
    }
    reg_OS_IME;
    reg_OS_IME = ime;
    OS_SetIrqMask(irq);
}
