#include "swi_runtime_support_4.h"

u8 GetCurrentCode(UnwindWalk *a) {
    return a->mInfo.mAction != 0 ? *a->mInfo.mAction & 0x1f : 0;
}
