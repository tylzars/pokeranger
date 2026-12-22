#pragma once

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// BigNumber.mFlags: the struct was allocated.
#define BIG_NUMBER_STRUCT_ALLOCATED 1
// BigNumber.mFlags: the words are fixed, neither grown nor freed.
#define BIG_NUMBER_WORDS_FIXED 2
// BigNumber.mFlags: set once freed.
#define BIG_NUMBER_FREED 0x8000
typedef struct BigNumber {
    /* 0x00 */ u32 *mWords;
    /* 0x04 */ s32 mWordCount;
    /* 0x08 */ s32 mWordCapacity;
    /* 0x0c */ s32 mNegative;
    /* 0x10 */ s32 mFlags;
} BigNumber;

typedef struct BigNumberAbortCheck {
    /* 0x00 */ s32 (*mCallback)(struct BigNumberAbortCheck *, s32, s32);
} BigNumberAbortCheck;

// BigNumberPool.mFlags: the pool was allocated.
#define BIG_NUMBER_POOL_ALLOCATED 1
// BigNumberPool.mFlags: stop the running exponentiation.
#define BIG_NUMBER_POOL_ABORT 0x4000
typedef struct BigNumberPool {
    /* 0x00 */ s32 mUsedCount;
    /* 0x04 */ BigNumber mNumbers[13];
    /* 0x108 */ u32 mFlags;
    /* 0x10c */ BigNumberAbortCheck *mAbortCheck;
} BigNumberPool;

void BigNumberMulWords(u32 *dest, u32 *left, s32 leftWords, u32 *right, s32 rightWords);
s32 BigNumberMul(BigNumber *result, BigNumber *left, BigNumber *right, BigNumberPool *pool);
s32 BigNumberSub(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberSubMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberAddMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberAdd(BigNumber *result, BigNumber *left, BigNumber *right);

#ifdef __cplusplus
}
#endif
