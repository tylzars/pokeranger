#pragma once

#include "types.h"

typedef struct StrmInfo {
    /* 0 */ u32 mFileId;
    /* 4 */ u8 mVolume;
    /* 5 */ u8 mPriority;
    /* 6 */ u8 mPlayerNo;
    /* 7 */ u8 mFlags;
} StrmInfo;

#ifdef __cplusplus
extern "C" {
#endif

StrmInfo *GetStrmInfo(s32 strmNo);

#ifdef __cplusplus
}
#endif
