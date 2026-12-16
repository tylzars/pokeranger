#include "main/code_0208e8bc.h"
#include "main/code_020878ac.h"

#pragma thumb on

BOOL func_0208e8bc(UnkStruct_0208eebc *p) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 == 2) {
            return 1;
        }
    }
    return 0;
}

BOOL func_0208e8e8(UnkStruct_0208eebc *p) {
    s32 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = p->mUnk_48[i];
        if (o != 0 && o->mUnk_ca0 != 0) {
            return 1;
        }
    }
    return 0;
}
