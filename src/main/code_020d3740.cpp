#include "main/code_020d3740.h"
#include "main/code_020d3fc0.h"
#include "main/code_020d4618.h"
#include "main/code_020d579c.h"
#include "code_020d2df0.h"
#include "code_020d339c.h"
#include "flush_memcmp_raise_and_string_copy.h"

#pragma thumb off
#pragma optimize_for_size off

// Expands a format string, passing each piece to the writer
s32 func_020d3740(s32 (*writer)(void *, u8 *, s32), void *writerArg, u8 *format, u8 *args) {
    Unk020d4de0 spec;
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
            percent = (u8 *) func_020d579c((char *) format, '%');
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
            format = func_020d5044(percent, &args, &spec);
            switch (spec.mUnk_05) {
                case 'd':
                case 'i':
                    if (spec.mUnk_04 == 3) {
                        value = *(u32 *) (args += 4, args - 4);
                    } else if (spec.mUnk_04 == 7) {
                        args += 8;
                        longValue = *(s64 *) (args - 8);
                    } else if (spec.mUnk_04 == 4) {
                        args += 8;
                        value = *(u32 *) (args - 8);
                    } else if (spec.mUnk_04 == 5) {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    } else if (spec.mUnk_04 == 6) {
                        args += 4;
                        value = *(s32 *) (args - 4);
                    } else {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    }
                    if (spec.mUnk_04 == 2) {
                        value = (s16) value;
                    }
                    if (spec.mUnk_04 == 1) {
                        value = (s8) value;
                    }
                    if (spec.mUnk_04 == 7) {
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
                    if (spec.mUnk_04 == 3) {
                        value = *(u32 *) (args += 4, args - 4);
                    } else if (spec.mUnk_04 == 7) {
                        args += 8;
                        longValue = *(s64 *) (args - 8);
                    } else if (spec.mUnk_04 == 4) {
                        args += 8;
                        value = *(u32 *) (args - 8);
                    } else if (spec.mUnk_04 == 5) {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    } else if (spec.mUnk_04 == 6) {
                        args += 4;
                        value = *(s32 *) (args - 4);
                    } else {
                        args += 4;
                        value = *(u32 *) (args - 4);
                    }
                    if (spec.mUnk_04 == 2) {
                        value = (u16) value;
                    }
                    if (spec.mUnk_04 == 1) {
                        value = (u8) value;
                    }
                    if (spec.mUnk_04 == 7) {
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
                    if (spec.mUnk_04 == 8) {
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
                    if (spec.mUnk_04 == 8) {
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
                    if (spec.mUnk_04 == 9) {
                        args += 4;
                        wide = *(u16 **) (args - 4);
                        if (wide == NULL) {
                            wide = (u16 *) L"";
                        }
                        if ((s32) func_020d32d8(buffer, wide, 512) < 0) {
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
                    if (spec.mUnk_03 != 0) {
                        length = *text++;
                        if (spec.mUnk_02 != 0) {
                            if (length > spec.mUnk_12) {
                                length = spec.mUnk_12;
                            }
                        }
                    } else if (spec.mUnk_02 != 0) {
                        length = spec.mUnk_12;
                        pointer = func_020d3400(text, 0, length);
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
                    switch (spec.mUnk_04) {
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
            if (spec.mUnk_00 != 0) {
                pad[0] = spec.mUnk_00 == 2 ? '0' : ' ';
                if (*text == '+' || *text == '-' || *text == ' ') {
                    if (pad[0] == '0') {
                        if (writer(writerArg, text, 1) == 0) {
                            return -1;
                        }
                        text++;
                        length--;
                    }
                }
                while (written < spec.mUnk_08) {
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
            if (spec.mUnk_00 == 0) {
                while (written < spec.mUnk_08) {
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
