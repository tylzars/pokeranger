#include "main/code_02055b0c.h"

#pragma thumb on

s32 GetBgBit(s32 background) {
    if (background == 2) {
        return 4;
    }
    if (background == 3) {
        return 8;
    }
    return 0;
}
