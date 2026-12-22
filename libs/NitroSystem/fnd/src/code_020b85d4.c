#include "code_020b85d4.h"
#include "code_020badb8.h"
#include "cpu_copy_fill_2.h"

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
