#include "main/code_020dabc8.h"
#include "main/code_020dad4c.h"

#pragma thumb off
#pragma optimize_for_size off
#pragma exceptions on

u8 *func_020dabc8(u8 *a, u32 b, u32 c, u32 d, void (*e)(void *), void (*f)(void *)) {
    u8 *p;
    u8 *q;

    if (d != 0) {
        *(u32 *) (a + d - 4) = b;
        if (d >= 8) {
            *(u32 *) (a + d - 8) = c;
        }
    }
    if (e != 0) {
        q = a + d;
        p = q;
        if (f != 0) {
            try {
                for (; b != 0; b--) {
                    e(p);
                    p += c;
                }
            } catch (...) {
                func_020dad4c(q, p, c, f);
                throw;
            }
        } else {
            for (; b != 0; b--) {
                e(p);
                p += c;
            }
        }
    }
    return a + d;
}
