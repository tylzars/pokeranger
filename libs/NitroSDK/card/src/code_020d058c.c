#include "code_020d058c.h"
#include "code_020c6258.h"
#include "code_020ca19c.h"
#include "code_020cf694.h"
#include "code_020d0824.h"

void SleepThread(u16 *queue);

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void OS_SpinWait(u32 a);
void DC_FlushRange(const void *a, u32 b);
void DC_InvalidateRange(void *startAddr, u32 nBytes);
void DC_WaitWriteBufferEmpty(void);
s32 PXI_SendWordByFifo(s32 fifotag, u32 data, s32 err);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

void OnFifoRecv(u32 tag, u32 data, u32 err) {
    CARDiCommon *common;
    CARDiCommon *access;

    if (tag != CARD_PXI_TAG) {
        return;
    }
    if (err == 0) {
        return;
    }
    common = &gAccessState;
    access = (CARDiCommon *) &gAccessState;
    access->mFlag &= ~ACCESS_FLAG_REQUEST_PENDING;
    OS_WakeupThreadDirect(common->mCurTh);
}

void TaskThread(void) {
    CARDiCommon *common = &gAccessState;
    u32 enabled;

    while (1) {
        enabled = OS_DisableInterrupts();
        while ((common->mFlag & ACCESS_FLAG_TASK_PENDING) == 0) {
            common->mCurTh = &common->mThread;
            SleepThread(NULL);
        }
        OS_RestoreInterrupts(enabled);
        common->mTaskFunc(common);
    }
}

u32 RequestCardCommand(CARDiCommon *common, u32 reqType, s32 retryCount) {
    u32 enabled;
    s32 result;
    u32 cmdAddress;

    if ((common->mFlag & ACCESS_FLAG_REQUEST_SETUP_STARTED) == 0) {
        common->mFlag |= ACCESS_FLAG_REQUEST_SETUP_STARTED;
        if (PXI_IsCallbackReady(CARD_PXI_TAG, 1) == 0) {
            do {
                OS_SpinWait(100);
            } while (PXI_IsCallbackReady(CARD_PXI_TAG, 1) == 0);
        }
        RequestCardCommand(common, 0, 1);
    }
    DC_FlushRange(common->mCmd, 0x40);
    DC_WaitWriteBufferEmpty();
    do {
        common->mCommand = reqType;
        common->mFlag |= ACCESS_FLAG_REQUEST_PENDING;
        while (PXI_SendWordByFifo(CARD_PXI_TAG, reqType, 1) < 0) {
        }
        if (reqType == 0) {
            cmdAddress = (u32) common->mCmd;
            while (PXI_SendWordByFifo(CARD_PXI_TAG, cmdAddress, 1) < 0) {
            }
        }
        enabled = OS_DisableInterrupts();
        while (common->mFlag & ACCESS_FLAG_REQUEST_PENDING) {
            SleepThread(NULL);
        }
        OS_RestoreInterrupts(enabled);
        DC_InvalidateRange(common->mCmd, 0x40);
        result = common->mCmd->mResult;
        if (result != 4) {
            break;
        }
        retryCount--;
    } while (retryCount > 0);
    return result == 0;
}

u32 ReadFromCache(RomStat *romStat) {
    CARDiCommon *common = &gAccessState;
    u32 page = (u32) common->mSrc & -512;
    u32 size;
    u32 offset;

    if (page == romStat->mCachePage) {
        offset = (u32) common->mSrc - page;
        size = 512 - offset;
        if (size > common->mLen) {
            size = common->mLen;
        }
        MI_CpuCopy8((u8 *) romStat->mCacheBuf + offset, common->mDst, size);
        common->mSrc += size;
        common->mDst += size;
        common->mLen -= size;
    }
    return common->mLen != 0;
}
