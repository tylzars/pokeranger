#include "main/code_0202a088.h"
#include "main/code_0202a460.h"
#include "main/code_0202aa40.h"
#include "main/code_0202a9d0.h"
#include "main/code_020297c0.h"

#pragma thumb off

void func_0202a088(Unk020295fc *a, s32 b, u32 c, s32 d) {
    Unk020295fc **e;

    if (a->mUnk_1c == 0) {
        func_0202a938(a);
        if (a->mUnk_28 & 0x800) {
            e = func_0202aa78(a);
            func_0202a9d0(a, e, func_0202aa40(a));
        } else {
            e = func_0202aa78(a);
            func_0202aa08(a, e, func_0202aa40(a));
        }
    }
    if (a->mUnk_28 & 0x20) {
        func_020297c0(a, b, c, d);
    } else {
        func_02029908(a, b, c, d);
    }
}
