#include "main/code_02098914.h"

#pragma thumb on

u16 *func_02098914(void *a, u16 *b, u16 *c) {
    while (*c != 0) {
        *b++ = *c++;
    }
    *b = 0;
    return b;
}

#pragma thumb off
