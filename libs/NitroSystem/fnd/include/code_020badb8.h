#pragma once

#include "types.h"
#include "code_020ba6f4.h"

#ifdef __cplusplus
extern "C" {
#endif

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
