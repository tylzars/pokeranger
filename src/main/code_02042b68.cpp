#include "main/code_02042b68.h"

s32 UnkStruct_020346f0::func_02042b68() {
    s32 v = mUnk_4b8->mUnk_10;
    if (mUnk_652 != 0) {
        v <<= 1;
        if (v < 200) {
            v = 200;
        }
    }
    return v;
}
