#include "swi_runtime_support_4.h"

u8 GetCurrentCode(UnwindWalk *walk) {
    return walk->mInfo.mAction != 0 ? *walk->mInfo.mAction & 0x1f : 0;
}
