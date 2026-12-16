#include "main/code_0206e29c.h"
#include "main/code_0206e32c.h"
#include "main/code_0206f9cc.h"
#include "main/code_02065300.h"

#pragma thumb off

void func_0206e29c(Unk020655e0B *a) {
    if (a->mUnk_339_0 != 1) {
        return;
    }
    func_0206e32c(a);
    if (a->mUnk_32c != 0) {
        func_0206f9cc(data_020f4720, a->mUnk_32c, 0);
    }
    if (a->mUnk_358 != 0) {
        func_0206f0a8(data_020f4718, a->mUnk_358);
        a->mUnk_358 = 0;
    }
    if (a->mUnk_302 != 0) {
        if (a->mUnk_364->mUnk_00 != 0) {
            func_02065300(a->mUnk_364->mUnk_00, a->mUnk_304);
        }
    }
}
