#include "ov013/code_02105420.h"
#include "main/code_0208cca4.h"
#include "main/code_020b20b0.h"
#include "main/code_0208fc40.h"
#include "main/code_020b7ac8.h"
#include "ov013/code_020fa3a0_ov013.h"

UnkStruct_02105420::~UnkStruct_02105420() {
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (mUnk_20[i] != 0) {
            if (mUnk_20[i] != 0) {
                mUnk_20[i]->vfunc_04();
            }
        }
    }
    if (mUnk_1c != 0) {
        func_020b20b0(mUnk_1c);
    }
    *(void **) this = data_020eb828;
}
