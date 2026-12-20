#include "main/code_0209a314.h"
#include "main/code_02098ad4.h"
#include "main/code_0209ab3c.h"
#include "main/code_020b5214.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"

#pragma thumb on

s32 UnkStruct_0209a610::func_v1() {
    return (mUnk_53 * mUnk_54) << 5;
}

void func_0209a314(UnkStruct_0209a610 *a, s32 b, s32 c) {
    a->mUnk_68 = func_0209ab3c(a->mUnk_4e, 0x20);
    a->mUnk_64 = func_0209ab3c(a->mUnk_4e, (b * c) << 5);
    func_020991c4(a);
}

#pragma thumb off
