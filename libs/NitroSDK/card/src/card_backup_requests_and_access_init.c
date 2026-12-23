#include "card_backup_requests_and_access_init.h"
#include "card_locks_init_and_backup_identify.h"
#include "card_removal_handling.h"
#include "Runtime/game_startup_stubs.h"
#include "build_info.h"
#include "thread_creation_and_scheduling.h"
#include "card_rom_read_and_dma.h"
#include "card_request_thread_and_cache.h"
#include "interrupt_and_copy_declarations.h"
#include "cache_flush_and_invalidate.h"

void DC_WaitWriteBufferEmpty(void);

s32 gCardRomBase __attribute__((aligned(32)));
RomStat gCardRomStat __attribute__((aligned(32)));

void InitCardAccess(void) {
    CARDiCommon *common = &gAccessState;
    if (common->mFlag != 0) {
        return;
    }
    common->mFlag = 1;
    common->mSrc = common->mDst = (u8 *) (common->mLen = 0);
    common->mDma = -1;
    common->mCallback = 0;
    common->mCallbackArg = 0;
    gCardRomBase = 0;
    InitCommon();
    gCardRomStat.mReadFunc = (s32) GetCardReadFunc();
    CARD_InitPulledOutCallback();
}

u32 WaitRomCardAsync(void) {
    return WaitCardAsync();
}

void *GetCardReadFunc(void) {
    return (void *) ReadCard;
}

void RunCardBackupRequest(void *arg) {
    CARDiCommon *common = arg;
    u32 reqType;
    u32 reqMode;
    u32 reqRetry;
    u32 maxLength;
    u32 i;
    u8 *pageBuf;
    u32 secondReqType;
    u32 secondReqRetry;
    void (*callback)(void *);
    void *callbackArg;
    u32 enabled;

    reqType = common->mReqType;
    reqMode = common->mReqMode;
    reqRetry = common->mReqRetry;
    KeepStringReferenced(BuildInfo.mBackup);
    pageBuf = (u8 *) common + 0x100;
    maxLength = 0x100;
    secondReqType = 9;
    secondReqRetry = 1;
    do {
        i = common->mLen;
        if (i > 0x100) {
            i = maxLength;
        }
        common->mCmd->mLength = i;
        if (reqMode == 0) {
            DC_InvalidateRange(common->mBackupCachePageBuf, i);
            common->mCmd->mUnk_0c = (u8 *) common->mSrc;
            common->mCmd->mUnk_10 = pageBuf;
        } else {
            MI_CpuCopy8((void *) common->mSrc, (u8 *) common + 0x100, i);
            DC_FlushRange(common->mBackupCachePageBuf, i);
            DC_WaitWriteBufferEmpty();
            common->mCmd->mUnk_0c = pageBuf;
            common->mCmd->mUnk_10 = (u8 *) common->mDst;
        }
        if (RequestCardCommand(common, reqType, reqRetry) == 0) {
            break;
        }
        if (reqMode == 2) {
            if (RequestCardCommand(common, secondReqType, secondReqRetry) == 0) {
                break;
            }
        } else if (reqMode == 0) {
            MI_CpuCopy8(common->mBackupCachePageBuf, (void *) common->mDst, i);
        }
        common->mSrc += (s32) i;
        common->mDst += i;
        common->mLen -= i;
    } while (common->mLen != 0);
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    enabled = OS_DisableInterrupts();
    common->mFlag &= ~0xc;
    WakeupThread(&common->mBusyQ);
    if ((common->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(enabled);
    if (callback != 0) {
        callback(callbackArg);
    }
}

u32 StartCardBackupRequest(u32 src, u32 dst, u32 size, void (*callback)(void *), void *callbackArg, u32 isAsync,
                           u32 reqType, u32 reqRetry, u32 reqMode) {
    CARDiCommon *const common = &gAccessState;
    u32 enabled;

    KeepStringReferenced(BuildInfo.mBackup);
    enabled = OS_DisableInterrupts();
    while ((common->mFlag & 4) != 0) {
        SleepThread(&common->mBusyQ);
    }
    common->mFlag |= 4;
    common->mCallback = callback;
    common->mCallbackArg = callbackArg;
    OS_RestoreInterrupts(enabled);
    common->mSrc = (u8 *) src;
    common->mDst = (u8 *) dst;
    common->mLen = size;
    common->mReqType = reqType;
    common->mReqRetry = reqRetry;
    common->mReqMode = reqMode;
    if (isAsync != 0) {
        StartCardTask(RunCardBackupRequest);
        return 1;
    }
    gAccessState.mCurTh = gThreadSystem.mCurrent;
    RunCardBackupRequest(common);
    return common->mCmd->mResult == 0 ? 1 : 0;
}

u32 CARD_GetBackupTotalSize(void) {
    return gAccessState.mCmd->mTotalSize;
}
