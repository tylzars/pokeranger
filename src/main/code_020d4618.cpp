#include "main/code_020d4618.h"
#include "main/code_020d59ac.h"
#include "double_digits_math_functions.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *FormatInteger(s32 value, u8 *bufferEnd, Unk020d4de0 spec) {
    u8 conversion;
    u32 base;
    u8 *text;
    s32 digitCount;
    s32 precision;
    s32 digit;
    u8 signMode;
    s32 isNegative;
    s32 width;
    u8 alternate;

    isNegative = 0;
    alternate = spec.mUnk_03;
    width = spec.mUnk_08;
    conversion = spec.mUnk_05;
    signMode = spec.mUnk_01;
    digitCount = isNegative;
    precision = spec.mUnk_12;
    text = bufferEnd;
    *--text = 0;
    if (value == 0) {
        if (precision == 0) {
            if (alternate == 0 || conversion != 'o') {
                return text;
            }
        }
    }
    switch (conversion) {
        case 'd':
        case 'i':
            base = 10;
            if (value < 0) {
                isNegative = 1;
                value = -value;
            }
            break;
        case 'u':
            base = 10;
            signMode = 0;
            break;
        case 'x':
        case 'X':
            base = 16;
            signMode = 0;
            break;
        case 'o':
            base = 8;
            signMode = 0;
            break;
    }
    do {
        digit = (u32) value % base;
        value = (u32) value / base;
        if (digit < 10) {
            digit += '0';
        } else if (conversion == 'x') {
            digit += ('a' - 10);
        } else {
            digit += ('A' - 10);
        }
        *--text = digit;
        digitCount++;
    } while (value != 0);
    if (base == 8 && alternate != 0 && *text != '0') {
        *--text = '0';
        digitCount++;
    }
    if (spec.mUnk_00 == 2) {
        precision = width;
        if (isNegative != 0 || signMode != 0) {
            precision--;
        }
        if (base == 16 && alternate != 0) {
            precision -= 2;
        }
    }
    if (precision + (bufferEnd - text) > 0x1fd) {
        return NULL;
    }
    while (digitCount < precision) {
        *--text = '0';
        digitCount++;
    }
    if (base == 16 && alternate != 0) {
        *--text = conversion;
        *--text = '0';
    }
    if (isNegative != 0) {
        *--text = '-';
    } else if (signMode == 1) {
        *--text = '+';
    } else if (signMode == 2) {
        *--text = ' ';
    }
    return text;
}

u8 *FormatLongLong(s64 value, u8 *bufferEnd, Unk020d4de0 spec) {
    s32 digit;
    u8 conversion;
    u64 base;
    u8 *text;
    s32 digitCount;
    s32 isNegative;
    s32 precision;
    u8 signMode;
    u8 alternate;
    s32 width;

    isNegative = 0;
    precision = spec.mUnk_12;
    signMode = spec.mUnk_01;
    alternate = spec.mUnk_03;
    width = spec.mUnk_08;
    conversion = spec.mUnk_05;
    digitCount = isNegative;
    text = bufferEnd;
    *--text = 0;
    if (value == 0) {
        if (precision == 0) {
            if (alternate == 0 || conversion != 'o') {
                return text;
            }
        }
    }
    switch (conversion) {
        case 'd':
        case 'i':
            base = 10;
            if (value < 0) {
                isNegative = 1;
                value = -value;
            }
            break;
        case 'u':
            base = 10;
            signMode = 0;
            break;
        case 'x':
        case 'X':
            base = 16;
            signMode = 0;
            break;
        case 'o':
            base = 8;
            signMode = 0;
            break;
    }
    do {
        digit = (u64) value % base;
        value = (u64) value / base;
        if (digit < 10) {
            digit += '0';
        } else if (conversion == 'x') {
            digit += ('a' - 10);
        } else {
            digit += ('A' - 10);
        }
        *--text = digit;
        digitCount++;
    } while (value != 0);
    if (base == 8 && alternate != 0 && *text != '0') {
        *--text = '0';
        digitCount++;
    }
    if (spec.mUnk_00 == 2) {
        precision = width;
        if (isNegative != 0 || signMode != 0) {
            precision--;
        }
        if (base == 16 && alternate != 0) {
            precision -= 2;
        }
    }
    if (precision + (bufferEnd - text) > 0x1fd) {
        return NULL;
    }
    while (digitCount < precision) {
        *--text = '0';
        digitCount++;
    }
    if (base == 16 && alternate != 0) {
        *--text = conversion;
        *--text = '0';
    }
    if (isNegative != 0) {
        *--text = '-';
    } else if (signMode == 1) {
        *--text = '+';
    } else if (signMode == 2) {
        *--text = ' ';
    }
    return text;
}

u8 *FormatHexDouble(double value, u8 *bufferEnd, Unk020d4de0 spec) {
    s32 precision;
    u8 conversion;
    u8 alternate;
    Unk020d4738 request;
    Unk020d4de0 expSpec;
    Unk020d4618 number;
    u8 *text;
    u8 *bytes;
    u8 swapped;
    u8 nibble;
    s32 index;
    s32 left;
    s32 bit;
    u32 exponent;

    precision = spec.mUnk_12;
    conversion = spec.mUnk_05;
    alternate = spec.mUnk_03;
    const u8 signMode = spec.mUnk_01;
    if (precision > 0x1fd) {
        return NULL;
    }
    request.mUnk_00 = 0;
    request.mUnk_02 = 32;
    func_020d5ef4(&request, value, &number);
    if (fabs(value) == 0.0) {
        text = bufferEnd - 6;
        func_020d59ac((char *) text, "0x0p0");
        return text;
    }
    if (number.mUnk_05[0] == 'I') {
        if (number.mUnk_00 != 0) {
            text = bufferEnd - 5;
            if (conversion == 'A') {
                func_020d59ac((char *) text, gUpperNegInfText);
            } else {
                func_020d59ac((char *) text, gLowerNegInfText);
            }
        } else {
            text = bufferEnd - 4;
            if (conversion == 'A') {
                func_020d59ac((char *) text, gUpperInfText);
            } else {
                func_020d59ac((char *) text, gLowerInfText);
            }
        }
        return text;
    }
    if (number.mUnk_05[0] == 'N') {
        if (number.mUnk_00 != 0) {
            text = bufferEnd - 5;
            if (conversion == 'A') {
                func_020d59ac((char *) text, gUpperNegNanText);
            } else {
                func_020d59ac((char *) text, gLowerNegNanText);
            }
        } else {
            text = bufferEnd - 4;
            if (conversion == 'A') {
                func_020d59ac((char *) text, gUpperNanText);
            } else {
                func_020d59ac((char *) text, gLowerNanText);
            }
        }
        return text;
    }
    expSpec.mUnk_00 = 1;
    expSpec.mUnk_01 = 1;
    expSpec.mUnk_02 = 0;
    expSpec.mUnk_03 = 0;
    expSpec.mUnk_04 = 0;
    expSpec.mUnk_08 = 0;
    expSpec.mUnk_12 = 1;
    expSpec.mUnk_05 = 'd';
    u8 *swapBytes = (u8 *) &value;
    for (index = 0; index < 4; index++) {
        swapped = swapBytes[index];
        swapBytes[index] = swapBytes[7 - index];
        swapBytes[7 - index] = swapped;
    }
    exponent = (((u8 *) &value)[0] << 25) | (((u8 *) &value)[1] << 17);
    exponent = (exponent >> 21) & 0x7ff;
    text = FormatInteger(exponent - 0x3ff, bufferEnd, expSpec);
    if (conversion == 'a') {
        *--text = 'p';
    } else {
        *--text = 'P';
    }
    left = precision;
    bit = precision * 4 + 11;
    bytes = (u8 *) &value;
    if (precision >= 1) {
        do {
            if (bit < 64) {
                nibble = bytes[bit >> 3] >> (7 - (bit & 7));
                if ((bit & ~7) != ((bit - 4) & ~7)) {
                    nibble = nibble | (bytes[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
                }
                nibble &= 15;
                if (nibble < 10) {
                    nibble += '0';
                } else if (conversion == 'a') {
                    nibble += 'a' - 10;
                } else {
                    nibble += 'A' - 10;
                }
            } else {
                nibble = '0';
            }
            left--;
            *--text = nibble;
            bit -= 4;
        } while (left >= 1);
    }
    if (precision != 0 || alternate != 0) {
        *--text = '.';
    }
    *--text = '1';
    if (conversion == 'a') {
        *--text = 'x';
    } else {
        *--text = 'X';
    }
    *--text = '0';
    if (number.mUnk_00 != 0) {
        *--text = '-';
    } else if (signMode == 1) {
        *--text = '+';
    } else if (signMode == 2) {
        *--text = ' ';
    }
    return text;
}

// Rounds the digits to the given count, halves to even
void RoundDecimal(Unk020d4618 *number, s32 keep) {
    u8 *cursor;
    u8 *first;
    u8 *tail;
    u32 digit;
    u32 value;
    s32 count;
    s32 carry;

    if (keep < 0) {
    zero:
        number->mUnk_02 = 0;
        number->mUnk_04 = 1;
        number->mUnk_05[0] = '0';
        return;
    }
    count = number->mUnk_04;
    if (keep >= count) {
        return;
    }
    first = number->mUnk_05;
    cursor = first + keep + 1;
    digit = (u8) (*--cursor - '0');
    if (digit == 5) {
        tail = first + count;
        do {
            tail--;
        } while (tail > cursor && *tail == '0');
        if (tail == cursor) {
            carry = cursor[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = digit > 5;
    }
    if (keep != 0) {
        do {
            cursor--;
            value = (u8) (*cursor - '0' + carry);
            carry = value > 9;
            if (carry != 0 || value == 0) {
                keep--;
            } else {
                *cursor = value + '0';
                break;
            }
        } while (keep != 0);
    }
    if (carry != 0) {
        number->mUnk_02++;
        number->mUnk_04 = 1;
        number->mUnk_05[0] = '1';
        return;
    }
    if (keep == 0) {
        goto zero;
    }
    number->mUnk_04 = keep;
}
