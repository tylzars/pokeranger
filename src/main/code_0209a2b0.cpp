#include "main/code_0209a2b0.h"
#include "main/code_0209aaf8.h"
#include "main/code_0201cf54.h"
#include "main/code_0201cff4.h"

#pragma thumb on

void func_0209a2b0(Unk0209a2b0 *a, s32 b) {
    if (b != 0) {
        if (a->mUnk_68 != 0) {
            func_0209aaf8(a->mUnk_4e, a->mUnk_68);
        }
        if (a->mUnk_64 != 0) {
            func_0209aaf8(a->mUnk_4e, a->mUnk_64);
        }
        if (a->mUnk_80 != 0) {
            func_0209aaf8(a->mUnk_4e, a->mUnk_80);
        }
        if (a->mUnk_84 != 0) {
            func_0201cf54((Unk0201cf54 *) data_020f18c0, a->mUnk_84);
        }
    }
    a->mUnk_68 = 0;
    a->mUnk_64 = 0;
    a->mUnk_80 = 0;
    a->mUnk_84 = 0;
}
