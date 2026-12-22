#include "code_020ba6f4.h"
#include "code_020badb8.h"

// Signed addition.
s32 BigNumberAdd(BigNumber *result, BigNumber *left, BigNumber *right) {
    BigNumber *swap;
    if ((left->mNegative ^ right->mNegative) != 0) {
        if (left->mNegative != 0) {
            swap = left;
            left = right;
            right = swap;
        }
        if (BigNumberCompareMagnitude(left, right) < 0) {
            if (BigNumberSubMagnitudes(result, right, left) == 0) {
                return 0;
            }
            result->mNegative = 1;
        } else {
            if (BigNumberSubMagnitudes(result, left, right) == 0) {
                return 0;
            }
            result->mNegative = 0;
        }
        return 1;
    }
    if (left->mNegative != 0) {
        result->mNegative = 1;
    } else {
        result->mNegative = 0;
    }
    if (BigNumberAddMagnitudes(result, left, right) == 0) {
        return 0;
    }
    return 1;
}

s32 BigNumberAddMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right) {
    BigNumber *swap;
    s32 shortWords;
    s32 longWords;
    s32 unused;
    u32 *longPtr;
    u32 *outPtr;
    u32 *shortPtr;
    u32 *slot;
    u32 word;
    u32 stored;
    s32 carry;
    if (left->mWordCount < right->mWordCount) {
        swap = left;
        left = right;
        right = swap;
    }
    longWords = left->mWordCount;
    shortWords = right->mWordCount;
    if ((longWords + 1 <= result->mWordCapacity ? result : BigNumberReserve(result, longWords + 1)) == 0) {
        return 0;
    }
    result->mWordCount = longWords;
    longPtr = left->mWords;
    outPtr = result->mWords;
    shortPtr = right->mWords;
    carry = BigNumberAddWords(outPtr, longPtr, shortPtr, shortWords);
    outPtr += shortWords;
    longPtr += shortWords;
    if (carry != 0) {
        while (shortWords < longWords) {
            word = *longPtr++;
            slot = outPtr;
            *outPtr++ = word + 1;
            stored = *slot;
            shortWords++;
            if (stored >= word) {
                carry = 0;
                break;
            }
        }
        if (shortWords >= longWords) {
            if (carry != 0) {
                *outPtr++ = 1;
                result->mWordCount++;
            }
        }
    }
    if (outPtr != longPtr) {
        while (shortWords < longWords) {
            *outPtr++ = *longPtr++;
            shortWords++;
        }
    }
    return 1;
}

s32 BigNumberSubMagnitudes(BigNumber *result, BigNumber *left, BigNumber *right) {
    s32 longWords;
    u32 word;
    s32 shortWords;
    u32 *leftPtr;
    u32 *rightPtr;
    u32 *outPtr;
    u32 other;
    s32 index;
    s32 borrow;
    shortWords = right->mWordCount;
    longWords = left->mWordCount;
    if (longWords < shortWords) {
        return 0;
    }
    if ((longWords <= result->mWordCapacity ? result : BigNumberReserve(result, longWords)) == 0) {
        return 0;
    }
    borrow = 0;
    index = 0;
    leftPtr = left->mWords;
    rightPtr = right->mWords;
    outPtr = result->mWords;
    if (shortWords > 0) {
        do {
            word = *leftPtr++;
            other = *rightPtr++;
            if (borrow != 0) {
                borrow = word <= other;
                word = word - other - 1;
            } else {
                borrow = word < other;
                word = word - other;
            }
            *outPtr++ = word;
            index++;
        } while (index < shortWords);
    }
    if (borrow != 0) {
        while (index < longWords) {
            word = *leftPtr++;
            other = word - 1;
            index++;
            *outPtr++ = other;
            if (word > other) {
                break;
            }
        }
    }
    if (outPtr != leftPtr) {
        for (;;) {
            if (index >= longWords) {
                break;
            }
            outPtr[0] = leftPtr[0];
            if (index + 1 >= longWords) {
                break;
            }
            outPtr[1] = leftPtr[1];
            if (index + 2 >= longWords) {
                break;
            }
            outPtr[2] = leftPtr[2];
            index += 3;
            if (index++ >= longWords) {
                break;
            }
            outPtr[3] = leftPtr[3];
            leftPtr += 4;
            outPtr += 4;
        }
    }
    result->mWordCount = longWords;
    BigNumberTrim(result);
    return 1;
}

// Signed subtraction of right from left.
s32 BigNumberSub(BigNumber *result, BigNumber *left, BigNumber *right) {
    BigNumber *swap;
    s32 rightWords;
    s32 total;
    s32 sign;
    s32 addMags;
    addMags = 0;
    sign = 0;
    if (left->mNegative != 0) {
        if (right->mNegative != 0) {
            swap = left;
            left = right;
            right = swap;
        } else {
            addMags = 1;
            sign = addMags;
        }
    } else if (right->mNegative != 0) {
        addMags = 1;
    }
    if (addMags != 0) {
        if (BigNumberAddMagnitudes(result, left, right) == 0) {
            return 0;
        }
        result->mNegative = sign;
        return 1;
    }
    rightWords = right->mWordCount;
    total = left->mWordCount;
    if (total <= rightWords) {
        total = rightWords;
    }
    if ((total <= result->mWordCapacity ? result : BigNumberReserve(result, total)) == 0) {
        return 0;
    }
    if (BigNumberCompareMagnitude(left, right) < 0) {
        if (BigNumberSubMagnitudes(result, right, left) == 0) {
            return 0;
        }
        result->mNegative = 1;
    } else {
        if (BigNumberSubMagnitudes(result, left, right) == 0) {
            return 0;
        }
        result->mNegative = 0;
    }
    return 1;
}

// Signed multiplication.
s32 BigNumberMul(BigNumber *result, BigNumber *left, BigNumber *right, BigNumberPool *pool) {
    s32 total;
    s32 leftWords;
    s32 rightWords;
    s32 sign;
    BigNumber *product;
    leftWords = left->mWordCount;
    rightWords = right->mWordCount;
    if (leftWords == 0 || rightWords == 0) {
        BigNumberSetWord(result, 0);
        return 1;
    }
    total = leftWords + rightWords;
    sign = left->mNegative ^ right->mNegative;
    if (result == left || result == right) {
        product = &pool->mNumbers[pool->mUsedCount + 1];
    } else {
        product = result;
    }
    if ((total <= product->mWordCapacity ? product : BigNumberReserve(product, total)) == 0) {
        return 0;
    }
    product->mWordCount = total;
    BigNumberMulWords(product->mWords, left->mWords, leftWords, right->mWords, rightWords);
    result->mNegative = sign;
    BigNumberTrim(product);
    if (result != product) {
        BigNumberCopy(result, product);
    }
    return 1;
}

void BigNumberMulWords(u32 *dest, u32 *left, s32 leftWords, u32 *right, s32 rightWords) {
    u32 *upper;
    s32 temp;
    u32 *tempWords;
    if (leftWords < rightWords) {
        temp = leftWords;
        leftWords = rightWords;
        rightWords = temp;
        tempWords = left;
        left = right;
        right = tempWords;
    }
    upper = dest + leftWords;
    dest[leftWords] = BigNumberSetWordProduct(dest, left, leftWords, right[0]);
    while (1) {
        if (rightWords - 1 <= 0) {
            return;
        }
        upper[1] = BigNumberAddWordProduct(dest + 1, left, leftWords, right[1]);
        if (rightWords - 2 <= 0) {
            return;
        }
        upper[2] = BigNumberAddWordProduct(dest + 2, left, leftWords, right[2]);
        if (rightWords - 3 <= 0) {
            return;
        }
        upper[3] = BigNumberAddWordProduct(dest + 3, left, leftWords, right[3]);
        rightWords -= 4;
        if (rightWords <= 0) {
            return;
        }
        upper[4] = BigNumberAddWordProduct(dest + 4, left, leftWords, right[4]);
        upper += 4;
        dest += 4;
        right += 4;
    }
}
