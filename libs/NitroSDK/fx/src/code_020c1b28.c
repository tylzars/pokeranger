#include "code_020c1b28.h"
#include "code_020c1734.h"

extern s16 data_020e3688[];

s16 func_020c1b28(s32 a, s32 b) {
    s32 num;
    s32 off;
    s32 flag;

    if (a > 0) {
        if (b > 0) {
            if (b > a) {
                num = a;
                off = 0;
                flag = 1;
            } else if (b < a) {
                num = b;
                b = a;
                off = 0x1922;
                flag = 0;
            } else {
                return 0xc91;
            }
        } else if (b < 0) {
            b = -b;
            if (b < a) {
                num = b;
                b = a;
                off = 0x1922;
                flag = 1;
            } else if (b > a) {
                num = a;
                off = 0x3244;
                flag = 0;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (a < 0) {
        a = -a;
        if (b < 0) {
            b = -b;
            if (b > a) {
                num = a;
                off = -0x3244;
                flag = 1;
            } else if (b < a) {
                num = b;
                b = a;
                off = -0x1922;
                flag = 0;
            } else {
                return -0x25b3;
            }
        } else if (b > 0) {
            if (b < a) {
                num = b;
                b = a;
                off = -0x1922;
                flag = 1;
            } else if (b > a) {
                off = 0;
                num = a;
                flag = off;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (b >= 0) {
            return 0;
        }
        return 0x3244;
    }
    if (b == 0) {
        return 0;
    }
    if (flag != 0) {
        return off + data_020e3688[func_020c1734(num, b) >> 5];
    }
    return off - data_020e3688[func_020c1734(num, b) >> 5];
}
