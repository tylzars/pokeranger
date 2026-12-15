#include "main/code_02005290.h"
#include "fixed_vector_math.h"

s32 func_02005344(u32 a, s32 b) {
    if (b == 12868 || b == -12868) {
        if (a - 2 <= 1) {
            return 3;
        }
        return 0;
    }
    if (b < -6434) {
        return 3;
    }
    if (b == -6434) {
        if (a == 3 || a == 0) {
            return 3;
        }
        return 2;
    }
    if (b < 0) {
        return 2;
    }
    if (b == 0) {
        if (a - 2 <= 1) {
            return 2;
        }
        return 1;
    }
    if (b < 6434) {
        return 1;
    }
    if (b == 6434) {
        if (a - 1 <= 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 func_020052ec(s32 a) {
    if (a < -11259) {
        return 0;
    }
    if (a < -8042) {
        return 5;
    }
    if (a <= -3217) {
        return 4;
    }
    if (a < 3217) {
        return 3;
    }
    if (a < 8042) {
        return 2;
    }
    if (a < 11260) {
        return 1;
    }
    return 0;
}

s32 func_020052b0(s32 a) {
    if (a < -9651) {
        return 0;
    }
    if (a <= -3217) {
        return 3;
    }
    if (a < 3217) {
        return 2;
    }
    if (a <= 9651) {
        return 1;
    }
    return 0;
}

s32 func_02005290(s32 a) {
    return FX_DivS32(14476 - a, 3217) & 7;
}
