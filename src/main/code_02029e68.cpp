#include "main/code_02029e68.h"

#pragma thumb off

void func_02029e7c(Obj *obj, s32 bits) {
    obj->mUnk_30 = bits;
}

s32 func_02029e68(Obj *obj) {
    if (obj->mUnk_28 & 1) {
        return 1;
    }
    return 0;
}
