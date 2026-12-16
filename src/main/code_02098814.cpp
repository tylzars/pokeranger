#include "main/code_02098814.h"

#pragma thumb on

s32 func_02098814(void *a, s32 b) {
    switch (b) {
        case 0xfff0:
            return 4;
        case 0xfff5:
            return 3;
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 0x702:
        case 0xff08:
        case 0xff09:
        case 0xff0a:
        case 0xff0c:
        case 0xff0d:
        case 0xff10:
        case 0xff28:
        case 0xff29:
        case 0xfff1:
        case 0xfff2:
        case 0xfff4:
            return 2;
        default:
            return 1;
    }
}

#pragma thumb off
