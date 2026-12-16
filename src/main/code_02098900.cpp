#include "main/code_02098900.h"
#include "main/code_02098914.h"

#pragma thumb on

u16 *func_02098900(void *a, u16 *b, u16 *c) {
    while (*b != 0) {
        b++;
    }
    return func_02098914(a, b, c);
}
