#include "main/code_020965c8.h"
#include "main/code_0209654c.h"

#pragma thumb on

void func_020965c8(Unk02096248 *a, u16 *b) {
    if (b != 0) {
        while (*b != 0) {
            func_0209654c(a, *b);
            b++;
        }
    }
}
