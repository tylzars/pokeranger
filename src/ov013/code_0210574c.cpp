#include "ov013/code_0210574c.h"
#include "main/code_020b20b0.h"
#include "ov013/code_02105b1c.h"
#include "ov013/code_020fa3a0_ov013.h"

UnkStruct_02105784::~UnkStruct_02105784() {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_0c[i] != 0) {
            delete mUnk_0c[i];
        }
    }
    if (mUnk_00 != 0) {
        func_020b20b0(mUnk_00);
    }
}
