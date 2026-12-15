#include "main/code_02044844.h"

s32 func_02044844(s32 a) {
    return data_020e6958[a & 3];
}

int func_02044854(int a) {
    if (a <= -6434) {
        return 3;
    }
    if (a < 0) {
        return 2;
    }
    if (a < 6434) {
        return 1;
    }
    return 0;
}
