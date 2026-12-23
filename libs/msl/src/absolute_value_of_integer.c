#include "absolute_value_of_integer.h"

u32 Abs(u32 value) {
    u32 absValue = value;
    s32 left;
    s32 right;
    left = absValue;
    right = 0u;
    if (left < right) {
        absValue = (0u) - (absValue);
    }
    return absValue;
}
