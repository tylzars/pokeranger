#include "code_020b916c.h"
#include "code_020badb8.h"
#include "code_020ba154.h"

// Stores 2 to the bits divided by the modulus and returns bits, or -1.
s32 BigNumberComputeReciprocal(BigNumber *result, BigNumberReciprocal *reciprocal, s32 bits, BigNumberPool *pool) {
    BigNumber power;
    s32 shift = -1;
    BigNumberInit(&power);
    BigNumberSetWord(&power, 0);
    if (BigNumberSetBit(&power, bits) != 0) {
        if (BigNumberDivide(result, 0, &power, (BigNumber *) reciprocal, pool) != 0) {
            shift = bits;
        }
    }
    BigNumberFree(&power);
    return shift;
}

// Returns the quotient of the two-word number high:low divided by divisor.
u32 BigNumberDivideDoubleWord(u32 high, u32 low, u32 divisor) {
    u32 divisorHigh;
    u32 divisorLow;
    u32 quotientHigh = 0;
    s32 i = 2;
    u32 divisorBits;
    u32 shift;
    u32 upper;
    u32 digit;
    u32 product;
    s32 nextHalf;
    u32 rest;
    u32 lower;
    if (divisor == 0) {
        return -1;
    }
    divisorBits = GetWordBitLength(divisor);
    if (divisorBits != 32) {
        if (high > (1 << divisorBits)) {
            return quotientHigh;
        }
    }
    shift = 32 - divisorBits;
    if (high >= divisor) {
        high -= divisor;
    }
    if (shift != 0) {
        high = (high << shift) | (low >> (32 - shift));
        divisor <<= shift;
        low <<= shift;
    }
    divisorHigh = (divisor >> 16) & 0xffff;
    divisorLow = divisor & 0xffff;
    while (1) {
        if ((high >> 16) == divisorHigh) {
            digit = 0xffff;
        } else {
            digit = high / divisorHigh;
        }
        product = digit * divisorHigh;
        lower = digit * divisorLow;
        nextHalf = (low >> 16) & 0xffff;
        while (1) {
            rest = high - product;
            if ((rest & 0xffff0000) != 0) {
                break;
            }
            if (lower <= nextHalf + (rest << 16)) {
                break;
            }
            product -= divisorHigh;
            lower -= divisorLow;
            digit--;
        }
        upper = digit * divisorHigh;
        product = digit * divisorLow;
        lower = (product & 0xffff) << 16;
        upper += product >> 16;
        product = upper;
        if (low < lower) {
            product++;
        }
        low -= lower;
        if (high < product) {
            high += divisor;
            digit--;
        }
        rest = high - product;
        if (--i == 0) {
            break;
        }
        quotientHigh = (digit & 0xffff) << 16;
        high = (rest << 16) | (low >> 16);
        low = (low & 0xffff) << 16;
    }
    return quotientHigh | digit;
}
