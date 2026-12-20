#include "code_020ce440.h"
#include "code_020ce790.h"

u32 func_020ce440(u32 *a) {
    u16 b;
    u32 c;

    c = func_020ce790(2, &b);
    if (c != 0) {
        return c;
    }
    if (a != 0) {
        *a = b;
    }
    return c;
}
