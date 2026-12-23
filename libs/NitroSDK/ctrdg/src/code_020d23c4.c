#include "code_020d23c4.h"
#include "cartridge_slot_access.h"
#include "callees_020ca000.h"
#include "lock_word_and_bus_ownership_4.h"
#include "code_020c5e84.h"
#include "arm_fifo_messaging.h"

void WaitByLoop(s32 a);
s32 OS_UnLockCartridge(u16 a);

s32 CTRDG_IsExisting(void) {
    CTRDGLockByProc lock;
    CTRDGLockByProc savedCycle;
    s32 result;
    u8 *cartridge;
    CTRDGModuleInfo *moduleInfo;

    result = 1;
    moduleInfo = &((OSSystemWork *) 0x027ffc00)->mCartridgeModuleInfo;
    if (moduleInfo->mIdHalfword == 0xffff) {
        return 0;
    }
    if (moduleInfo->mDetectPullOut == 1) {
        return 0;
    }
    CTRDGi_LockByProcessor(CTRDGi_Work[1], &lock);
    CTRDGi_ChangeLatestAccessCycle(&savedCycle);
    cartridge = (u8 *) 0x08000000;
    if (cartridge[0xb2] == 0x96 && moduleInfo->mIdHalfword != *(u16 *) (cartridge + 0xbe)) {
        goto bad;
    }
    if (cartridge[0xb2] != 0x96 && moduleInfo->mIdHalfword != *(u16 *) 0x0801fffe) {
        goto bad;
    }
    if (moduleInfo->mIdWord != *(u32 *) (cartridge + 0xac) && moduleInfo->mIsAgbCartridge != 0) {
    bad:
        result = 0;
        moduleInfo->mDetectPullOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&savedCycle);
    CTRDGi_UnlockByProcessor(CTRDGi_Work[1], &lock);
    return result;
}

void CTRDGi_ChangeLatestAccessCycle(CTRDGLockByProc *savedCycle) {
    savedCycle->mUnk_00 = (reg_MI_EXMEMCNT & 12) >> 2;
    savedCycle->mUnk_04 = (reg_MI_EXMEMCNT & 16) >> 4;
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~12) | 12;
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~16;
}

void CTRDGi_RestoreAccessCycle(CTRDGLockByProc *savedCycle) {
    reg_MI_EXMEMCNT = (savedCycle->mUnk_00 << 2) | (reg_MI_EXMEMCNT & ~12);
    reg_MI_EXMEMCNT = (savedCycle->mUnk_04 << 4) | (reg_MI_EXMEMCNT & ~16);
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

void CTRDGi_SendtoPxi(u32 data) {
    while (PXI_SendWordByFifo(13, data, 0) != 0) {
        WaitByLoop(1);
    }
}
