#include "big_number_arithmetic.h"
#include "big_number_modular_power.h"
#include "processor_copy_and_fill_loops.h"

static const s8 sNibbleBitLength[16] = {0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4};
const u8 gTrailingZeroCounts[0x40] = {
    6, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
    5, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0, 4, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0,
};

s32 GetWordBitLength(u32 value) {
    u32 topPart;
    s32 shift;
    if (value & 0xffff0000) {
        if (value & 0xff000000) {
            shift = 24;
        } else {
            shift = 16;
        }
    } else {
        if (value & 0xff00) {
            shift = 8;
        } else {
            shift = 0;
        }
    }
    topPart = value >> shift;
    if ((topPart & 0xf0) != 0) {
        topPart >>= 4;
        return sNibbleBitLength[topPart] + shift + 4;
    }
    return sNibbleBitLength[topPart] + shift;
}

s32 BigNumberBitLength(BigNumber *number) {
    s32 topIndex;
    if (number->mWordCount == 0) {
        return 0;
    }
    topIndex = number->mWordCount - 1;
    return GetWordBitLength(number->mWords[topIndex]) + (topIndex << 5);
}

void BigNumberWipeAndFree(BigNumber *number) {
    if (number == 0) {
        return;
    }
    BigNumberWipe(number);
    BigNumberFree(number);
}

void BigNumberFree(BigNumber *number) {
    if (number == 0) {
        return;
    }
    if (number->mWords != 0 && (number->mFlags & BIG_NUMBER_WORDS_FIXED) == 0) {
        FreeSignatureMemory(number->mWords);
    }
    number->mFlags |= BIG_NUMBER_FREED;
    if (number->mFlags & BIG_NUMBER_STRUCT_ALLOCATED) {
        FreeSignatureMemory(number);
    }
}

void BigNumberZeroExtend(BigNumber *number, s32 wordTotal) {
    s32 index;
    if (number->mWordCount >= wordTotal) {
        return;
    }
    if (wordTotal > number->mWordCapacity) {
        BigNumberReserve(number, wordTotal);
    }
    if (number->mWords == 0) {
        return;
    }
    index = number->mWordCount;
    if (index >= wordTotal) {
        return;
    }
    do {
        number->mWords[index] = 0;
        index++;
    } while (index < wordTotal);
}

void BigNumberTrim(BigNumber *number) {
    s32 used = number->mWordCount;
    u32 *top;
    if (used <= 0) {
        return;
    }
    top = &number->mWords[used - 1];
    while (used > 0) {
        if (*top-- != 0) {
            return;
        }
        number->mWordCount = number->mWordCount - 1;
        used = number->mWordCount;
    }
}

void BigNumberInit(BigNumber *number) {
    MI_CpuFill8(number, 0, 20);
}

BigNumber *BigNumberCreate(void) {
    BigNumber *number = AllocSignatureMemory(20);
    if (number == 0) {
        return 0;
    }
    number->mFlags = BIG_NUMBER_STRUCT_ALLOCATED;
    number->mWordCount = 0;
    number->mNegative = 0;
    number->mWordCapacity = 0;
    number->mWords = 0;
    return number;
}

BigNumberPool *BigNumberPoolCreate(void) {
    BigNumberPool *pool = AllocSignatureMemory(sizeof(*pool));
    if (pool == 0) {
        return 0;
    }
    BigNumberPoolInit(pool);
    pool->mFlags = BIG_NUMBER_POOL_ALLOCATED;
    return pool;
}

void BigNumberPoolInit(BigNumberPool *pool) {
    MI_CpuFill8(pool, 0, sizeof(*pool));
    pool->mUsedCount = 0;
    pool->mFlags = 0;
}

void BigNumberPoolFree(BigNumberPool *pool) {
    s32 i;
    BigNumber *number = pool->mNumbers;
    for (i = 0; i < 12; i++) {
        BigNumberWipeAndFree(number);
        number++;
    }
    if (pool->mFlags & BIG_NUMBER_POOL_ALLOCATED) {
        FreeSignatureMemory(pool);
    }
}

// Grows the word array to hold wordTotal words; fails when the words are fixed.
BigNumber *BigNumberReserve(BigNumber *number, s32 wordTotal) {
    u32 *words;
    if (wordTotal > number->mWordCapacity) {
        if (number->mFlags & BIG_NUMBER_WORDS_FIXED) {
            return 0;
        }
        words = AllocSignatureMemory((wordTotal + 1) << 2);
        if (words == 0) {
            return 0;
        }
        if (number->mWords != 0) {
            MI_CpuCopy8(number->mWords, words, number->mWordCount << 2);
            FreeSignatureMemory(number->mWords);
        }
        number->mWords = words;
        number->mWordCapacity = wordTotal;
    }
    return number;
}

BigNumber *BigNumberCopy(BigNumber *dest, BigNumber *source) {
    if (dest == source) {
        return dest;
    }
    if ((source->mWordCount > dest->mWordCapacity ? BigNumberReserve(dest, source->mWordCount) : dest) == 0) {
        return 0;
    }
    MI_CpuCopy8(source->mWords, dest->mWords, source->mWordCount << 2);
    dest->mWordCount = source->mWordCount;
    if (dest->mWordCount == 0) {
        if (dest->mWords != 0) {
            dest->mWords[0] = 0;
        }
    }
    dest->mNegative = source->mNegative;
    return dest;
}

void BigNumberWipe(BigNumber *number) {
    if (number->mWords != 0) {
        MI_CpuFill8(number->mWords, 0, number->mWordCapacity << 2);
    }
    number->mWordCount = 0;
    number->mNegative = 0;
}

s32 BigNumberSetWord(BigNumber *number, u32 value) {
    if ((number->mWordCapacity >= 1 ? number : BigNumberReserve(number, 2)) == 0) {
        return 0;
    }
    number->mNegative = 0;
    number->mWordCount = 0;
    number->mWords[0] = value;
    if (number->mWords[0] != 0) {
        number->mWordCount = 1;
    }
    return 1;
}

// Reads a number from bytes, most significant first.
BigNumber *BigNumberFromBytes(const u8 *bytes, s32 length, BigNumber *number) {
    u32 word;
    s32 bitTotal;
    s32 wordIndex;
    u32 byteIndex;
    if (number == 0) {
        number = BigNumberCreate();
    }
    if (number == 0) {
        return 0;
    }
    word = 0;
    if (length == 0) {
        number->mWordCount = word;
        return number;
    }
    bitTotal = (length + 2) << 3;
    if ((((bitTotal + 31) / 32) <= number->mWordCapacity ? number : BigNumberReserve(number, bitTotal / 32 + 1)) == 0) {
        return 0;
    }
    byteIndex = length;
    byteIndex -= 1;
    wordIndex = (byteIndex >> 2) + 1;
    number->mWordCount = wordIndex;
    byteIndex = (u32) byteIndex & 3;
    while (length-- != 0) {
        word = *bytes++ | (word << 8);
        if (byteIndex-- == 0) {
            wordIndex--;
            number->mWords[wordIndex] = word;
            word = 0;
            byteIndex = 3;
        }
    }
    BigNumberTrim(number);
    return number;
}

// Writes the number as bytes, most significant first, and returns their count.
s32 BigNumberToBytes(BigNumber *number, u8 *output) {
    s32 byteTotal;
    s32 byteIndex;
    byteTotal = (BigNumberBitLength(number) + 7) / 8;
    byteIndex = byteTotal - 1;
    if (byteTotal > 0) {
        do {
            *output = number->mWords[byteIndex / 4] >> ((byteIndex % 4) * 8);
            output++;
        } while (byteIndex-- > 0);
    }
    return byteTotal;
}

// Returns a positive, zero or negative value from the sizes of the two numbers, signs ignored.
s32 BigNumberCompareMagnitude(BigNumber *left, BigNumber *right) {
    s32 order = left->mWordCount - right->mWordCount;
    u32 *leftWords;
    u32 *rightWords;
    if (order != 0) {
        return order;
    }
    order = left->mWordCount - 1;
    leftWords = left->mWords;
    rightWords = right->mWords;
    for (; order >= 0; order--) {
        u32 x = leftWords[order];
        u32 y = rightWords[order];
        if (x != y) {
            if (x > y) {
                return 1;
            }
            return -1;
        }
    }
    return 0;
}

s32 BigNumberSetBit(BigNumber *number, s32 bit) {
    s32 wordIndex = bit / 32;
    s32 bitIndex = bit % 32;
    s32 index;
    if (number->mWordCount <= wordIndex) {
        if (((wordIndex + 1) > number->mWordCapacity ? BigNumberReserve(number, wordIndex + 1) : number) == 0) {
            return 0;
        }
        for (index = number->mWordCount; index < wordIndex + 1; index++) {
            number->mWords[index] = 0;
        }
        number->mWordCount = wordIndex + 1;
    }
    number->mWords[wordIndex] |= 1 << bitIndex;
    return 1;
}

s32 BigNumberTestBit(BigNumber *number, s32 bit) {
    s32 wordIndex;
    s32 bitIndex;
    if (bit < 0) {
        return 0;
    }
    wordIndex = bit / 32;
    bitIndex = bit % 32;
    if (number->mWordCount <= wordIndex) {
        return 0;
    }
    if ((1 << bitIndex) & number->mWords[wordIndex]) {
        return 1;
    }
    return 0;
}

u32 BigNumberAddWordProduct(u32 *accum, u32 *source, s32 total, u32 factor) {
    u32 factorLow;
    u32 factorHigh;
    u32 carry = 0;
    if (total <= 0) {
        return carry;
    }
    factorLow = factor & 0xffff;
    factorHigh = (factor >> 16) & 0xffff;
    for (;;) {
        {
            u32 high;
            u32 x;
            u32 y;
            u32 cross;
            u32 middle;
            u32 low;
            u32 sum;
            x = source[0] & 0xffff;
            y = (source[0] >> 16) & 0xffff;
            cross = factorLow * y;
            middle = factorHigh * x + cross;
            low = x * factorLow;
            high = y * factorHigh;
            if (middle < cross) {
                high += 0x10000;
            }
            high += middle >> 16 & 0xffff;
            low += (middle & 0xffff) << 16;
            if (low < ((middle & 0xffff) << 16)) {
                high++;
            }
            sum = low + carry;
            if (sum < carry) {
                high++;
            }
            sum += accum[0];
            if (sum < accum[0]) {
                high++;
            }
            accum[0] = sum;
            carry = high;
        }
        if (total - 1 == 0) {
            break;
        }
        {
            u32 high;
            u32 x;
            u32 y;
            u32 cross;
            u32 middle;
            u32 low;
            u32 sum;
            x = source[1] & 0xffff;
            y = (source[1] >> 16) & 0xffff;
            cross = factorLow * y;
            middle = factorHigh * x + cross;
            low = x * factorLow;
            high = y * factorHigh;
            if (middle < cross) {
                high += 0x10000;
            }
            high += middle >> 16 & 0xffff;
            low += (middle & 0xffff) << 16;
            if (low < ((middle & 0xffff) << 16)) {
                high++;
            }
            sum = low + carry;
            if (sum < carry) {
                high++;
            }
            sum += accum[1];
            if (sum < accum[1]) {
                high++;
            }
            accum[1] = sum;
            carry = high;
        }
        if (total - 2 == 0) {
            break;
        }
        {
            u32 high;
            u32 x;
            u32 y;
            u32 cross;
            u32 middle;
            u32 low;
            u32 sum;
            x = source[2] & 0xffff;
            y = (source[2] >> 16) & 0xffff;
            cross = factorLow * y;
            middle = factorHigh * x + cross;
            low = x * factorLow;
            high = y * factorHigh;
            if (middle < cross) {
                high += 0x10000;
            }
            high += middle >> 16 & 0xffff;
            low += (middle & 0xffff) << 16;
            if (low < ((middle & 0xffff) << 16)) {
                high++;
            }
            sum = low + carry;
            if (sum < carry) {
                high++;
            }
            sum += accum[2];
            if (sum < accum[2]) {
                high++;
            }
            accum[2] = sum;
            carry = high;
        }
        if (total - 3 == 0) {
            break;
        }
        {
            u32 high;
            u32 x;
            u32 y;
            u32 cross;
            u32 middle;
            u32 low;
            u32 sum;
            x = source[3] & 0xffff;
            y = (source[3] >> 16) & 0xffff;
            cross = factorLow * y;
            middle = factorHigh * x + cross;
            low = x * factorLow;
            high = y * factorHigh;
            if (middle < cross) {
                high += 0x10000;
            }
            high += middle >> 16 & 0xffff;
            low += (middle & 0xffff) << 16;
            if (low < ((middle & 0xffff) << 16)) {
                high++;
            }
            sum = low + carry;
            if (sum < carry) {
                high++;
            }
            sum += accum[3];
            if (sum < accum[3]) {
                high++;
            }
            accum[3] = sum;
            carry = high;
        }
        total -= 4;
        if (total == 0) {
            break;
        }
        source += 4;
        accum += 4;
    }
    return carry;
}

u32 BigNumberSetWordProduct(u32 *dest, u32 *source, s32 total, u32 factor) {
    u32 topWord;
    u32 upperWord;
    u32 carry = 0;
    u32 x;
    u32 y;
    u32 cross;
    u32 middle;
    u32 highWord;
    u32 highHalf;
    if (total <= 0) {
        return carry;
    }
    for (;;) {
        u32 low;
        y = (source[0] >> 16) & 0xffff;
        cross = (factor & 0xffff) * y;
        x = source[0] & 0xffff;
        middle = (factor >> 16 & 0xffff) * x + cross;
        low = x * (factor & 0xffff);
        highWord = y * (factor >> 16 & 0xffff);
        if (middle < cross) {
            highWord += 0x10000;
        }
        highWord += middle >> 16 & 0xffff;
        low += (middle & 0xffff) << 16;
        if (low < ((middle & 0xffff) << 16)) {
            highWord++;
        }
        low = (u32) (low + carry);
        if (low < carry) {
            highWord++;
        }
        dest[0] = low;
        carry = highWord;
        if (total - 1 == 0) {
            break;
        }
        highHalf = (source[1] >> 16) & 0xffff;
        cross = (factor & 0xffff) * highHalf;
        x = source[1] & 0xffff;
        middle = (factor >> 16 & 0xffff) * x + cross;
        low = x * (factor & 0xffff);
        upperWord = highHalf * (factor >> 16 & 0xffff);
        if (middle < cross) {
            upperWord += 0x10000;
        }
        upperWord += middle >> 16 & 0xffff;
        low += (middle & 0xffff) << 16;
        if (low < ((middle & 0xffff) << 16)) {
            upperWord++;
        }
        low += carry;
        dest[1] = low;
        if (low < carry) {
            upperWord++;
        }
        carry = upperWord;
        if (total - 2 == 0) {
            break;
        }
        highHalf = (source[2] >> 16) & 0xffff;
        cross = (factor & 0xffff) * highHalf;
        x = source[2] & 0xffff;
        middle = (factor >> 16 & 0xffff) * x + cross;
        low = x * (factor & 0xffff);
        upperWord = highHalf * (factor >> 16 & 0xffff);
        if (middle < cross) {
            upperWord += 0x10000;
        }
        upperWord += middle >> 16 & 0xffff;
        low += (middle & 0xffff) << 16;
        if (low < ((middle & 0xffff) << 16)) {
            upperWord++;
        }
        low = (u32) (low + carry);
        if (low < carry) {
            upperWord++;
        }
        dest[2] = low;
        carry = upperWord;
        if (total - 3 == 0) {
            break;
        }
        highHalf = (source[3] >> 16) & 0xffff;
        cross = (factor & 0xffff) * highHalf;
        x = source[3] & 0xffff;
        middle = (factor >> 16 & 0xffff) * x + cross;
        low = x * (factor & 0xffff);
        topWord = highHalf * (factor >> 16 & 0xffff);
        if (middle < cross) {
            topWord += 0x10000;
        }
        topWord += middle >> 16 & 0xffff;
        low += (middle & 0xffff) << 16;
        if (low < ((middle & 0xffff) << 16)) {
            topWord++;
        }
        low += carry;
        dest[3] = low;
        if (low < carry) {
            topWord++;
        }
        carry = topWord;
        total -= 4;
        if (total == 0) {
            break;
        }
        source += 4;
        dest += 4;
    }
    return carry;
}

void BigNumberSquareEachWord(u32 *dest, u32 *source, s32 total) {
    u32 x;
    u32 y;
    u32 cross;
    u32 low;
    u32 high;
    if (total <= 0) {
        return;
    }
    for (;;) {
        x = source[0] & 0xffff;
        y = (source[0] >> 16) & 0xffff;
        cross = x * y;
        low = x * x;
        high = y * y;
        high += ((cross & 0xffff8000) >> 15);
        low += ((cross & 0xffff) << 17);
        if (low < ((cross & 0xffff) << 17)) {
            high++;
        }
        dest[0] = low;
        dest[1] = high;
        if (total - 1 == 0) {
            break;
        }
        x = source[1] & 0xffff;
        y = (source[1] >> 16) & 0xffff;
        cross = x * y;
        low = x * x;
        high = y * y;
        high += ((cross & 0xffff8000) >> 15);
        low += ((cross & 0xffff) << 17);
        if (low < ((cross & 0xffff) << 17)) {
            high++;
        }
        dest[2] = low;
        dest[3] = high;
        if (total - 2 == 0) {
            break;
        }
        x = source[2] & 0xffff;
        y = (source[2] >> 16) & 0xffff;
        cross = x * y;
        low = x * x;
        high = y * y;
        high += ((cross & 0xffff8000) >> 15);
        low += ((cross & 0xffff) << 17);
        if (low < ((cross & 0xffff) << 17)) {
            high++;
        }
        dest[4] = low;
        dest[5] = high;
        if (total - 3 == 0) {
            break;
        }
        x = source[3] & 0xffff;
        y = (source[3] >> 16) & 0xffff;
        cross = x * y;
        low = x * x;
        high = y * y;
        high += ((cross & 0xffff8000) >> 15);
        low += ((cross & 0xffff) << 17);
        if (low < ((cross & 0xffff) << 17)) {
            high++;
        }
        dest[6] = low;
        dest[7] = high;
        total -= 4;
        if (total == 0) {
            break;
        }
        source += 4;
        dest += 8;
    }
}

u32 BigNumberAddWords(u32 *dest, u32 *left, u32 *right, s32 total) {
    u32 carry;
    u32 x;
    u32 y;
    u32 z;
    if (total <= 0) {
        return 0;
    }
    carry = 0;
    do {
        x = left[0] + carry;
        carry = x < carry ? 1 : 0;
        y = x + right[0];
        carry += y < x ? 1 : 0;
        dest[0] = y;
        if (total - 1 <= 0) {
            break;
        }
        x = left[1] + carry;
        carry = x < carry ? 1 : 0;
        y = x + right[1];
        dest[1] = y;
        carry += y < x ? 1 : 0;
        if (total - 2 <= 0) {
            break;
        }
        x = left[2] + carry;
        carry = x < carry ? 1 : 0;
        y = x + right[2];
        dest[2] = y;
        carry += y < x ? 1 : 0;
        if (total - 3 <= 0) {
            break;
        }
        x = left[3] + carry;
        carry = x < carry ? 1 : 0;
        y = x + right[3];
        dest[3] = y;
        carry += y < x ? 1 : 0;
        total -= 4;
        if (total <= 0) {
            break;
        }
        left += 4;
        right += 4;
        dest += 4;
    } while (1);
    return carry;
}

u32 BigNumberSubWords(u32 *dest, u32 *left, u32 *right, s32 total) {
    u32 borrow;
    u32 x;
    u32 y;
    if (total <= 0) {
        return 0;
    }
    borrow = 0;
    do {
        x = left[0];
        y = right[0];
        dest[0] = x - y - borrow;
        if (x != y) {
            borrow = x < y ? 1 : 0;
        }
        if (total - 1 <= 0) {
            break;
        }
        x = left[1];
        y = right[1];
        dest[1] = x - y - borrow;
        if (x != y) {
            borrow = x < y ? 1 : 0;
        }
        if (total - 2 <= 0) {
            break;
        }
        x = left[2];
        y = right[2];
        dest[2] = x - y - borrow;
        if (x != y) {
            borrow = x < y ? 1 : 0;
        }
        if (total - 3 <= 0) {
            break;
        }
        x = left[3];
        y = right[3];
        dest[3] = x - y - borrow;
        if (x != y) {
            borrow = x < y ? 1 : 0;
        }
        total -= 4;
        if (total <= 0) {
            break;
        }
        left += 4;
        right += 4;
        dest += 4;
    } while (1);
    return borrow;
}

s32 BigNumberShiftLeft(BigNumber *dest, BigNumber *source, s32 shift) {
    s32 wordShift = shift / 32;
    s32 bitShift;
    s32 carryShift;
    s32 index;
    u32 *input;
    u32 *output;
    u32 word;
    u32 merged;
    if (((source->mWordCount + wordShift + 1) > dest->mWordCapacity
             ? BigNumberReserve(dest, source->mWordCount + wordShift + 1)
             : dest) == 0) {
        return 0;
    }
    dest->mNegative = source->mNegative;
    bitShift = shift % 32;
    input = source->mWords;
    output = dest->mWords;
    output[source->mWordCount + wordShift] = 0;
    carryShift = 32 - bitShift;
    if (bitShift == 0) {
        for (index = source->mWordCount - 1; index >= 0; index--) {
            output[wordShift + index] = input[index];
        }
    } else {
        for (index = source->mWordCount - 1; index >= 0; index--) {
            word = input[index];
            merged = output[wordShift + index + 1];
            merged |= word >> carryShift;
            output[wordShift + index + 1] = merged;
            output[wordShift + index] = word << bitShift;
        }
    }
    MI_CpuFill8(output, 0, wordShift << 2);
    dest->mWordCount = source->mWordCount + wordShift + 1;
    BigNumberTrim(dest);
    return 1;
}

s32 BigNumberShiftRight(BigNumber *dest, BigNumber *source, s32 shift) {
    s32 wordShift = shift / 32;
    s32 carryShift;
    s32 bitShift = shift % 32;
    s32 count;
    u32 *input;
    u32 *output;
    u32 word;
    s32 index;
    carryShift = 32 - bitShift;
    if (wordShift > source->mWordCount) {
        BigNumberSetWord(dest, 0);
        return 1;
    }
    if (dest != source) {
        if ((source->mWordCount - wordShift + 2 > dest->mWordCapacity
                 ? BigNumberReserve(dest, source->mWordCount - wordShift + 2)
                 : dest) == 0) {
            return 0;
        }
        dest->mNegative = source->mNegative;
    }
    input = source->mWords + wordShift;
    output = dest->mWords;
    count = source->mWordCount - wordShift;
    dest->mWordCount = count;
    if (bitShift == 0) {
        for (index = count + 1; index > 0; index--) {
            *output++ = *input++;
        }
    } else {
        word = *input++;
        for (index = 1; index < count; index++) {
            u32 low = word >> bitShift;
            word = *input++;
            *output++ = low | (word << carryShift);
        }
        *output = word >> bitShift;
        output[1] = 0;
    }
    BigNumberTrim(dest);
    return 1;
}

s32 BigNumberAddWord(BigNumber *number, u32 value) {
    u32 *words;
    u32 low;
    s32 index;
    if (value == 0) {
        return 1;
    }
    if (number->mNegative != 0) {
        if (number->mWordCount > 1) {
            s32 result;
            number->mNegative = 0;
            result = BigNumberSubWord(number, value);
            number->mNegative = 1;
            return result;
        }
        words = number->mWords;
        low = words[0];
        if (low > value) {
            words[0] = low - value;
        } else if (low < value) {
            number->mNegative = 0;
            number->mWords[0] = value - low;
        } else {
            number->mNegative = 0;
            number->mWordCount = 0;
        }
        return 1;
    }
    if ((number->mWordCount + 1 > number->mWordCapacity ? BigNumberReserve(number, number->mWordCount + 1) : number) ==
        0) {
        return 0;
    }
    number->mWords[number->mWordCount] = 0;
    index = 0;
    do {
        u32 sum = value + number->mWords[index];
        number->mWords[index] = sum;
        if (value > sum) {
            value = 1;
            index++;
        } else {
            break;
        }
    } while (1);
    if (index >= number->mWordCount) {
        number->mWordCount = number->mWordCount + 1;
    }
    return 1;
}

s32 BigNumberSubWord(BigNumber *number, u32 value) {
    u32 *words;
    u32 low;
    s32 index;
    if (value == 0) {
        return 1;
    }
    if (number->mNegative != 0) {
        s32 result;
        number->mNegative = 0;
        result = BigNumberAddWord(number, value);
        number->mNegative = 1;
        return result;
    }
    if (number->mWordCount <= 1) {
        if (number->mWordCount == 0) {
            if ((number->mWordCapacity >= 1 ? number : BigNumberReserve(number, 1)) == 0) {
                return 0;
            }
            number->mWords[0] = value;
            number->mNegative = 1;
            number->mWordCount = 1;
            return 1;
        }
        words = number->mWords;
        low = words[0];
        if (low == value) {
            number->mWordCount = 0;
        } else if (low > value) {
            words[0] = low - value;
        } else {
            number->mNegative = 1;
            number->mWords[0] = value - low;
        }
        return 1;
    }
    index = 0;
    for (;;) {
        words = number->mWords;
        if (words[index] >= value) {
            words[index] = words[index] - value;
            break;
        }
        words[index] = words[index] - value;
        index++;
        value = 1;
    }
    if (number->mWords[index] == 0) {
        if (index == number->mWordCount - 1) {
            number->mWordCount = number->mWordCount - 1;
        }
    }
    return 1;
}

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
