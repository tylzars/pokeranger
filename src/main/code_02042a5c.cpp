#include "main/code_02042a5c.h"
#include "main/code_02042d84.h"

int Pokemon::GetSizeClassExtent() {
    if (IsLargeSize() != FALSE) {
        return 0x3000;
    }
    if (IsSmallSize() != FALSE) {
        return 0x1000;
    }
    return 0x2000;
}
