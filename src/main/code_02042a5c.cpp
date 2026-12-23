#include "main/code_02042a5c.h"
#include "main/code_02042d84.h"

int UnkStruct_020346f0::GetSizeClassExtent() {
    if (IsLargeSize() != 0) {
        return 0x3000;
    }
    if (IsSmallSize() != 0) {
        return 0x1000;
    }
    return 0x2000;
}
