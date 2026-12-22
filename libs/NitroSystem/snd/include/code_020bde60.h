#pragma once

#include "types.h"
#include "code_020beeb4.h"

#ifdef __cplusplus
extern "C" {
#endif

NNSSndArcGroupInfo *ArcGetGroupInfo(s32 groupNo);

#ifdef __cplusplus
}
#endif
typedef struct ArcOffsetTable {
    /* 00 */ u32 mCount;
    /* 04 */ u32 mOffset[1];
} ArcOffsetTable;
