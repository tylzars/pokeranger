#include "unwind_action_code_read.h"

u8 GetCurrentCode(UnwindWalk *walk) {
    return walk->mInfo.mAction != 0 ? *walk->mInfo.mAction & 0x1f : 0;
}
