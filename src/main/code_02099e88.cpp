#include "main/code_02099e88.h"

#pragma thumb on

void func_02099e88(void *a, UnkStruct_02099e88 *b) {
    if (b != 0) {
        func_02099e88(a, b->mUnk_4c);
        delete b;
    }
}

#pragma thumb off
