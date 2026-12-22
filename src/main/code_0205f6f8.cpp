#include "main/code_0205f6f8.h"
#include "main/code_0205f778.h"
#include "main/code_020519cc.h"
#include "main/code_0205ff3c.h"
#include "main/code_02047210.h"
#include "main/code_020346f0.h"

#pragma thumb on

void func_0205f6f8(Unk020519ccC *a, s32 b, s32 c) {
    if (c == -1) {
        c = 0x78;
    }
    if (b != 0) {
        a->mUnk_0046 = 1;
        func_02060a60(&a->mUnk_014c, c);
    } else {
        a->mUnk_0046 = 0;
        func_02060a44(&a->mUnk_014c, c);
    }
}
