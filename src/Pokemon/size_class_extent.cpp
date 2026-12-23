#include "Pokemon/size_class_extent.h"
#include "Pokemon/collision_size_and_idle.h"

s32 Pokemon::GetSizeClassExtent() {
    if (IsLargeSize() != FALSE) {
        return 0x3000;
    }
    if (IsSmallSize() != FALSE) {
        return 0x1000;
    }
    return 0x2000;
}
