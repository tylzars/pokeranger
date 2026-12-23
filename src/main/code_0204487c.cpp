#include "main/code_0204487c.h"

// Brings an fx32 radian angle into the range above -pi up to pi.
s32 WrapRadians(s32 angle) {
    if (((angle < 0) ? -angle : angle) >= RADIANS_FULL_TURN) {
        angle = angle % RADIANS_FULL_TURN;
    }
    if (angle > RADIANS_HALF_TURN) {
        angle -= RADIANS_FULL_TURN;
    }
    if (angle <= -RADIANS_HALF_TURN) {
        angle += RADIANS_FULL_TURN;
    }
    return angle;
}
