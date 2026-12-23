#pragma once

#include "types.h"
#include "big_number_arithmetic.h"
#include "signature_verification.h"

typedef struct BigNumberReciprocal {
    /* 0x00 */ BigNumber mModulus;
    /* 0x14 */ BigNumber mReciprocal;
    /* 0x28 */ s32 mModulusBits;
    /* 0x2c */ s32 mShift;
    /* 0x30 */ s32 mFlags;
} BigNumberReciprocal;

typedef struct BigNumberReducer {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mWordCount;
    /* 0x0c */ BigNumber mConversionFactor;
    /* 0x20 */ BigNumber mModulus;
    /* 0x34 */ BigNumber mUnk_34;
    /* 0x48 */ u32 mNegatedInverse;
    /* 0x4c */ s32 mFlags;
} BigNumberReducer;

#ifdef __cplusplus
extern "C" {
#endif

s32 BigNumberModPowReciprocal(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus,
                              BigNumberPool *pool);
s32 BigNumberDivideByReciprocal(BigNumber *quotient, BigNumber *remainder, BigNumber *value,
                                BigNumberReciprocal *reciprocal, BigNumberPool *pool);
s32 BigNumberModMulReciprocal(BigNumber *result, BigNumber *left, BigNumber *right, BigNumberReciprocal *reciprocal,
                              BigNumberPool *pool);
s32 BigNumberReciprocalSet(BigNumberReciprocal *reciprocal, BigNumber *modulus, BigNumberPool *pool);
void BigNumberReciprocalFree(BigNumberReciprocal *reciprocal);
void BigNumberReciprocalInit(BigNumberReciprocal *reciprocal);
void BigNumberReducerFree(BigNumberReducer *reducer);
void BigNumberReducerInit(BigNumberReducer *reducer);
BigNumberReducer *BigNumberReducerCreate(void);
s32 BigNumberReducerSet(BigNumberReducer *reducer, BigNumber *modulus, BigNumberPool *pool);
s32 BigNumberEncodeWindows(u8 *output, BigNumber *exponent, s32 window);
s32 BigNumberEncodeExponent(BigNumber *exponent, const u8 **code, s32 unused, BigNumberPool *pool);
u32 InvertWordBase(u32 modulus);
void BigNumberReduceWords(u32 *result, u32 *product, u32 *modulus, s32 total, u32 inverse);
void BigNumberSquareWords(u32 *result, u32 *value, s32 total, u32 *scratch);
s32 BigNumberSquare(BigNumber *result, BigNumber *value, BigNumberPool *pool);
void BigNumberModPow(void *result, void *base, void *exponent, BigNumber *modulus, void *pool);
s32 BigNumberMod(BigNumber *remainder, BigNumber *dividend, BigNumber *divisor, BigNumberPool *pool);
s32 BigNumberModPowOdd(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus, BigNumberPool *pool,
                       BigNumberReducer *given);
u32 BigNumberDivideDoubleWord(u32 high, u32 low, u32 divisor);
s32 BigNumberComputeReciprocal(BigNumber *result, BigNumberReciprocal *reciprocal, s32 bits, BigNumberPool *pool);

#ifdef __cplusplus
}
#endif
