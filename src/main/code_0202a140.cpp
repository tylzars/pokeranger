#include "main/code_0202a140.h"
#include "main/code_020021e8.h"
#include "main/code_0206fd84.h"

#pragma thumb off

void func_0202a148(void *a, int b) {
    Obj *x = (Obj *) a;
    func_020021e8(&x->mUnk_34, (u32) x->mUnk_1c, b);
}

u8 func_0202a140(Obj *obj) {
    return obj->mUnk_34.mAnimIndex;
}
