#include "print_format_specifier_parsing.h"

const u16 gCharTypeFlags[128] = {
    0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0106, 0x0104, 0x0104, 0x0104,
    0x0104, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004,
    0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0004, 0x0142, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0,
    0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x0458, 0x0458, 0x0458, 0x0458,
    0x0458, 0x0458, 0x0458, 0x0458, 0x0458, 0x0458, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0,
    0x0651, 0x0651, 0x0651, 0x0651, 0x0651, 0x0651, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251,
    0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251, 0x0251,
    0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x0471, 0x0471, 0x0471, 0x0471, 0x0471, 0x0471, 0x0071,
    0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071,
    0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x0071, 0x00d0, 0x00d0, 0x00d0, 0x00d0, 0x0004,
};

#pragma thumb off
#pragma optimize_for_size off

// Parses one printf conversion specification.
const char *ParseFormatSpec(const char *format, u8 **args, FmtSpec *spec) {
    FmtSpec parsed;
    const u8 *bytes = (const u8 *) format;
    const u8 *cursor;
    s32 letter;
    s32 matched;
    s32 argValue;

    parsed.mJustify = 1;
    parsed.mSign = 0;
    parsed.mHasPrecision = 0;
    parsed.mAlt = 0;
    parsed.mLen = 0;
    parsed.mWidth = 0;
    parsed.mPrec = 0;
    letter = bytes[1];
    cursor = bytes + 1;
    if (letter == '%') {
        parsed.mConv = letter;
        *spec = parsed;
        return (const char *) (cursor + 1);
    }
    do {
        matched = 1;
        switch (letter) {
            case '-':
                parsed.mJustify = 0;
                break;
            case '+':
                parsed.mSign = 1;
                break;
            case ' ':
                if (parsed.mSign != 1) {
                    parsed.mSign = 2;
                }
                break;
            case '#':
                parsed.mAlt = 1;
                break;
            case '0':
                if (parsed.mJustify != 0) {
                    parsed.mJustify = 2;
                }
                break;
            default:
                matched = 0;
                break;
        }
        if (matched != 0) {
            letter = *++cursor;
            continue;
        }
        break;
    } while (1);
    if (letter == '*') {
        *args += 4;
        argValue = *(s32 *) (*args - 4);
        parsed.mWidth = argValue;
        if (argValue < 0) {
            parsed.mJustify = 0;
            parsed.mWidth = -argValue;
        }
        letter = *++cursor;
    } else {
        while ((letter < 0 || letter >= 128) ? 0 : gCharTypeFlags[letter] & 8) {
            parsed.mWidth = parsed.mWidth * 10 + (letter - '0');
            letter = *++cursor;
        }
    }
    if (parsed.mWidth > 509) {
        parsed.mConv = 255;
        *spec = parsed;
        return (const char *) (cursor + 1);
    }
    if (letter == '.') {
        parsed.mHasPrecision = 1;
        letter = *++cursor;
        if (letter == '*') {
            *args += 4;
            argValue = *(s32 *) (*args - 4);
            parsed.mPrec = argValue;
            if (argValue < 0) {
                parsed.mHasPrecision = 0;
            }
            letter = *++cursor;
        } else {
            while ((letter < 0 || letter >= 128) ? 0 : gCharTypeFlags[letter] & 8) {
                parsed.mPrec = parsed.mPrec * 10 + (letter - '0');
                letter = *++cursor;
            }
        }
    }
    matched = 1;
    switch (letter) {
        case 'h':
            parsed.mLen = 2;
            if (cursor[1] == 'h') {
                parsed.mLen = 1;
                letter = *++cursor;
            }
            break;
        case 'l':
            parsed.mLen = 3;
            if (cursor[1] == 'l') {
                parsed.mLen = 7;
                letter = *++cursor;
            }
            break;
        case 'L':
            parsed.mLen = 8;
            break;
        case 'j':
            parsed.mLen = 4;
            break;
        case 'z':
            parsed.mLen = 5;
            break;
        case 't':
            parsed.mLen = 6;
            break;
        default:
            matched = 0;
            break;
    }
    if (matched != 0) {
        letter = *++cursor;
    }
    parsed.mConv = letter;
    switch (letter) {
        case 'd':
        case 'i':
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (parsed.mLen == 8) {
                parsed.mConv = 255;
            } else if (parsed.mHasPrecision == 0) {
                parsed.mPrec = 1;
            } else if (parsed.mJustify == 2) {
                parsed.mJustify = 1;
            }
            break;
        case 'f':
        case 'F':
            if (parsed.mLen == 2 || (u8) (parsed.mLen + 252) <= 3) {
                parsed.mConv = 255;
            } else if (parsed.mHasPrecision == 0) {
                parsed.mPrec = 6;
            }
            break;
        case 'a':
        case 'A':
            if (parsed.mHasPrecision == 0) {
                parsed.mPrec = 13;
            }
            if (parsed.mLen == 2 || parsed.mLen == 4 || parsed.mLen == 5 || parsed.mLen == 6 || parsed.mLen == 7 ||
                parsed.mLen == 1) {
                parsed.mConv = 255;
            }
            break;
        case 'g':
        case 'G':
            if (parsed.mPrec == 0) {
                parsed.mPrec = 1;
            }
        case 'e':
        case 'E':
            if (parsed.mLen == 2 || parsed.mLen == 4 || parsed.mLen == 5 || parsed.mLen == 6 || parsed.mLen == 7 ||
                parsed.mLen == 1) {
                parsed.mConv = 255;
            } else if (parsed.mHasPrecision == 0) {
                parsed.mPrec = 6;
            }
            break;
        case 'p':
            parsed.mConv = 'x';
            parsed.mAlt = 1;
            parsed.mLen = 3;
            parsed.mPrec = 8;
            break;
        case 'c':
            if (parsed.mLen == 3) {
                parsed.mLen = 9;
            } else if (parsed.mHasPrecision != 0 || parsed.mLen != 0) {
                parsed.mConv = 255;
            }
            break;
        case 's':
            if (parsed.mLen == 3) {
                parsed.mLen = 9;
            } else if (parsed.mLen != 0) {
                parsed.mConv = 255;
            }
            break;
        case 'n':
            if (parsed.mLen == 8) {
                parsed.mConv = 255;
            }
            break;
        default:
            parsed.mConv = 255;
            break;
    }
    *spec = parsed;
    return (const char *) (cursor + 1);
}
