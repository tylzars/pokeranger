#include "main/code_02005290.h"
#include "fixed_vector_math.h"

// Quarter sectors; a heading exactly on an axis takes one side by the previous index.
s32 GetFourWayAnimIndexFromPrev(u32 prevIndex, s32 heading) {
    if (heading == 12868 || heading == -12868) {
        if (prevIndex - 2 <= 1) {
            return 3;
        }
        return 0;
    }
    if (heading < -6434) {
        return 3;
    }
    if (heading == -6434) {
        if (prevIndex == 3 || prevIndex == 0) {
            return 3;
        }
        return 2;
    }
    if (heading < 0) {
        return 2;
    }
    if (heading == 0) {
        if (prevIndex - 2 <= 1) {
            return 2;
        }
        return 1;
    }
    if (heading < 6434) {
        return 1;
    }
    if (heading == 6434) {
        if (prevIndex - 1 <= 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 GetSixWayAnimIndex(s32 heading) {
    if (heading < -11259) {
        return 0;
    }
    if (heading < -8042) {
        return 5;
    }
    if (heading <= -3217) {
        return 4;
    }
    if (heading < 3217) {
        return 3;
    }
    if (heading < 8042) {
        return 2;
    }
    if (heading < 11260) {
        return 1;
    }
    return 0;
}

s32 GetFourWayAnimIndex(s32 heading) {
    if (heading < -9651) {
        return 0;
    }
    if (heading <= -3217) {
        return 3;
    }
    if (heading < 3217) {
        return 2;
    }
    if (heading <= 9651) {
        return 1;
    }
    return 0;
}

s32 GetEightWayAnimIndex(s32 heading) {
    return FX_DivS32(14476 - heading, 3217) & 7;
}
