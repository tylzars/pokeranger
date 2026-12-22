#include "code_020ba154.h"
#include "code_020badb8.h"
#include "code_020b916c.h"

// Long division: quotient and remainder of dividend by divisor; either output may be NULL.
s32 BigNumberDivide(BigNumber *quotient, BigNumber *remainder, BigNumber *dividend, BigNumber *divisor,
                    BigNumberPool *pool) {
    s32 numWords;
    u32 prodHigh;
    u32 digitHigh;
    u32 *topWord;
    u32 lowProduct;
    u32 leadWord;
    s32 shift;
    u32 oldCount;
    s32 step;
    BigNumber window;
    u32 estimate;
    s32 quotWords;
    BigNumber *scaled;
    u32 nextWord;
    s32 used;
    BigNumber *numerator;
    BigNumber *denom;
    u32 *quotPtr;
    u32 divTop;
    u32 digitLow;
    u32 divNext;
    s32 denWords;
    u32 midSum;
    u32 midTerm;
    u32 divTopLow;
    u32 highProduct;
    u32 midPart;
    u32 midTotal;
    u32 trial;
    u32 nextLow;
    u32 nextHigh;

    if (divisor->mWordCount == 0 || (divisor->mWordCount == 1 && divisor->mWords[0] == 0)) {
        return 0;
    }
    if (BigNumberCompareMagnitude(dividend, divisor) < 0) {
        if (remainder) {
            if (!BigNumberCopy(remainder, dividend)) {
                return 0;
            }
        }
        if (quotient) {
            BigNumberSetWord(quotient, 0);
        }
        return 1;
    }
    scaled = &pool->mNumbers[pool->mUsedCount];
    scaled->mNegative = 0;
    numerator = &pool->mNumbers[pool->mUsedCount + 1];
    denom = &pool->mNumbers[pool->mUsedCount + 2];
    if (quotient == 0) {
        quotient = &pool->mNumbers[pool->mUsedCount + 3];
    }
    shift = 32 - BigNumberBitLength(divisor) % 32;
    if (!BigNumberShiftLeft(denom, divisor, shift)) {
        return 0;
    }
    denom->mNegative = 0;
    if (!BigNumberShiftLeft(numerator, dividend, shift + 32)) {
        return 0;
    }
    numerator->mNegative = 0;
    denWords = denom->mWordCount;
    numWords = numerator->mWordCount;
    quotWords = numWords - denWords;
    BigNumberInit(&window);
    window.mWords = numerator->mWords + quotWords;
    window.mWordCount = denWords;
    window.mWordCapacity = numerator->mWordCapacity + 1;
    divTop = denom->mWords[denWords - 1];
    if (denWords == 1) {
        divNext = 0;
    } else {
        divNext = denom->mWords[denWords - 2];
    }
    topWord = numerator->mWords + (numWords - 1);
    if (!(quotWords + 1 <= quotient->mWordCapacity ? quotient : BigNumberReserve(quotient, quotWords + 1))) {
        goto fail;
    }
    quotient->mNegative = dividend->mNegative ^ divisor->mNegative;
    quotient->mWordCount = quotWords;
    quotPtr = quotient->mWords + (quotWords - 1);
    if (!(denWords + 1 <= scaled->mWordCapacity ? scaled : BigNumberReserve(scaled, denWords + 1))) {
        goto fail;
    }
    if (BigNumberCompareMagnitude(&window, denom) >= 0) {
        if (!BigNumberSubMagnitudes(&window, &window, denom)) {
            goto fail;
        }
        *quotPtr = 1;
        quotient->mWords[quotient->mWordCount - 1] = 1;
    } else {
        quotient->mWordCount = quotient->mWordCount - 1;
    }
    quotPtr = quotPtr - 1;
    step = 0;
    if (quotWords - 1 > 0) {
        nextLow = divNext & 0xffff;
        nextHigh = (divNext >> 16) & 0xffff;
        divTopLow = divTop & 0xffff;
        for (; step < quotWords - 1; step++) {
            window.mWords = window.mWords - 1;
            window.mWordCount = window.mWordCount + 1;
            leadWord = *topWord;
            nextWord = topWord[-1];
            if (leadWord == divTop) {
                estimate = -1;
            } else {
                estimate = BigNumberDivideDoubleWord(leadWord, nextWord, divTop);
            }
            for (;;) {
                digitLow = estimate & 0xffff;
                digitHigh = (estimate >> 16) & 0xffff;
                lowProduct = nextLow * digitLow;
                midPart = digitLow * nextHigh;
                highProduct = nextHigh * digitHigh;
                midSum = digitHigh * nextLow + midPart;
                if (midSum < midPart) {
                    highProduct += 0x10000;
                }
                highProduct += (midSum >> 16) & 0xffff;
                lowProduct += (midSum & 0xffff) << 16;
                if (lowProduct < ((midSum & 0xffff) << 16)) {
                    highProduct++;
                }
                trial = divTopLow * digitLow;
                midTerm = digitLow * ((divTop >> 16) & 0xffff);
                prodHigh = ((divTop >> 16) & 0xffff) * digitHigh;
                midTotal = digitHigh * divTopLow + midTerm;
                if (midTotal < midTerm) {
                    prodHigh += 0x10000;
                }
                prodHigh += (midTotal >> 16) & 0xffff;
                trial += (midTotal & 0xffff) << 16;
                if (trial < ((midTotal & 0xffff) << 16)) {
                    prodHigh++;
                }
                trial = nextWord - trial;
                if (trial > nextWord) {
                    prodHigh += 1;
                }
                if (leadWord - prodHigh != 0) {
                    break;
                }
                if (highProduct < trial) {
                    break;
                }
                if (highProduct == trial && lowProduct <= topWord[-2]) {
                    break;
                }
                estimate = estimate - 1;
            }
            scaled->mWords[denWords] = BigNumberSetWordProduct(scaled->mWords, denom->mWords, denWords, estimate);
            for (used = denWords + 1; used > 0; used--) {
                if (scaled->mWords[used - 1] != 0) {
                    break;
                }
            }
            scaled->mWordCount = used;
            oldCount = window.mWordCount;
            BigNumberSub(&window, &window, scaled);
            numerator->mWordCount = numerator->mWordCount + window.mWordCount - oldCount;
            if (window.mNegative) {
                estimate = estimate - 1;
                oldCount = window.mWordCount;
                BigNumberAdd(&window, &window, denom);
                numerator->mWordCount = numerator->mWordCount + (window.mWordCount - oldCount);
            }
            *quotPtr-- = estimate;
            topWord = topWord - 1;
        }
    }
    BigNumberTrim(numerator);
    if (remainder) {
        u32 sign = dividend->mNegative;
        if (!BigNumberShiftRight(remainder, numerator, shift + 32)) {
            return 0;
        }
        remainder->mNegative = sign;
    }
    return 1;
fail:
    return 0;
}
