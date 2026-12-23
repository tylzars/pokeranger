#include "big_number_modular_power.h"
#include "big_number_arithmetic.h"
#include "processor_copy_and_fill_loops.h"

static const u8 sExponent17Code[12] = {0, 8, 1, 1, 1, 4, 1, 0};
static const u8 sExponent3Code[12] = {0, 8, 1, 1, 1, 1, 1, 0};
static const u8 sExponent65537Code[12] = {0, 8, 1, 1, 1, 16, 1, 0};

static const u8 *sTrailingZeroTables[7] = {
    gTrailingZeroCounts + 63, gTrailingZeroCounts + 62, gTrailingZeroCounts + 60, gTrailingZeroCounts + 56,
    gTrailingZeroCounts + 48, gTrailingZeroCounts + 32, gTrailingZeroCounts,
};

s32 BigNumberMod(BigNumber *remainder, BigNumber *dividend, BigNumber *divisor, BigNumberPool *pool) {
    return BigNumberDivide(0, remainder, dividend, divisor, pool);
}

// Raises base to exponent modulo the modulus, by the method that suits an odd or an even modulus.
void BigNumberModPow(void *result, void *base, void *exponent, BigNumber *modulus, void *pool) {
    if (modulus->mWordCount > 0 && (*modulus->mWords & 1) != 0) {
        BigNumberModPowOdd(result, base, exponent, modulus, pool, 0);
        return;
    }
    BigNumberModPowReciprocal(result, base, exponent, modulus, pool);
}

// Sets result to value squared.
s32 BigNumberSquare(BigNumber *result, BigNumber *value, BigNumberPool *pool) {
    BigNumber *target;
    s32 outWords;
    s32 mark;
    s32 inWords;
    BigNumber *temp;
    u32 fixedScratch[24];
    BigNumber *i;
    mark = pool->mUsedCount;
    i = pool->mNumbers;
    temp = &i[mark];
    if (value != result) {
        target = result;
    } else {
        target = &pool->mNumbers[mark + 1];
    }
    inWords = value->mWordCount;
    if (inWords <= 0) {
        result->mWordCount = 0;
        return 1;
    }
    outWords = inWords * 2;
    if (((outWords <= target->mWordCapacity) ? (target) : (BigNumberReserve(target, outWords))) == 0) {
        return 0;
    }
    target->mWordCount = outWords;
    target->mNegative = 0;
    if (inWords == 4) {
        BigNumberSquareWords(target->mWords, value->mWords, 4, fixedScratch);
    } else if (inWords == 8) {
        BigNumberSquareWords(target->mWords, value->mWords, 8, fixedScratch + 8);
    } else {
        if (((outWords <= temp->mWordCapacity) ? (temp) : (BigNumberReserve(temp, outWords))) == 0) {
            return 0;
        }
        BigNumberSquareWords(target->mWords, value->mWords, inWords, temp->mWords);
    }
    if (outWords > 0) {
        if (target->mWords[outWords - 1] == 0) {
            target->mWordCount--;
        }
    }
    if (target != result) {
        BigNumberCopy(result, target);
    }
    return 1;
}

void BigNumberSquareWords(u32 *result, u32 *value, s32 total, u32 *scratch) {
    s32 i;
    s32 length;
    s32 doubled;
    u32 *cursor;
    u32 *output;
    u32 *word;
    doubled = total * 2;
    length = total;
    length--;
    result[doubled - 1] = 0;
    result[0] = result[doubled - 1];
    cursor = value;
    output = result + 1;
    if (length > 0) {
        cursor++;
        output[length] = BigNumberSetWordProduct(output, cursor, length, value[0]);
        output += 2;
    }
    i = total - 2;
    while (i > 0) {
        word = cursor;
        length--;
        cursor++;
        output[length] = BigNumberAddWordProduct(output, cursor, length, *word);
        i--;
        output += 2;
    }
    BigNumberAddWords(result, result, result, doubled);
    BigNumberSquareEachWord(scratch, value, total);
    BigNumberAddWords(result, result, scratch, doubled);
}

// Adds multiples of the modulus until the low words are zero and keeps the high words, reduced once.
void BigNumberReduceWords(u32 *result, u32 *product, u32 *modulus, s32 total, u32 inverse) {
    u32 *upper;
    u32 carry;
    u32 top;
    s32 i;
    carry = 0;
    i = 0;
    upper = product + total;
    if (total > 0) {
        do {
            top = BigNumberAddWordProduct(product, modulus, total, product[0] * inverse);
            top += carry;
            carry = top < carry ? 1 : 0;
            *upper += top;
            if (*upper < top) {
                carry++;
            }
            i++;
            product++;
            upper++;
        } while (i < total);
    }
    i = total - 1;
    if (carry == 0) {
        if (product[i] == modulus[i] && i > 0) {
            do {
                if (product[i] != modulus[i]) {
                    break;
                }
                i--;
            } while (i > 0);
        }
        carry = product[i] >= modulus[i];
    }
    if (carry != 0) {
        BigNumberSubWords(result, product, modulus, total);
        return;
    }
    for (i = 0; i < total; i++) {
        result[i] = product[i];
    }
}

// Returns the inverse of 2 to the 32 modulo an odd word, or 0.
u32 InvertWordBase(u32 modulus) {
    u32 remain;
    u32 previous;
    u32 coeff;
    u32 lastCoeff;
    u32 nextCoeff;
    s32 sign;
    u32 nextRemain;
    u32 k;
    remain = -modulus % modulus;
    previous = modulus;
    lastCoeff = 0;
    coeff = 1;
    sign = -1;
    if (remain != 0) {
        do {
            nextRemain = previous % remain;
            k = previous / remain;
            nextCoeff = k * coeff + lastCoeff;
            lastCoeff = coeff;
            previous = remain;
            coeff = nextCoeff;
            remain = nextRemain;
            sign = -sign;
        } while (nextRemain != 0);
    }
    if (sign < 0) {
        lastCoeff = modulus - lastCoeff;
    }
    if (previous != 1) {
        k = 0;
    } else {
        k = lastCoeff % modulus;
    }
    return k;
}

// Builds the window program of an exponent; 3, 17 and 65537 use fixed programs.
s32 BigNumberEncodeExponent(BigNumber *exponent, const u8 **code, s32 unused, BigNumberPool *pool) {
    s32 width;
    s32 tableSize;
    const u8 *program;
    u8 *packed;
    BigNumber *temp;
    s32 total;
    s32 size;
    temp = &pool->mNumbers[pool->mUsedCount];
    program = 0;
    total = exponent->mWordCount;
    size = total << 5;
    if (total == 0) {
        return 0;
    }
    if (total == 1) {
        if (total == 1 && exponent->mWords[0] == 0x10001) {
            program = sExponent65537Code;
        } else if (exponent->mWords[0] == 17 && total == 1) {
            program = sExponent17Code;
        } else if (exponent->mWords[0] == 3 && total == 1) {
            program = sExponent3Code;
        }
        width = 1;
        tableSize = 1;
        size = 32;
    } else if (size >= 256) {
        width = 5;
        tableSize = 16;
        size = 7;
    } else if (size >= 128) {
        tableSize = 8;
        size = 8;
        width = 4;
    } else {
        width = 3;
        tableSize = 4;
        size = 11;
    }
    size = (total * size * 2 + 7) / 4;
    if (program == 0) {
        if ((size <= temp->mWordCapacity ? temp : BigNumberReserve(temp, size)) == 0) {
            return 0;
        }
        packed = (u8 *) temp->mWords;
        size = BigNumberEncodeWindows(packed + 4, exponent, width) + 2;
        packed[0] = size >> 8;
        packed[1] = size;
        packed[2] = width;
        packed[3] = tableSize;
        program = packed;
    } else {
        size = 8;
    }
    *code = program;
    return size + 2;
}

// Writes the exponent as pairs of an odd digit and the shifts that follow it.
s32 BigNumberEncodeWindows(u8 *output, BigNumber *exponent, s32 window) {
    u8 *cursor;
    u32 highWord;
    u32 bits;
    u32 lowWord;
    u32 *source;
    u32 shifts;
    u32 consumed;
    u32 odd;
    s32 length;
    s32 wordsLeft;
    u8 *outEnd;
    u32 mask;
    const u8 *zeros;
    if (window > 6) {
        window = 6;
    }
    mask = (1 << window) - 1;
    zeros = sTrailingZeroTables[window];
    consumed = 0;
    length = (window + exponent->mWordCount * 32 - 1) / window;
    length = length * 2 + 2;
    outEnd = output + length;
    output[length] = 0;
    outEnd[-1] = 0;
    cursor = outEnd - 2;
    source = exponent->mWords;
    wordsLeft = exponent->mWordCount;
    lowWord = *source;
    source = source + 1;
    if (wordsLeft > 1) {
        highWord = *source;
        source = source + 1;
    } else {
        highWord = 0;
    }
    shifts = 0;
    bits = lowWord;
    for (;;) {
        odd = bits & mask;
        length = zeros[odd];
        if (length != 0) {
            shifts += length;
            consumed += length;
            if (consumed >= 32) {
                if (wordsLeft <= 1) {
                    goto L1;
                }
                wordsLeft--;
                lowWord = highWord;
                if (wordsLeft <= 1) {
                    highWord = 0;
                } else {
                    highWord = *source++;
                }
                consumed -= 32;
            }
            if (consumed == 0) {
                bits = lowWord;
            } else {
                bits = (lowWord >> consumed) | (highWord << (32 - consumed));
            }
            continue;
        }
    L1:
        if (odd == 0) {
            break;
        }
        cursor[0] = shifts;
        cursor[-1] = odd;
        cursor -= 2;
        if (shifts >= 256) {
            while (shifts >= 256) {
                *cursor-- = 255;
                *cursor-- = 0;
                shifts -= 256;
            }
        }
        shifts = window;
        consumed += window;
        if (consumed >= 32) {
            if (wordsLeft <= 1) {
                break;
            }
            wordsLeft--;
            lowWord = highWord;
            if (wordsLeft <= 1) {
                highWord = 0;
            } else {
                highWord = *source++;
            }
            consumed -= 32;
        }
        if (consumed == 0) {
            bits = lowWord;
        } else {
            bits = (lowWord >> consumed) | (highWord << (32 - consumed));
        }
    }
    cursor++;
    length = 2;
    while (cursor[0] != 0 || cursor[1] != 0) {
        output[0] = cursor[0];
        output[1] = cursor[1];
        cursor += 2;
        length += 2;
        output += 2;
    }
    output[0] = 0;
    output[1] = 0;
    return length;
}

// Prepares the constants of word-by-word reduction for a modulus.
s32 BigNumberReducerSet(BigNumberReducer *reducer, BigNumber *modulus, BigNumberPool *pool) {
    BigNumber inverse;
    BigNumber *factor;
    u32 lowWord;
    if (modulus->mWordCount == 0) {
        return 0;
    }
    factor = &reducer->mConversionFactor;
    if (BigNumberCopy(&reducer->mModulus, modulus) == 0) {
        return 0;
    }
    BigNumberInit(&inverse);
    reducer->mUnk_00 = 1;
    reducer->mWordCount = (BigNumberBitLength(modulus) + 31) / 32;
    if (BigNumberSetWord(factor, 0) == 0) {
        return 0;
    }
    if (BigNumberSetBit(factor, 32) != 0) {
        lowWord = modulus->mWords[0];
        if (BigNumberSetWord(&inverse, InvertWordBase(lowWord)) == 0) {
            goto end;
        }
        if (BigNumberShiftLeft(&inverse, &inverse, 32) == 0) {
            goto end;
        }
        if (inverse.mWordCount != 0 && (inverse.mWordCount != 1 || inverse.mWords[0] != 0)) {
            BigNumberSubWord(&inverse, 1);
        } else {
            if (BigNumberSetWord(&inverse, -1) == 0) {
                goto end;
            }
        }
        reducer->mNegatedInverse = BigNumberDivideDoubleWord(inverse.mWordCount >= 2 ? inverse.mWords[1] : 0,
                                                             inverse.mWordCount >= 1 ? inverse.mWords[0] : 0, lowWord);
        BigNumberSetWord(&reducer->mConversionFactor, 0);
        if (BigNumberSetBit(&reducer->mConversionFactor, reducer->mWordCount << 6) == 0) {
            goto end;
        }
        BigNumberMod(&reducer->mConversionFactor, &reducer->mConversionFactor, &reducer->mModulus, pool);
        BigNumberZeroExtend(&reducer->mConversionFactor, reducer->mWordCount);
    }
end:
    BigNumberFree(&inverse);
    return 1;
}

BigNumberReducer *BigNumberReducerCreate(void) {
    BigNumberReducer *reducer;
    reducer = AllocSignatureMemory(0x50);
    if (reducer == 0) {
        return 0;
    }
    BigNumberReducerInit(reducer);
    reducer->mFlags = 1;
    return reducer;
}

void BigNumberReducerInit(BigNumberReducer *reducer) {
    reducer->mUnk_00 = 0;
    reducer->mWordCount = 0;
    BigNumberInit(&reducer->mConversionFactor);
    BigNumberInit(&reducer->mModulus);
    BigNumberInit(&reducer->mUnk_34);
    reducer->mFlags = 0;
}

void BigNumberReducerFree(BigNumberReducer *reducer) {
    BigNumberFree(&reducer->mConversionFactor);
    BigNumberFree(&reducer->mModulus);
    BigNumberFree(&reducer->mUnk_34);
    if ((reducer->mFlags & 1) != 0) {
        FreeSignatureMemory(reducer);
    }
}

void BigNumberReciprocalInit(BigNumberReciprocal *reciprocal) {
    BigNumberInit(&reciprocal->mModulus);
    BigNumberInit(&reciprocal->mReciprocal);
    reciprocal->mModulusBits = 0;
    reciprocal->mFlags = 0;
}

void BigNumberReciprocalFree(BigNumberReciprocal *reciprocal) {
    BigNumberFree(&reciprocal->mModulus);
    BigNumberFree(&reciprocal->mReciprocal);
    if ((reciprocal->mFlags & 1) != 0) {
        FreeSignatureMemory(reciprocal);
    }
}

s32 BigNumberReciprocalSet(BigNumberReciprocal *reciprocal, BigNumber *modulus, BigNumberPool *pool) {
    BigNumberCopy(&reciprocal->mModulus, modulus);
    BigNumberSetWord(&reciprocal->mReciprocal, 0);
    reciprocal->mModulusBits = BigNumberBitLength(modulus);
    reciprocal->mShift = 0;
    return 1;
}

// Sets result to left times right modulo the reciprocal's modulus.
s32 BigNumberModMulReciprocal(BigNumber *result, BigNumber *left, BigNumber *right, BigNumberReciprocal *reciprocal,
                              BigNumberPool *pool) {
    BigNumber *product;
    s32 success;
    product = &pool->mNumbers[pool->mUsedCount++];
    success = 0;
    if (right != 0) {
        if (left == right) {
            if (BigNumberSquare(product, left, pool) == 0) {
                goto end;
            }
        } else {
            if (BigNumberMul(product, left, right, pool) == 0) {
                goto end;
            }
        }
    } else {
        product = left;
    }
    BigNumberDivideByReciprocal(0, result, product, reciprocal, pool);
    success = 1;
end:
    pool->mUsedCount--;
    return success;
}

// Divides value by the reciprocal's modulus into quotient and remainder.
s32 BigNumberDivideByReciprocal(BigNumber *quotient, BigNumber *remainder, BigNumber *value,
                                BigNumberReciprocal *reciprocal, BigNumberPool *pool) {
    s32 mark;
    s32 success;
    BigNumber *highPart;
    BigNumber *product;
    s32 valueBits;
    s32 shiftBits;
    s32 extra;
    s32 halfBits;
    s32 fixes;
    s32 isZero;
    mark = pool->mUsedCount;
    highPart = &pool->mNumbers[pool->mUsedCount++];
    product = &pool->mNumbers[pool->mUsedCount++];
    success = 0;
    if (quotient == 0) {
        quotient = &pool->mNumbers[pool->mUsedCount++];
    }
    if (remainder == 0) {
        remainder = &pool->mNumbers[pool->mUsedCount++];
    }
    if (BigNumberCompareMagnitude(value, &reciprocal->mModulus) < 0) {
        BigNumberSetWord(quotient, 0);
        BigNumberCopy(remainder, value);
        pool->mUsedCount = mark;
        return 1;
    }
    valueBits = BigNumberBitLength(value);
    shiftBits = reciprocal->mModulusBits * 2;
    if (shiftBits > valueBits) {
        valueBits = shiftBits;
        extra = 0;
    } else {
        extra = (valueBits - shiftBits) / 2;
    }
    halfBits = valueBits / 2;
    if (valueBits != reciprocal->mShift) {
        reciprocal->mShift = BigNumberComputeReciprocal(&reciprocal->mReciprocal, reciprocal, valueBits, pool);
    }
    if (BigNumberShiftRight(highPart, value, halfBits - extra) == 0) {
        goto end;
    }
    if (BigNumberMul(product, highPart, &reciprocal->mReciprocal, pool) == 0) {
        goto end;
    }
    if (BigNumberShiftRight(quotient, product, halfBits + extra) == 0) {
        goto end;
    }
    extra = 0;
    quotient->mNegative = extra;
    if (BigNumberMul(product, &reciprocal->mModulus, quotient, pool) == 0) {
        goto end;
    }
    if (BigNumberSubMagnitudes(remainder, value, product) == 0) {
        goto end;
    }
    fixes = extra;
    remainder->mNegative = fixes;
    while (BigNumberCompareMagnitude(remainder, &reciprocal->mModulus) >= 0) {
        extra = 1;
        if (fixes++ > 2) {
            goto end;
        }
        if (BigNumberSubMagnitudes(remainder, remainder, &reciprocal->mModulus) == 0) {
            goto end;
        }
        if (BigNumberAddWord(quotient, extra) == 0) {
            goto end;
        }
    }
    isZero = 1;
    if (remainder->mWordCount != 0) {
        if (remainder->mWordCount != 1 || remainder->mWords[0] != 0) {
            isZero = 0;
        }
    }
    remainder->mNegative = isZero ? 0 : value->mNegative;
    success = 1;
    quotient->mNegative = value->mNegative ^ reciprocal->mModulus.mNegative;
end:
    pool->mUsedCount = mark;
    return success;
}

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

// Raises base to exponent modulo any modulus, in windows of bits, with reduction by a reciprocal.
s32 BigNumberModPowReciprocal(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus,
                              BigNumberPool *pool) {
    BigNumberReciprocal reciprocal;
    BigNumber powers[16];
    BigNumber *square;
    BigNumber *entry;
    s32 success = 0;
    s32 filled = success;
    s32 bit;
    s32 index;
    s32 window;
    s32 lastBit;
    s32 first;
    s32 initial;
    s32 zero;
    s32 digit;
    s32 total;
    bit = BigNumberBitLength(exponent);
    if (base->mWordCount == 0 || (base->mWordCount == 1 && *base->mWords == 0)) {
        BigNumberSetWord(result, 0);
        return 1;
    }
    if (exponent->mWordCount == 0 || (exponent->mWordCount == 1 && *exponent->mWords == 0)) {
        BigNumberSetWord(result, 1);
        return 1;
    }
    if (exponent->mWordCount == 1 && *exponent->mWords == 1) {
        BigNumberCopy(result, base);
        return 1;
    }
    BigNumberReciprocalInit(&reciprocal);
    if (BigNumberReciprocalSet(&reciprocal, modulus, pool) > 0) {
        BigNumberInit(&powers[0]);
        square = &pool->mNumbers[pool->mUsedCount++];
        index = 1;
        filled = index;
        if (BigNumberMod(&powers[0], base, modulus, pool) != 0 &&
            BigNumberModMulReciprocal(square, &powers[0], &powers[0], &reciprocal, pool) != 0) {
            if (bit <= 17) {
                window = 1;
            } else if (bit >= 256) {
                window = 5;
            } else if (bit >= 128) {
                window = 4;
            } else {
                window = 3;
            }
            index = 1;
            total = index << (window - 1);
            if (total > 1) {
                entry = &powers[1];
                do {
                    BigNumberInit(entry);
                    if (BigNumberModMulReciprocal(entry, &powers[index - 1], square, &reciprocal, pool) == 0) {
                        goto end;
                    }
                    index++;
                    entry++;
                } while (index < total);
            }
            first = 1;
            filled = index;
            bit--;
            if (BigNumberSetWord(result, 1) != 0) {
                initial = 1;
                zero = 0;
                while (1) {
                    if (BigNumberTestBit(exponent, bit) == 0) {
                        if (first == 0) {
                            if (BigNumberModMulReciprocal(result, result, result, &reciprocal, pool) == 0) {
                                goto end;
                            }
                        }
                        if (bit == 0) {
                            break;
                        }
                        bit--;
                        continue;
                    }
                    digit = initial;
                    lastBit = zero;
                    index = digit;
                    if (window > 1) {
                        do {
                            if (bit - index < 0) {
                                break;
                            }
                            if (BigNumberTestBit(exponent, bit - index) != 0) {
                                digit = (digit << (index - lastBit)) | 1;
                                lastBit = index;
                            }
                            index++;
                        } while (index < window);
                    }
                    index = lastBit + 1;
                    if (first == 0) {
                        for (total = zero; total < index; total++) {
                            if (BigNumberModMulReciprocal(result, result, result, &reciprocal, pool) == 0) {
                                goto end;
                            }
                        }
                    }
                    if (BigNumberModMulReciprocal(result, result, &powers[digit >> 1], &reciprocal, pool) == 0) {
                        goto end;
                    }
                    first = zero;
                    bit -= lastBit + 1;
                    if (bit < 0) {
                        break;
                    }
                }
                success = 1;
            }
        }
    }
end:
    pool->mUsedCount--;
    for (index = 0; index < filled; index++) {
        BigNumberWipeAndFree(&powers[index]);
    }
    BigNumberReciprocalFree(&reciprocal);
    return success;
}

// Raises base to exponent modulo an odd modulus, in windows of bits, with word-by-word reduction.
s32 BigNumberModPowOdd(BigNumber *result, BigNumber *base, BigNumber *exponent, BigNumber *modulus, BigNumberPool *pool,
                       BigNumberReducer *given) {
    s32 success = 0;
    s32 mark;
    s32 tableCount;
    BigNumber *reduced;
    BigNumberReducer *reducer;
    BigNumberAbortCheck *check = 0;
    s32 step = 0;
    u32 checkArg;
    u32 zero;
    u32 *powers[16];
    const u8 *code = 0;
    s32 total;
    s32 windowsPerPair;
    s32 digit;
    s32 squares;
    s32 i;
    BigNumber *tableNumber;
    BigNumber *scratchNumber;
    BigNumber *accNumber;
    BigNumber *productNumber;
    u32 *wideWords;
    u32 *acc;
    u32 inverse;
    u32 *product;
    u32 *modWords;
    s32 needed;

    if (!(modulus->mWords[0] & 1)) {
        return 0;
    }
    mark = pool->mUsedCount;
    if (base->mWordCount == 0 || (base->mWordCount == 1 && base->mWords[0] == 0)) {
        BigNumberSetWord(result, 0);
        return 1;
    }
    if (exponent->mWordCount == 0 || (exponent->mWordCount == 1 && exponent->mWords[0] == 0)) {
        BigNumberSetWord(result, 1);
        return 1;
    }
    if (exponent->mWordCount == 1 && exponent->mWords[0] == 1) {
        BigNumberCopy(result, base);
        return 1;
    }
    reducer = given;
    if (reducer == 0) {
        reducer = BigNumberReducerCreate();
        if (!reducer) {
            goto end;
        }
        if (!BigNumberReducerSet(reducer, modulus, pool)) {
            goto end;
        }
    }
    check = pool->mAbortCheck;
    if (!BigNumberEncodeExponent(exponent, &code, 0, pool)) {
        goto end;
    }
    pool->mUsedCount = pool->mUsedCount + 1;
    tableCount = code[3];
    windowsPerPair = (code[2] + 63) / code[2];
    code += 4;
    total = reducer->mModulus.mWordCount;
    if (base->mWordCount == total && base->mWords[total - 1] < modulus->mWords[total - 1]) {
        reduced = base;
    } else if (base->mWordCount < total) {
        reduced = &pool->mNumbers[pool->mUsedCount++];
        reduced->mWordCount = base->mWordCount;
        BigNumberZeroExtend(reduced, total);
        for (i = 0; i < base->mWordCount; i++) {
            reduced->mWords[i] = base->mWords[i];
        }
    } else {
        reduced = &pool->mNumbers[pool->mUsedCount++];
        if (!BigNumberMod(reduced, base, modulus, pool)) {
            goto end;
        }
        BigNumberZeroExtend(reduced, total);
    }
    needed = tableCount * total + (exponent->mWordCount * windowsPerPair * 2 + 7) / 4;
    tableNumber = &pool->mNumbers[pool->mUsedCount++];
    scratchNumber = &pool->mNumbers[pool->mUsedCount++];
    accNumber = &pool->mNumbers[pool->mUsedCount++];
    productNumber = &pool->mNumbers[pool->mUsedCount++];
    if (!(total <= result->mWordCapacity ? result : BigNumberReserve(result, total))) {
        goto end;
    }
    if (!(total * 4 <= scratchNumber->mWordCapacity ? scratchNumber : BigNumberReserve(scratchNumber, total * 4))) {
        goto end;
    }
    if (!(total * 2 <= accNumber->mWordCapacity ? accNumber : BigNumberReserve(accNumber, total * 2))) {
        goto end;
    }
    if (!(needed <= tableNumber->mWordCapacity ? tableNumber : BigNumberReserve(tableNumber, needed))) {
        goto end;
    }
    if (!(total * 2 <= productNumber->mWordCapacity ? productNumber : BigNumberReserve(productNumber, total * 2))) {
        goto end;
    }
    wideWords = scratchNumber->mWords;
    acc = accNumber->mWords;
    product = productNumber->mWords;
    inverse = reducer->mNegatedInverse;
    modWords = reducer->mModulus.mWords;
    powers[0] = tableNumber->mWords;
    BigNumberMulWords(product, reduced->mWords, total, reducer->mConversionFactor.mWords, total);
    BigNumberReduceWords(powers[0], product, modWords, total, inverse);
    if (tableCount > 1) {
        BigNumberSquareWords(product, powers[0], total, wideWords);
        BigNumberReduceWords(wideWords, product, modWords, total, inverse);
        for (i = 1; i < tableCount; i++) {
            powers[i] = powers[i - 1] + total;
            BigNumberMulWords(product, powers[i - 1], total, wideWords, total);
            BigNumberReduceWords(powers[i], product, modWords, total, inverse);
        }
    }
    digit = *code++;
    squares = *code++;
    if (squares == 255 && digit == 0) {
        digit = *code++;
        while (*code == 255 && digit == 0) {
            squares += 256;
            code++;
            digit = *code++;
        }
        squares += *code++ + 1;
    }
    MI_CpuCopy8(powers[digit >> 1], acc, total * sizeof(u32));
    if (squares != 0) {
        checkArg = 255;
        zero = 0;
        do {
            if (check) {
                if (check->mCallback(check, checkArg, step++)) {
                    goto end;
                }
            }
            if (pool->mFlags & BIG_NUMBER_POOL_ABORT) {
                goto end;
            }
            for (i = zero; i < squares; i++) {
                BigNumberSquareWords(product, acc, total, wideWords);
                BigNumberReduceWords(acc, product, modWords, total, inverse);
            }
            digit = *code++;
            squares = *code++;
            if (squares == 255 && digit == 0) {
                digit = *code++;
                while (*code == 255 && digit == 0) {
                    squares += 256;
                    code++;
                    digit = *code++;
                }
                squares += *code++ + 1;
            }
            if (digit == 0 && squares == 0) {
                break;
            }
            if (squares != 0 || digit != 1) {
                BigNumberMulWords(product, acc, total, powers[digit >> 1], total);
                BigNumberReduceWords(acc, product, modWords, total, inverse);
            } else {
                BigNumberMulWords(product, acc, total, reduced->mWords, total);
                BigNumberReduceWords(result->mWords, product, modWords, total, inverse);
                goto fin;
            }
        } while (squares != 0);
    }
    for (i = total; i < total * 2; i++) {
        acc[i] = 0;
    }
    BigNumberReduceWords(result->mWords, acc, modWords, total, inverse);
fin:
    if (pool->mFlags & BIG_NUMBER_POOL_ABORT) {
        goto end;
    }
    result->mWordCount = total;
    BigNumberTrim(result);
    success = 1;
end:
    if (check) {
        if (check->mCallback(check, 255, -1)) {
            success = 0;
        }
    }
    if (given == 0 && reducer != 0) {
        BigNumberReducerFree(reducer);
    }
    pool->mUsedCount = mark;
    return success;
}
