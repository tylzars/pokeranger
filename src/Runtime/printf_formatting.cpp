#include "Runtime/printf_formatting.h"
#include "Runtime/number_formatting.h"
#include "Runtime/string_copy.h"
#include "double_sign_and_exponent_functions.h"
#include "print_format_specifier_parsing.h"
#include "Runtime/string_compare_n_and_find_char.h"
#include "stream_write_and_wide_string_conversion.h"
#include "memory_copy_fill_and_search.h"
#include "string_length_count.h"

#pragma thumb off

#pragma optimize_for_size off

// Writes an integer as printf text, backwards from the buffer's end; returns where the text starts.
u8 *FormatInteger(s32 value, u8 *bufferEnd, FmtSpec spec) {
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
    alternate = spec.mAlt;
    width = spec.mWidth;
    conversion = spec.mConv;
    signMode = spec.mSign;
    digitCount = isNegative;
    precision = spec.mPrec;
    text = bufferEnd;
    *--text = 0;
    // Zero with zero precision prints nothing, except octal with the alternate form.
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
        digit = value % base;
        value = value / base;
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
    // Zero padding is done as a precision that fills the width, less the sign and prefix.
    if (spec.mJustify == 2) {
        precision = width;
        if (isNegative != 0 || signMode != 0) {
            precision--;
        }
        if (base == 16 && alternate != 0) {
            precision -= 2;
        }
    }
    // Too long for the buffer.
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

// The same integer formatting for 64-bit values.
u8 *FormatLongLong(s64 value, u8 *bufferEnd, FmtSpec spec) {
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
    precision = spec.mPrec;
    signMode = spec.mSign;
    alternate = spec.mAlt;
    width = spec.mWidth;
    conversion = spec.mConv;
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
        digit = value % base;
        value = value / base;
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
    if (spec.mJustify == 2) {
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

// Writes a double in hexadecimal notation, backwards from the end of the buffer.
u8 *FormatHexDouble(double value, u8 *bufferEnd, FmtSpec spec) {
    s32 precision;
    u8 conversion;
    u8 alternate;
    DigitFormat request;
    FmtSpec expSpec;
    DecimalDigits number;
    u8 *text;
    u8 *bytes;
    u8 swapped;
    u8 nibble;
    s32 index;
    s32 left;
    s32 bit;
    u32 exponent;

    precision = spec.mPrec;
    conversion = spec.mConv;
    alternate = spec.mAlt;
    const u8 signMode = spec.mSign;
    if (precision > 0x1fd) {
        return NULL;
    }
    request.mUnk_00[0] = 0;
    request.mDigitCount = 32;
    ComputeDoubleDigits(&request, value, &number);
    if (fabs(value) == 0.0) {
        text = bufferEnd - 6;
        strcpy((char *) text, "0x0p0");
        return text;
    }
    if (number.mDigits[0] == 'I') {
        if (number.mSign[0] != 0) {
            text = bufferEnd - 5;
            if (conversion == 'A') {
                strcpy((char *) text, "-INF");
            } else {
                strcpy((char *) text, "-inf");
            }
        } else {
            text = bufferEnd - 4;
            if (conversion == 'A') {
                strcpy((char *) text, "INF");
            } else {
                strcpy((char *) text, "inf");
            }
        }
        return text;
    }
    if (number.mDigits[0] == 'N') {
        if (number.mSign[0] != 0) {
            text = bufferEnd - 5;
            if (conversion == 'A') {
                strcpy((char *) text, "-NAN");
            } else {
                strcpy((char *) text, "-nan");
            }
        } else {
            text = bufferEnd - 4;
            if (conversion == 'A') {
                strcpy((char *) text, "NAN");
            } else {
                strcpy((char *) text, "nan");
            }
        }
        return text;
    }
    expSpec.mJustify = 1;
    expSpec.mSign = 1;
    expSpec.mHasPrecision = 0;
    expSpec.mAlt = 0;
    expSpec.mLen = 0;
    expSpec.mWidth = 0;
    expSpec.mPrec = 1;
    expSpec.mConv = 'd';
    // Reverse the bytes so the exponent and fraction can be read from the top down.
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
    // One hex digit per four bits of the fraction; past the end of the number they are zeros.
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
    if (number.mSign[0] != 0) {
        *--text = '-';
    } else if (signMode == 1) {
        *--text = '+';
    } else if (signMode == 2) {
        *--text = ' ';
    }
    return text;
}

// Rounds the digits to the given count, halves to even
void RoundDecimal(DecimalDigits *number, s32 keep) {
    u8 *cursor;
    u8 *first;
    u8 *tail;
    u32 digit;
    u32 value;
    s32 count;
    s32 carry;

    if (keep < 0) {
    zero:
        number->mExponent = 0;
        number->mDigitCount = 1;
        number->mDigits[0] = '0';
        return;
    }
    count = number->mDigitCount;
    if (keep >= count) {
        return;
    }
    first = number->mDigits;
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
        number->mExponent++;
        number->mDigitCount = 1;
        number->mDigits[0] = '1';
        return;
    }
    if (keep == 0) {
        goto zero;
    }
    number->mDigitCount = keep;
}

#pragma optimize_for_size off

// Writes a double for the e, f and g conversions, backwards from the end of the buffer.
u8 *FormatDouble(double value, u8 *bufferEnd, FmtSpec spec) {
    DigitFormat request;
    DecimalDigits number;
    u8 *text;
    s32 conversion;
    s32 precision;
    s32 signMode;
    s32 alternate;
    s32 exponent;
    s32 expValue;
    s32 expDigits;
    s32 intDigits;
    u8 *digit;
    s32 fracDigits;
    s32 zeros;
    s32 written;
    s32 intWritten;
    s32 expSign;
    s32 pad;

    conversion = spec.mConv;
    precision = (s32) spec.mPrec;
    alternate = spec.mAlt;
    signMode = spec.mSign;
    request.mUnk_00[0] = 0;
    request.mDigitCount = 32;
    ComputeDoubleDigits(&request, value, &number);
    // Trim trailing zero digits.
    digit = number.mDigits + number.mDigitCount;
    while (number.mDigitCount > 1 && *--digit == '0') {
        number.mDigitCount--;
        number.mExponent++;
    }
    // Zero, infinity and not-a-number are marked by the first digit.
    switch (number.mDigits[0]) {
        case '0':
            number.mExponent = 0;
            break;
        case 'I':
            if (value < 0.0) {
                text = bufferEnd - 5;
                if ((conversion < 0 || conversion >= 128) ? 0 : gCharTypeFlags[conversion] & 0x200) {
                    strcpy((char *) text, "-INF");
                } else {
                    strcpy((char *) text, "-inf");
                }
            } else {
                text = bufferEnd - 4;
                if ((conversion < 0 || conversion >= 128) ? 0 : gCharTypeFlags[conversion] & 0x200) {
                    strcpy((char *) text, "INF");
                } else {
                    strcpy((char *) text, "inf");
                }
            }
            return text;
        case 'N':
            if (number.mSign[0] != 0) {
                text = bufferEnd - 5;
                if ((conversion < 0 || conversion >= 128) ? 0 : gCharTypeFlags[conversion] & 0x200) {
                    strcpy((char *) text, "-NAN");
                } else {
                    strcpy((char *) text, "-nan");
                }
            } else {
                text = bufferEnd - 4;
                if ((conversion < 0 || conversion >= 128) ? 0 : gCharTypeFlags[conversion] & 0x200) {
                    strcpy((char *) text, "NAN");
                } else {
                    strcpy((char *) text, "nan");
                }
            }
            return text;
        default:
            break;
    }
    text = bufferEnd;
    number.mExponent = number.mExponent + (number.mDigitCount - 1);
    *--text = 0;
    // The g form picks the exponent or fixed layout from the size of the exponent.
    switch (conversion) {
        case 'g':
        case 'G':
            if (number.mDigitCount > precision) {
                RoundDecimal(&number, precision);
            }
            exponent = number.mExponent;
            if (exponent < -4 || exponent >= precision) {
                if (alternate != 0) {
                    precision = precision - 1;
                } else {
                    precision = number.mDigitCount - 1;
                }
                conversion = conversion == 'g' ? 'e' : 'E';
            } else {
                if (alternate != 0) {
                    precision = precision - (exponent + 1);
                    goto L_fixed;
                }
                precision = number.mDigitCount - (exponent + 1);
                if (precision < 0) {
                    precision = 0;
                }
                goto L_fixed;
            }
        case 'e':
        // Exponent form: exponent first, then the fraction, then the leading digit.
        case 'E':
            if (number.mDigitCount > precision + 1) {
                RoundDecimal(&number, precision + 1);
            }
            expValue = number.mExponent;
            expSign = '+';
            if (expValue < 0) {
                expValue = -expValue;
                expSign = '-';
            }
            for (expDigits = 0; expValue != 0 || expDigits < 2; expDigits++) {
                *--text = expValue % 10 + '0';
                expValue = expValue / 10;
            }
            *--text = expSign;
            *--text = conversion;
            if (precision + (bufferEnd - text) > 509) {
                return NULL;
            }
            if (number.mDigitCount < precision + 1) {
                pad = precision + 2 - number.mDigitCount;
                while (--pad != 0) {
                    *--text = '0';
                }
            }
            digit = number.mDigits + number.mDigitCount;
            pad = number.mDigitCount;
            while (--pad != 0) {
                *--text = *--digit;
            }
            if (precision != 0 || alternate != 0) {
                *--text = '.';
            }
            *--text = number.mDigits[0];
            if (number.mSign[0] != 0) {
                *--text = '-';
            } else if (signMode == 1) {
                *--text = '+';
            } else if (signMode == 2) {
                *--text = ' ';
            }
            break;
        case 'f':
        case 'F':
        // Fixed form: round to the precision, then write fraction and whole part.
        L_fixed:
            intDigits = number.mExponent;
            fracDigits = number.mDigitCount - intDigits - 1;
            if (fracDigits < 0) {
                fracDigits = 0;
            }
            if (fracDigits > precision) {
                fracDigits = fracDigits - precision;
                RoundDecimal(&number, number.mDigitCount - fracDigits);
                intDigits = number.mExponent;
                fracDigits = number.mDigitCount - intDigits - 1;
                if (fracDigits < 0) {
                    fracDigits = 0;
                }
            }
            intDigits = intDigits + 1;
            if (intDigits < 0) {
                intDigits = 0;
            }
            if (intDigits + fracDigits > 509) {
                return NULL;
            }
            digit = number.mDigits + number.mDigitCount;
            zeros = precision - fracDigits;
            written = 0;
            if (zeros > 0) {
                do {
                    *--text = '0';
                    written++;
                } while (written < zeros);
            }
            written = 0;
            while (written < fracDigits && written < number.mDigitCount) {
                *--text = *--digit;
                written++;
            }
            if (written < fracDigits) {
                do {
                    *--text = '0';
                    written++;
                } while (written < fracDigits);
            }
            if (precision != 0 || alternate != 0) {
                *--text = '.';
            }
            if (intDigits != 0) {
                intWritten = 0;
                if (intDigits - number.mDigitCount > 0) {
                    do {
                        *--text = '0';
                        intWritten++;
                    } while (intWritten < intDigits - number.mDigitCount);
                }
                while (intWritten < intDigits) {
                    *--text = *--digit;
                    intWritten++;
                }
            } else {
                *--text = '0';
            }
            if (number.mSign[0] != 0) {
                *--text = '-';
            } else if (signMode == 1) {
                *--text = '+';
            } else if (signMode == 2) {
                *--text = ' ';
            }
            break;
    }
    return text;
}

#pragma optimize_for_size off

// Expands a format string, passing each piece to the writer
s32 FormatToWriter(s32 (*writer)(void *, u8 *, s32), void *writerArg, u8 *format, u8 *args) {
    FmtSpec spec;
    u8 buffer[513];
    u8 pad[2];
    u8 *pointer;
    u16 *wide;
    s32 count;
    s32 written;
    s32 length;
    s32 total;
    s64 longValue;
    u8 *percent;
    u32 value;
    double real;
    u8 *text;

    pad[0] = ' ';
    total = 0;
    if (*format != 0) {
        do {
            percent = (u8 *) strchr((char *) format, '%');
            if (percent == NULL) {
                count = strlen(format);
                total += count;
                if (count != 0) {
                    if (writer(writerArg, format, count) == 0) {
                        return -1;
                    }
                }
                break;
            }
            count = percent - format;
            total += count;
            if (count != 0) {
                if (writer(writerArg, format, count) == 0) {
                    return -1;
                }
            }
            format = ParseFormatSpec(percent, &args, &spec);
            switch (spec.mConv) {
                case 'd':
                case 'i':
                    if (spec.mLen == 3) {
                        value = *(u32 *) (args += 4, args - 4);
                    } else if (spec.mLen == 7) {
                        args += 8;
                        longValue = *(s64 *) (args - 8);
                    } else if (spec.mLen == 4) {
                        args += 8;
                        value = *(u32 *) (args - 8);
                    } else if (spec.mLen == 5) {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    } else if (spec.mLen == 6) {
                        args += 4;
                        value = *(s32 *) (args - 4);
                    } else {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    }
                    if (spec.mLen == 2) {
                        value = (s16) value;
                    }
                    if (spec.mLen == 1) {
                        value = (s8) value;
                    }
                    if (spec.mLen == 7) {
                        text = FormatLongLong(longValue, buffer + 512, spec);
                        if (text == NULL) {
                            goto L_default;
                        }
                    } else {
                        text = FormatInteger(value, buffer + 512, spec);
                        if (text == NULL) {
                            goto L_default;
                        }
                    }
                    length = buffer + 511 - text;
                    break;
                case 'X':
                case 'o':
                case 'u':
                case 'x':
                    if (spec.mLen == 3) {
                        value = *(u32 *) (args += 4, args - 4);
                    } else if (spec.mLen == 7) {
                        args += 8;
                        longValue = *(s64 *) (args - 8);
                    } else if (spec.mLen == 4) {
                        args += 8;
                        value = *(u32 *) (args - 8);
                    } else if (spec.mLen == 5) {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    } else if (spec.mLen == 6) {
                        args += 4;
                        value = *(s32 *) (args - 4);
                    } else {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    }
                    if (spec.mLen == 2) {
                        value = (u16) value;
                    }
                    if (spec.mLen == 1) {
                        value = (u8) value;
                    }
                    if (spec.mLen == 7) {
                        text = FormatLongLong(longValue, buffer + 512, spec);
                        if (text == NULL) {
                            goto L_default;
                        }
                    } else {
                        text = FormatInteger(value, buffer + 512, spec);
                        if (text == NULL) {
                            goto L_default;
                        }
                    }
                    length = buffer + 511 - text;
                    break;
                case 'E':
                case 'F':
                case 'G':
                case 'e':
                case 'f':
                case 'g':
                    if (spec.mLen == 8) {
                        args += 8;
                        real = *(long double *) (args - 8);
                    } else {
                        args += 8;
                        real = *(double *) (args - 8);
                    }
                    text = FormatDouble(real, buffer + 512, spec);
                    if (text == NULL) {
                        goto L_default;
                    }
                    length = buffer + 511 - text;
                    break;
                case 'A':
                case 'a':
                    if (spec.mLen == 8) {
                        args += 8;
                        real = *(long double *) (args - 8);
                    } else {
                        args += 8;
                        real = *(double *) (args - 8);
                    }
                    text = FormatHexDouble(real, buffer + 512, spec);
                    if (text == NULL) {
                        goto L_default;
                    }
                    length = buffer + 511 - text;
                    break;
                case 's':
                    if (spec.mLen == 9) {
                        args += 4;
                        wide = *(u16 **) (args - 4);
                        if (wide == NULL) {
                            wide = (u16 *) L"";
                        }
                        if (wcstombs(buffer, wide, 512) < 0) {
                            goto L_default;
                        }
                        text = buffer;
                    } else {
                        args += 4;
                        text = *(u8 **) (args - 4);
                    }
                    if (text == NULL) {
                        text = (u8 *) "";
                    }
                    if (spec.mAlt != 0) {
                        length = *text++;
                        if (spec.mHasPrecision != 0) {
                            if (length > spec.mPrec) {
                                length = spec.mPrec;
                            }
                        }
                    } else if (spec.mHasPrecision != 0) {
                        length = spec.mPrec;
                        pointer = memchr(text, 0, length);
                        if (pointer != NULL) {
                            length = pointer - text;
                        }
                    } else {
                        length = strlen(text);
                    }
                    break;
                case 'n':
                    args += 4;
                    pointer = *(u8 **) (args - 4);
                    switch (spec.mLen) {
                        case 0:
                            *(s32 *) pointer = total;
                            break;
                        case 2:
                            *(s16 *) pointer = total;
                            break;
                        case 3:
                            *(s32 *) pointer = total;
                            break;
                        case 7:
                            *(s32 *) pointer = total;
                            *(s32 *) (pointer + 4) = total >> 31;
                            break;
                    }
                    continue;
                case 'c':
                    args += 4;
                    text = buffer;
                    length = 1;
                    buffer[0] = *(u32 *) (args - 4);
                    break;
                case '%':
                    text = buffer;
                    buffer[0] = '%';
                    length = 1;
                    break;
                case 255:
                default:
                L_default:
                    count = strlen(percent);
                    total += count;
                    if (count != 0) {
                        if (writer(writerArg, percent, count) == 0) {
                            return -1;
                        }
                    }
                    return total;
            }
            written = length;
            if (spec.mJustify != 0) {
                pad[0] = spec.mJustify == 2 ? '0' : ' ';
                if (*text == '+' || *text == '-' || *text == ' ') {
                    if (pad[0] == '0') {
                        if (writer(writerArg, text, 1) == 0) {
                            return -1;
                        }
                        text++;
                        length--;
                    }
                }
                while (written < spec.mWidth) {
                    if (writer(writerArg, pad, 1) == 0) {
                        return -1;
                    }
                    written++;
                }
            }
            if (length != 0) {
                if (writer(writerArg, text, length) == 0) {
                    return -1;
                }
            }
            if (spec.mJustify == 0) {
                while (written < spec.mWidth) {
                    pad[1] = ' ';
                    if (writer(writerArg, pad + 1, 1) == 0) {
                        return -1;
                    }
                    written++;
                }
            }
            total += written;
        } while (*format != 0);
    }
    return total;
}

#pragma thumb on
