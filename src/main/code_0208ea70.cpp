#include "main/code_0208ea70.h"
#include "main/code_0208fcd0.h"
#include "main/code_0208e8bc.h"

#pragma thumb on

u8 func_0208ea70(UnkStruct_0208eebc *a, s32 b, s32 c) {
    u8 i;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208802cD *o = a->mUnk_48[i];
        if (o && o->mUnk_ca0 == 2 && func_0208fd3c((Unk0208fc40 *) &o->mUnk_0c24, b, c)) {
            return a->mUnk_48[i]->mUnk_c9c;
        }
    }
    return 0;
}
