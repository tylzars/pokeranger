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
    /* 010 */ u16 mLockQueue;
    /* 012 */ u8 pad_012[2];
    /* 014 */ u32 mLockTarget;
    /* 018 */ u8 *mSrc;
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
    /* 0de */ u8 pad_0de[2];
    /* 0e0 */ vu32 mFlag;
    /* 0e4 */ u8 pad_0e4[0x1c];
    /* 100 */ u8 mBackupCachePageBuf[0x100];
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
void func_020cfaf4(void);
void func_020cf57c(u32 a);
void func_020cf56c(u32 a);
u32 func_020cfb00(u32 a);
u32 func_020cf5e0(void);
u32 func_020cf5cc(void);
void func_020cff10(void);
u32 func_020cfc48(void *a);
u32 func_020cfc70(u32 a, u32 b, u32 c, void (*d)(void), u32 e, u32 f, u32 g, u32 h, u32 i);

#ifdef __cplusplus
}
#endif
