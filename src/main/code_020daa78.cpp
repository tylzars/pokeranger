#include "main/code_020daa78.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

void func_020daa78(void *a, u32 b, u32 c, void (*d)(void *)) {
    u8 *p;

    if (d == 0) {
        return;
    }
    p = (u8 *) a + b * c;
    try {
        for (; b != 0; b--) {
            p -= c;
            d(p);
        }
    } catch (...) {
        try {
            for (b--; b != 0; b--) {
                p -= c;
                d(p);
            }
        } catch (...) {
            func_020da9a4();
        }
        throw;
    }
}
