#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 StartCardBackupRequest(u32 src, u32 dst, u32 size, void (*callback)(void *), void *callbackArg, u32 isAsync, u32 reqType,
                  u32 reqRetry, u32 reqMode);
void RunCardBackupRequest(void *common);
void *GetCardReadFunc(void);
u32 WaitRomCardAsync(void);
void InitCardAccess(void);

#ifdef __cplusplus
}
#endif

typedef struct RomStat {
    /* 00 */ s32 mReadFunc;
    /* 04 */ s32 mCtrl;
    /* 08 */ u32 mCachePage;
    /* 0c */ u8 mUnk_0c[0x14];
    /* 20 */ u32 mCacheBuf[0x80];
} RomStat;

extern RomStat gCardRomStat;
