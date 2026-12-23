#include "code_020cfc70.h"
#include "code_020cf5cc.h"
#include "code_020cf694.h"
#include "card_removal_handling.h"
#include "main/code_02000b44.h"
#include "build_info.h"
#include "code_020c6258.h"
#include "code_020c615c.h"
#include "code_020cff94.h"
#include "code_020d058c.h"
#include "callees_020ca000.h"
#include "code_020c6fb0.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void DC_WaitWriteBufferEmpty(void);

s32 gCardThreadStack __attribute__((aligned(32)));
RomStat gCardRomStat __attribute__((aligned(32)));

void InitCardAccess(void) {
    CARDiCommon *p = &gAccessState;
    if (p->mFlag != 0) {
        return;
    }
    p->mFlag = 1;
    p->mSrc = p->mDst = (u8 *) (p->mLen = 0);
    p->mDma = -1;
    p->mCallback = 0;
    p->mCallbackArg = 0;
    gCardThreadStack = 0;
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

void RunCardBackupRequest(void *v) {
    CARDiCommon *a = v;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 i;
    u8 *f;
    u32 g;
    u32 h;
    void (*j)(void *);
    void *k;
    u32 l;

    b = a->mReqType;
    c = a->mReqMode;
    d = a->mReqRetry;
    KeepStringReferenced(BuildInfo.mBackup);
    f = (u8 *) a + 0x100;
    e = 0x100;
    g = 9;
    h = 1;
    do {
        i = a->mLen;
        if (i > 0x100) {
            i = e;
        }
        a->mCmd->mLength = i;
        if (c == 0) {
            DC_InvalidateRange(a->mBackupCachePageBuf, i);
            a->mCmd->mUnk_0c = (u8 *) a->mSrc;
            a->mCmd->mUnk_10 = f;
        } else {
            MI_CpuCopy8((void *) a->mSrc, (u8 *) a + 0x100, i);
            DC_FlushRange(a->mBackupCachePageBuf, i);
            DC_WaitWriteBufferEmpty();
            a->mCmd->mUnk_0c = f;
            a->mCmd->mUnk_10 = (u8 *) a->mDst;
        }
        if (RequestCardCommand(a, b, d) == 0) {
            break;
        }
        if (c == 2) {
            if (RequestCardCommand(a, g, h) == 0) {
                break;
            }
        } else if (c == 0) {
            MI_CpuCopy8(a->mBackupCachePageBuf, (void *) a->mDst, i);
        }
        a->mSrc += (s32) i;
        a->mDst += i;
        a->mLen -= i;
    } while (a->mLen != 0);
    j = a->mCallback;
    k = a->mCallbackArg;
    l = OS_DisableInterrupts();
    a->mFlag &= ~0xc;
    WakeupThread(&a->mBusyQ);
    if ((a->mFlag & 0x10) != 0) {
        OS_WakeupThreadDirect(&a->mThread);
    }
    OS_RestoreInterrupts(l);
    if (j != 0) {
        j(k);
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
