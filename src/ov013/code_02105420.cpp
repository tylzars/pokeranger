#include "ov013/code_02105420.h"
#include "main/code_0208cca4.h"
#include "main/code_020b20b0.h"
#include "main/code_020295fc.h"
#include "main/code_020b7ac8.h"

UnkStruct_02105420 *func_ov013_02105420(UnkStruct_02105420 *a) {
    s32 i;
    *(void **) a = data_ov013_02107400;
    for (i = 3; i >= 0; i--) {
        if (a->mUnk_20[i] != 0) {
            if (a->mUnk_20[i] != 0) {
                a->mUnk_20[i]->vfunc_04();
            }
        }
    }
    if (a->mUnk_1c != 0) {
        func_020b20b0(a->mUnk_1c);
    }
    *(void **) a = data_020eb828;
    OFFSET_PTR(UnkStruct_020b7ac8, a, 4)->UnkStruct_020b7ac8::~UnkStruct_020b7ac8();
    return a;
}
