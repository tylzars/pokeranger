#include "main/code_020a5d28.h"
#include "main/code_020a5d50.h"

#pragma thumb on

s32 func_020a5d28(Unk020a5c54 *a, s32 b) {
    if (a->mUnk_150 != 0) {
        return func_020a5d50(a, b, 0x7f);
    } else {
        return func_020a5d50(a, b, a->mUnk_14c);
    }
}
