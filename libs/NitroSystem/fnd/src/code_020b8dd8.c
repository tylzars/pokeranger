#include "code_020b8dd8.h"
#include "code_020b9328.h"
#include "code_020badb8.h"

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
