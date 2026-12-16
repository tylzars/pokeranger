#include "main/code_0208eac8.h"
#include "main/code_020878ac.h"

#pragma thumb on

s32 func_0208eac8(UnkStruct_0208eebc *p, s32 q) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && q == o->mUnk_c9c) {
            return i;
        }
    }
    return -1;
}

s32 func_0208eaf4(UnkStruct_0208eebc *p) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 == 0) {
            return i;
        }
    }
    return -1;
}
