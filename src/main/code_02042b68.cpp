#include "main/code_02042b68.h"

s32 func_02042b68(UnkStruct_020346f0 *a) {
    s32 v = a->mUnk_4b8->mUnk_10;
    if (a->mUnk_652 != 0) {
        v <<= 1;
        if (v < 200) {
            v = 200;
        }
    }
    return v;
}
