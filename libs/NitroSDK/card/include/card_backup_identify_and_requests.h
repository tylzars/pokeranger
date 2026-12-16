#pragma once

#include "types.h"
#include "sound_archive_load.h"

typedef struct Unk020cfc5c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 mUnk_08[4];
    /* 0c */ u8 *mUnk_0c;
    /* 10 */ u8 *mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ u32 mUnk_30;
    /* 34 */ u32 mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ u32 mUnk_3c;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41[0x1f];
} Unk020cfc5c;

typedef struct CARDiCommon {
    /* 000 */ Unk020cfc5c *mCmd;
    /* 004 */ s32 mCommand;
    /* 008 */ volatile s32 mLockOwner;
    /* 00c */ volatile s32 mLockRef;
    /* 010 */ OSThreadQueue mLockQueue;
    /* 018 */ u32 mLockTarget;
    /* 01c */ u8 *mSrc;
    /* 020 */ u8 *mDst;
    /* 024 */ u32 mLen;
    /* 028 */ u32 mDma;
    /* 02c */ u32 mReqType;
    /* 030 */ u32 mReqRetry;
    /* 034 */ u32 mReqMode;
    /* 038 */ void (*mCallback)(void *a);
    /* 03c */ void *mCallbackArg;
    /* 040 */ void (*mTaskFunc)(void *a);
    /* 044 */ OSThread mThread;
    /* 104 */ OSThread *mCurTh;
    /* 108 */ s32 mPriority;
    /* 10c */ OSThreadQueue mBusyQ;
    /* 114 */ vu32 mFlag;
    /* 118 */ u8 mUnk_118[8];
    /* 120 */ u8 mBackupCachePageBuf[0x100];
} CARDiCommon;

#define HW_CARD_ROM_HEADER ((CARDRomHeader *) 0x027ffa80)
#define BACKUP_DEVICE_LARGE_SECTOR_SIZE 0x10000
#define ACCESS_TASK_THREAD_PRIORITY 4
#define ROM_READ_PAGE_SIZE 0x200
#define ROM_CARD_LAST_DMA_CHANNEL 3

#ifdef __cplusplus
extern "C" {
#endif

u32 CARD_GetBackupTotalSize(void);

#ifdef __cplusplus
}
#endif
