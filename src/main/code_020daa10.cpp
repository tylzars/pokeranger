#include "main/code_020daa10.h"
#include "main/code_020da9a4.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_cleanup(u8 *a, u32 b, u32 c, void (*d)(void *)) {
    u8 *p;

    if (d == 0) {
        return;
    }
    try {
        p = a + b * c;
        for (; b != 0; b--) {
            p -= c;
            d(p);
        }
    } catch (...) {
        func_020da9a4();
    }
}
