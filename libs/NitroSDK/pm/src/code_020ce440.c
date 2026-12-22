#include "code_020ce440.h"
#include "code_020ce790.h"

u32 GetAmplifier(u32 *a) {
    u16 b;
    u32 c;

    c = ReadRegister(2, &b);
    if (c != 0) {
        return c;
    }
    if (a != 0) {
        *a = b;
    }
    return c;
}
