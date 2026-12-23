#pragma once

#include "types.h"

// Build information block: the addresses the startup code reads, then the version string.
typedef struct BuildInfoLayout {
    /* 00 */ void *mBlockList;
    /* 04 */ void *mBlockListEnd;
    /* 08 */ void *mBlockSource;
    /* 0c */ void *mClearStart;
    /* 10 */ void *mClearEnd;
    /* 14 */ u32 mWord_14;
    /* 18 */ u32 mWord_18;
    /* 1c */ u32 mWord_1c;
    /* 20 */ u32 mWord_20;
    /* 24 */ char mBackup[24];
} BuildInfoLayout;

#ifdef __cplusplus
extern "C" {
#endif
extern BuildInfoLayout BuildInfo;
#ifdef __cplusplus
}
#endif
