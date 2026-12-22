#include "main/code_020dab14.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void __cxa_vec_ctor(u8 *a, u32 b, u32 c, void (*d)(void *), void (*e)(void *)) {
    if (d == 0) {
        return;
    }
    if (e != 0) {
        u8 *p;
        try {
            p = a;
            for (; b != 0; b--) {
                d(p);
                p += c;
            }
        } catch (...) {
            func_020dad4c(a, p, c, e);
            throw;
        }
    } else {
        for (; b != 0; b--) {
            d(a);
            a += c;
        }
    }
}
