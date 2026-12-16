#include "main/code_0208ea0c.h"
#include "main/code_0208f5ec.h"
#include "main/code_0208f0e8.h"

#pragma thumb on

s32 func_0208ea0c(UnkStruct_0208eebc *a) {
    s32 r = 0;
    s32 i;
    s32 j = 0;
    s32 v;
    for (i = 0; i < 9; i++) {
        UnkStruct_0208eebc *q = (UnkStruct_0208eebc *) ((u8 *) a + i * 4);
        if (q->mUnk_48[0] != 0 && func_0208f614(q->mUnk_48[0]) == 0) {
            v = q->mUnk_48[0]->mUnk_ca0;
            if (func_0208f0e8((UnkStruct_0208fbf8 *) q->mUnk_48[0]) != 0) {
                s32 k;
                for (k = j; k < 9; k++) {
                    if (v == q->mUnk_48[0]->mUnk_ca0) {
                        break;
                    }
                }
                if (k == 9) {
                    r = v;
                }
            }
        }
    }
    if (a->mUnk_6c != 0) {
        a->mUnk_6c--;
    }
    return r;
}
