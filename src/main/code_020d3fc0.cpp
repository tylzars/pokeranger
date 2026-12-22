#include "main/code_020d3fc0.h"
#include "main/code_020d59ac.h"
#include "code_020d5044.h"

#pragma thumb off
#pragma optimize_for_size off

u8 *FormatDouble(double value, u8 *bufferEnd, Unk020d4de0 spec) {
    Unk020d4738 request;
    Unk020d4618 number;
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

    conversion = spec.mUnk_05;
    precision = (s32) spec.mUnk_12;
    alternate = spec.mUnk_03;
    signMode = spec.mUnk_01;
    request.mUnk_00 = 0;
    request.mUnk_02 = 32;
    func_020d5ef4(&request, value, &number);
    digit = number.mUnk_05 + number.mUnk_04;
    while (number.mUnk_04 > 1 && *--digit == '0') {
        number.mUnk_04--;
        number.mUnk_02++;
    }
    switch (number.mUnk_05[0]) {
        case '0':
            number.mUnk_02 = 0;
            break;
        case 'I':
            if (value < 0.0) {
                text = bufferEnd - 5;
                if ((conversion < 0 || conversion >= 128) ? 0 : data_020e3d38[conversion] & 0x200) {
                    func_020d59ac((char *) text, gUpperNegInfText);
                } else {
                    func_020d59ac((char *) text, gLowerNegInfText);
                }
            } else {
                text = bufferEnd - 4;
                if ((conversion < 0 || conversion >= 128) ? 0 : data_020e3d38[conversion] & 0x200) {
                    func_020d59ac((char *) text, gUpperInfText);
                } else {
                    func_020d59ac((char *) text, gLowerInfText);
                }
            }
            return text;
        case 'N':
            if (number.mUnk_00 != 0) {
                text = bufferEnd - 5;
                if ((conversion < 0 || conversion >= 128) ? 0 : data_020e3d38[conversion] & 0x200) {
                    func_020d59ac((char *) text, gUpperNegNanText);
                } else {
                    func_020d59ac((char *) text, gLowerNegNanText);
                }
            } else {
                text = bufferEnd - 4;
                if ((conversion < 0 || conversion >= 128) ? 0 : data_020e3d38[conversion] & 0x200) {
                    func_020d59ac((char *) text, gUpperNanText);
                } else {
                    func_020d59ac((char *) text, gLowerNanText);
                }
            }
            return text;
        default:
            break;
    }
    text = bufferEnd;
    number.mUnk_02 = number.mUnk_02 + (number.mUnk_04 - 1);
    *--text = 0;
    switch (conversion) {
        case 'g':
        case 'G':
            if (number.mUnk_04 > precision) {
                RoundDecimal(&number, precision);
            }
            exponent = number.mUnk_02;
            if (exponent < -4 || exponent >= precision) {
                if (alternate != 0) {
                    precision = precision - 1;
                } else {
                    precision = number.mUnk_04 - 1;
                }
                conversion = conversion == 'g' ? 'e' : 'E';
            } else {
                if (alternate != 0) {
                    precision = precision - (exponent + 1);
                    goto L_fixed;
                }
                precision = number.mUnk_04 - (exponent + 1);
                if (precision < 0) {
                    precision = 0;
                }
                goto L_fixed;
            }
        case 'e':
        case 'E':
            if (number.mUnk_04 > precision + 1) {
                RoundDecimal(&number, precision + 1);
            }
            expValue = number.mUnk_02;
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
            if (number.mUnk_04 < precision + 1) {
                pad = precision + 2 - number.mUnk_04;
                while (--pad != 0) {
                    *--text = '0';
                }
            }
            digit = number.mUnk_05 + number.mUnk_04;
            pad = number.mUnk_04;
            while (--pad != 0) {
                *--text = *--digit;
            }
            if (precision != 0 || alternate != 0) {
                *--text = '.';
            }
            *--text = number.mUnk_05[0];
            if (number.mUnk_00 != 0) {
                *--text = '-';
            } else if (signMode == 1) {
                *--text = '+';
            } else if (signMode == 2) {
                *--text = ' ';
            }
            break;
        case 'f':
        case 'F':
        L_fixed:
            intDigits = number.mUnk_02;
            fracDigits = number.mUnk_04 - intDigits - 1;
            if (fracDigits < 0) {
                fracDigits = 0;
            }
            if (fracDigits > precision) {
                fracDigits = fracDigits - precision;
                RoundDecimal(&number, number.mUnk_04 - fracDigits);
                intDigits = number.mUnk_02;
                fracDigits = number.mUnk_04 - intDigits - 1;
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
            digit = number.mUnk_05 + number.mUnk_04;
            zeros = precision - fracDigits;
            written = 0;
            if (zeros > 0) {
                do {
                    *--text = '0';
                    written++;
                } while (written < zeros);
            }
            written = 0;
            while (written < fracDigits && written < number.mUnk_04) {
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
                if (intDigits - number.mUnk_04 > 0) {
                    do {
                        *--text = '0';
                        intWritten++;
                    } while (intWritten < intDigits - number.mUnk_04);
                }
                while (intWritten < intDigits) {
                    *--text = *--digit;
                    intWritten++;
                }
            } else {
                *--text = '0';
            }
            if (number.mUnk_00 != 0) {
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
