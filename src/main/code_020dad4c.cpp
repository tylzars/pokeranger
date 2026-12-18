#include "main/code_020dad4c.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

void func_020dad4c(u8 *a, u8 *b, u32 c, void (*d)(void *)) {
    try {
        if (b <= a) {
            return;
        }
        do {
            b -= c;
            d(b);
        } while (b > a);
    } catch (...) {
        func_020da9a4();
    }
}
