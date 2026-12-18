#include "main/code_020dac8c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

extern "C" void *__cxa_vec_new(u32 a, u32 b, u32 c, void (*d)(void *), void (*e)(void *)) {
    u8 *p;
    u8 *q;
    u8 *r;

    q = (u8 *) func_020b20e8(a * b + c);
    if (q == 0) {
        return 0;
    }
    if (c != 0) {
        *(u32 *) (q + c - 4) = a;
        if (c >= 8) {
            *(u32 *) (q + c - 8) = b;
        }
    }
    if (d != 0) {
        r = q + c;
        p = r;
        try {
            for (; a != 0; a--) {
                d(p);
                p += b;
            }
        } catch (...) {
            if (e != 0) {
                func_020dad4c(r, p, b, e);
            }
            func_020b20b0(q);
            throw;
        }
    }
    return q + c;
}
