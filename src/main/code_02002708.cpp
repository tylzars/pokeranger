#include "main/code_02002708.h"
#include "main/code_0209b284.h"
#include "main/code_0209af3c.h"

#pragma thumb on

void func_02002708(void *a, Unk02002708 *b) {
    s32 c = 1;
    Unk0209b118 *d = b->mUnk_474;
    if (d == 0) {
        if (b->mUnk_468 == 0) {
            c = 0;
        }
    }
    if (c != 0) {
        if (d != 0) {
            if (data_020f475c != 0) {
                func_0209b284((Unk0209b1a4 *) data_020f475c, d);
            }
            b->mUnk_474 = 0;
        }
        if (b->mUnk_468 != 0) {
            if (b->mUnk_468 != 0) {
                b->mUnk_468->vfunc_0();
            }
            b->mUnk_468 = 0;
        }
    }
}
