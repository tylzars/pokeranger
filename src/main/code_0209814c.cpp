#include "main/code_0209814c.h"

#pragma thumb on

s32 func_0209814c(void *a, s32 b, s32 c, s32 d, s32 e) {
    s32 r = 1;
    switch (b) {
        case 0:
        case 0xff20:
        case 0xff27:
            if (e != 0) {
                r = 0;
            }
            break;
        case 0xff21:
            if (e != 0 && c != d) {
                r = 0;
            }
            break;
        case 0xff22:
            if (e != 0 && c >= d) {
                r = 0;
            }
            break;
        case 0xff23:
            if (e != 0 && c > d) {
                r = 0;
            }
            break;
        case 0xff24:
            if (e != 0 && c <= d) {
                r = 0;
            }
            break;
        case 0xff25:
            if (e != 0 && c < d) {
                r = 0;
            }
            break;
        case 0xff26:
            if (e != 0 && c == d) {
                r = 0;
            }
            break;
        default:
            r = 0;
            break;
    }
    return r;
}

#pragma thumb off
