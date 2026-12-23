#pragma once

#include "types.h"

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

#ifdef __cplusplus
extern "C" {
#endif

void BigNumberMulWords(u32 *dest, u32 *left, s32 leftWords, u32 *right, s32 rightWords);
s32 BigNumberMul(BigNumber *result, BigNumber *left, BigNumber *right, BigNumberPool *pool);
s32 BigNumberSub(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberSubMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberAddMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberAdd(BigNumber *result, BigNumber *left, BigNumber *right);
s32 BigNumberDivide(BigNumber *quotient, BigNumber *remainder, BigNumber *dividend, BigNumber *divisor,
                    BigNumberPool *pool);
s32 BigNumberSubWord(BigNumber *number, u32 value);
s32 BigNumberAddWord(BigNumber *number, u32 value);
s32 BigNumberShiftRight(BigNumber *dest, BigNumber *source, s32 shift);
s32 BigNumberShiftLeft(BigNumber *dest, BigNumber *source, s32 shift);
u32 BigNumberSubWords(u32 *dest, u32 *left, u32 *right, s32 total);
u32 BigNumberAddWords(u32 *dest, u32 *left, u32 *right, s32 total);
void BigNumberSquareEachWord(u32 *dest, u32 *source, s32 total);
u32 BigNumberSetWordProduct(u32 *dest, u32 *source, s32 total, u32 factor);
u32 BigNumberAddWordProduct(u32 *accum, u32 *source, s32 total, u32 factor);
s32 BigNumberTestBit(BigNumber *number, s32 bit);
s32 BigNumberSetBit(BigNumber *number, s32 bit);
s32 BigNumberCompareMagnitude(BigNumber *left, BigNumber *right);
s32 BigNumberToBytes(BigNumber *number, u8 *output);
BigNumber *BigNumberFromBytes(const u8 *bytes, s32 length, BigNumber *number);
s32 BigNumberSetWord(BigNumber *number, u32 value);
void BigNumberWipe(BigNumber *number);
BigNumber *BigNumberCopy(BigNumber *dest, BigNumber *source);
BigNumber *BigNumberReserve(BigNumber *number, s32 wordTotal);
void BigNumberPoolFree(BigNumberPool *pool);
void BigNumberPoolInit(BigNumberPool *pool);
BigNumberPool *BigNumberPoolCreate(void);
BigNumber *BigNumberCreate(void);
void BigNumberInit(BigNumber *number);
void BigNumberTrim(BigNumber *number);
void BigNumberZeroExtend(BigNumber *number, s32 wordTotal);
void BigNumberFree(BigNumber *number);
void BigNumberWipeAndFree(BigNumber *number);
s32 BigNumberBitLength(BigNumber *number);
s32 GetWordBitLength(u32 value);

#ifdef __cplusplus
}
#endif

extern const u8 gTrailingZeroCounts[0x40];
