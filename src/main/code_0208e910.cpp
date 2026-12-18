#include "main/code_0208e910.h"
#include "main/code_0208e8bc.h"

#pragma thumb on

s32 func_0208e910(UnkStruct_0208eebc *a) {
    s32 i;
    UnkStruct_0208802cD *p;
    for (i = 0; i < 9; i++) {
        p = a->mUnk_48[i];
        if (p != 0 && p->mUnk_c88 != 0) {
            return 1;
        }
    }
    return 0;
}
