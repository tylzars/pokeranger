#include "main/code_0201d528.h"
#include "main/code_0201d5a8.h"
#include "main/code_0201d38c.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

void func_0201d528(UnkStruct_0201d69c *a, int b) {
    if (b) {
        if (a->mUnk_04 == 0) {
            func_0201d458(data_020f18c4, a);
        }
        a->mUnk_04 = 1;
    } else {
        if (a->mUnk_04 != 0) {
            if (a->mUnk_04 != 0 ? a->mUnk_05 : 0) {
                func_0201d5a8(*a);
            }
            func_0201d38c(data_020f18c4, a);
        }
        a->mUnk_04 = 0;
    }
}
