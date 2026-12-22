#include "main/code_020b20e8.h"
#include "main/code_02096248.h"
#include "main/code_020b2690.h"
#include "main/code_02000b88.h"

#pragma thumb off

void *func_020b20e8(u32 a) {
    void *b = func_020b2690(data_020f1864, a);
    if (b == 0) {
        *(s32 *) 0 = 0;
    }
    return b;
}

void *operator new(unsigned long a) {
    Unk02096248B *b = (Unk02096248B *) func_020b2690(data_020f1864, a);
    if (b == 0) {
        *(s32 *) 0 = 0;
    }
    return b;
}
