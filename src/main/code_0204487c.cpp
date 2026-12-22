#include "main/code_0204487c.h"

// Brings an fx32 radian angle into the range above -pi up to pi.
s32 func_0204487c(s32 a) {
    if (((a < 0) ? -a : a) >= 0x6488) {
        a = a % 0x6488;
    }
    if (a > 0x3244) {
        a -= 0x6488;
    }
    if (a <= -0x3244) {
        a += 0x6488;
    }
    return a;
}
