#include "main/code_0204487c.h"

// Brings an fx32 radian angle into the range above -pi up to pi.
s32 WrapRadians(s32 angle) {
    if (((angle < 0) ? -angle : angle) >= 0x6488) {
        angle = angle % 0x6488;
    }
    if (angle > 0x3244) {
        angle -= 0x6488;
    }
    if (angle <= -0x3244) {
        angle += 0x6488;
    }
    return angle;
}
