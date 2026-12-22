#include "code_020d23c4.h"
#include "cartridge_slot_access.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void WaitByLoop(s32 a);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 TryLockCartridge(u16 lockID);
s32 OS_UnLockCartridge(u16 a);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);

s32 CTRDG_IsExisting(void) {
    CTRDGLockByProc a;
    CTRDGLockByProc b;
    s32 r;
    u8 *c;
    CTRDGModuleInfo *m;

    r = 1;
    m = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (m->mIdHalfword == 0xffff) {
        return 0;
    }
    if (m->mDetectPullOut == 1) {
        return 0;
    }
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &a);
    CTRDGi_ChangeLatestAccessCycle(&b);
    c = (u8 *) 0x08000000;
    if (c[0xb2] == 0x96 && m->mIdHalfword != *(u16 *) (c + 0xbe)) {
        goto bad;
    }
    if (c[0xb2] != 0x96 && m->mIdHalfword != *(u16 *) 0x0801fffe) {
        goto bad;
    }
    if (m->mIdWord != *(u32 *) (c + 0xac)
        && m->mIsAgbCartridge != 0) {
    bad:
        r = 0;
        m->mDetectPullOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&b);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &a);
    return r;
}

void CTRDGi_ChangeLatestAccessCycle(CTRDGLockByProc *a) {
    a->mUnk_00 = (reg_MI_EXMEMCNT & 12) >> 2;
    a->mUnk_04 = (reg_MI_EXMEMCNT & 16) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~12) | 12;
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~16;
}

void CTRDGi_RestoreAccessCycle(CTRDGLockByProc *a) {
    reg_MI_EXMEMCNT = (a->mUnk_00 << 2) | (reg_MI_EXMEMCNT & ~12);
    reg_MI_EXMEMCNT = (a->mUnk_04 << 4) | (reg_MI_EXMEMCNT & ~16);
}

void CTRDGi_LockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    while (1) {
        info->mUnk_04 = OS_DisableInterrupts();
        info->mUnk_00 = OS_ReadOwnerOfLockWord(&SYSTEM_WORK_PTR->mLockCartridge) & 0x40;
        if (info->mUnk_00 != 0) {
            return;
        }
        if (TryLockCartridge(lockID) == 0) {
            return;
        }
        OS_RestoreInterrupts(info->mUnk_04);
        WaitByLoop(1);
    }
}

void CTRDGi_UnlockByProcessor(u16 lockID, CTRDGLockByProc *info) {
    if (info->mUnk_00 == 0) {
        OS_UnLockCartridge(lockID);
    }
    OS_RestoreInterrupts(info->mUnk_04);
}

void CTRDGi_SendtoPxi(u32 a) {
    while (PXI_SendWordByFifo(13, a, 0) != 0) {
        WaitByLoop(1);
    }
}
