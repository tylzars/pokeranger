#include "main/code_0209aaf8.h"

#pragma thumb on

s32 func_0209ab90(u32 a) {
    switch (a) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            return 0;
        default:
            return 1;
    }
}

#pragma thumb off
