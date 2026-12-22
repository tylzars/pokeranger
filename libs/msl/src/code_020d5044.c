#include "code_020d5044.h"

const u16 data_020e3d38[128] = {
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

u8 *func_020d5044(u8 *a, u8 **b, Unk020d4de0 *c) {
    Unk020d4de0 d;
    u8 *p;
    s32 e;
    s32 f;
    s32 g;

    d.mUnk_00 = 1;
    d.mUnk_01 = 0;
    d.mUnk_02 = 0;
    d.mUnk_03 = 0;
    d.mUnk_04 = 0;
    d.mUnk_08 = 0;
    d.mUnk_12 = 0;
    e = a[1];
    p = a + 1;
    if (e == '%') {
        d.mUnk_05 = e;
        *c = d;
        return p + 1;
    }
    do {
        f = 1;
        switch (e) {
            case '-':
                d.mUnk_00 = 0;
                break;
            case '+':
                d.mUnk_01 = 1;
                break;
            case ' ':
                if (d.mUnk_01 != 1) {
                    d.mUnk_01 = 2;
                }
                break;
            case '#':
                d.mUnk_03 = 1;
                break;
            case '0':
                if (d.mUnk_00 != 0) {
                    d.mUnk_00 = 2;
                }
                break;
            default:
                f = 0;
                break;
        }
        if (f != 0) {
            e = *++p;
            continue;
        }
        break;
    } while (1);
    if (e == '*') {
        *b += 4;
        g = *(s32 *) (*b - 4);
        d.mUnk_08 = g;
        if (g < 0) {
            d.mUnk_00 = 0;
            d.mUnk_08 = -g;
        }
        e = *++p;
    } else {
        while ((e < 0 || e >= 128) ? 0 : data_020e3d38[e] & 8) {
            d.mUnk_08 = d.mUnk_08 * 10 + (e - '0');
            e = *++p;
        }
    }
    if (d.mUnk_08 > 509) {
        d.mUnk_05 = 255;
        *c = d;
        return p + 1;
    }
    if (e == '.') {
        d.mUnk_02 = 1;
        e = *++p;
        if (e == '*') {
            *b += 4;
            g = *(s32 *) (*b - 4);
            d.mUnk_12 = g;
            if (g < 0) {
                d.mUnk_02 = 0;
            }
            e = *++p;
        } else {
            while ((e < 0 || e >= 128) ? 0 : data_020e3d38[e] & 8) {
                d.mUnk_12 = d.mUnk_12 * 10 + (e - '0');
                e = *++p;
            }
        }
    }
    f = 1;
    switch (e) {
        case 'h':
            d.mUnk_04 = 2;
            if (p[1] == 'h') {
                d.mUnk_04 = 1;
                e = *++p;
            }
            break;
        case 'l':
            d.mUnk_04 = 3;
            if (p[1] == 'l') {
                d.mUnk_04 = 7;
                e = *++p;
            }
            break;
        case 'L':
            d.mUnk_04 = 8;
            break;
        case 'j':
            d.mUnk_04 = 4;
            break;
        case 'z':
            d.mUnk_04 = 5;
            break;
        case 't':
            d.mUnk_04 = 6;
            break;
        default:
            f = 0;
            break;
    }
    if (f != 0) {
        e = *++p;
    }
    d.mUnk_05 = e;
    switch (e) {
        case 'd':
        case 'i':
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (d.mUnk_04 == 8) {
                d.mUnk_05 = 255;
            } else if (d.mUnk_02 == 0) {
                d.mUnk_12 = 1;
            } else if (d.mUnk_00 == 2) {
                d.mUnk_00 = 1;
            }
            break;
        case 'f':
        case 'F':
            if (d.mUnk_04 == 2 || (u8) (d.mUnk_04 + 252) <= 3) {
                d.mUnk_05 = 255;
            } else if (d.mUnk_02 == 0) {
                d.mUnk_12 = 6;
            }
            break;
        case 'a':
        case 'A':
            if (d.mUnk_02 == 0) {
                d.mUnk_12 = 13;
            }
            if (d.mUnk_04 == 2 || d.mUnk_04 == 4 || d.mUnk_04 == 5 || d.mUnk_04 == 6 || d.mUnk_04 == 7 ||
                d.mUnk_04 == 1) {
                d.mUnk_05 = 255;
            }
            break;
        case 'g':
        case 'G':
            if (d.mUnk_12 == 0) {
                d.mUnk_12 = 1;
            }
        case 'e':
        case 'E':
            if (d.mUnk_04 == 2 || d.mUnk_04 == 4 || d.mUnk_04 == 5 || d.mUnk_04 == 6 || d.mUnk_04 == 7 ||
                d.mUnk_04 == 1) {
                d.mUnk_05 = 255;
            } else if (d.mUnk_02 == 0) {
                d.mUnk_12 = 6;
            }
            break;
        case 'p':
            d.mUnk_05 = 'x';
            d.mUnk_03 = 1;
            d.mUnk_04 = 3;
            d.mUnk_12 = 8;
            break;
        case 'c':
            if (d.mUnk_04 == 3) {
                d.mUnk_04 = 9;
            } else if (d.mUnk_02 != 0 || d.mUnk_04 != 0) {
                d.mUnk_05 = 255;
            }
            break;
        case 's':
            if (d.mUnk_04 == 3) {
                d.mUnk_04 = 9;
            } else if (d.mUnk_04 != 0) {
                d.mUnk_05 = 255;
            }
            break;
        case 'n':
            if (d.mUnk_04 == 8) {
                d.mUnk_05 = 255;
            }
            break;
        default:
            d.mUnk_05 = 255;
            break;
    }
    *c = d;
    return p + 1;
}
