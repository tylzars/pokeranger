#pragma once

#include "types.h"
#include "thread_and_mutex_types.h"
#include "backup_lock_and_date_time_command.h"
#include "console_type_detection.h"

typedef struct CardCommandArg {
    /* 00 */ s32 mResult;
    /* 04 */ s32 mType;
    /* 08 */ u8 mUnk_08[4];
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 *mUnk_10;
    /* 14 */ s32 mLength;
    /* 18 */ u32 mTotalSize;
    /* 1c */ u32 mSectSize;
    /* 20 */ u32 mPageSize;
    /* 24 */ u32 mAddrWidth;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ u32 mUnk_30;
    /* 34 */ u32 mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ u32 mUnk_3c;
} CardCommandArg;

typedef struct CARDiCommon {
    /* 000 */ CardCommandArg *mCmd;
    /* 004 */ s32 mCommand;
    /* 008 */ volatile s32 mLockOwner;
    /* 00c */ volatile s32 mLockRef;
    /* 010 */ u16 mLockQueue;
    /* 012 */ u8 mUnk_012[2];
    /* 014 */ u32 mLockTarget;
    /* 018 */ u32 mSrc;
    /* 01c */ u8 *mDst;
    /* 020 */ u32 mLen;
    /* 024 */ u32 mDma;
    /* 028 */ u32 mReqType;
    /* 02c */ u32 mReqRetry;
    /* 030 */ u32 mReqMode;
    /* 034 */ void (*mCallback)(void *a);
    /* 038 */ void *mCallbackArg;
    /* 03c */ void (*mTaskFunc)(void *a);
    /* 040 */ OSThread mThread;
    /* 0d4 */ OSThread *mCurTh;
    /* 0d8 */ s32 mPriority;
    /* 0dc */ u16 mBusyQ;
    /* 0de */ u8 mUnk_0de[2];
    /* 0e0 */ vu32 mFlag;
    /* 0e4 */ u8 mUnk_0e4[0x1c];
    /* 100 */ u8 mBackupCachePageBuf[0x100];
} CARDiCommon;

#define HW_CARD_ROM_HEADER ((CARDRomHeader *) 0x027ffa80)
#define BACKUP_DEVICE_LARGE_SECTOR_SIZE 0x10000
#define ACCESS_TASK_THREAD_PRIORITY 4
#define ROM_READ_PAGE_SIZE 0x200
#define ROM_CARD_LAST_DMA_CHANNEL 3

typedef struct RomStat {
    /* 00 */ void (*mReadFunc)(struct RomStat *);
    /* 04 */ s32 mCtrl;
    /* 08 */ u32 mCachePage;
    /* 0c */ u8 mUnk_0c[0x14];
    /* 20 */ u32 mCacheBuf[0x80];
} RomStat;

#ifdef __cplusplus
extern "C" {
#endif

u32 CARD_GetBackupTotalSize(void);
u32 StartCardBackupRequest(u32 src, u32 dst, u32 size, void (*callback)(void *), void *callbackArg, u32 isAsync, u32 reqType,
                  u32 reqRetry, u32 reqMode);
void RunCardBackupRequest(void *arg);
void *GetCardReadFunc(void);
u32 WaitRomCardAsync(void);
void InitCardAccess(void);

#ifdef __cplusplus
}
#endif

extern RomStat gCardRomStat;
