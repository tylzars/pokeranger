#include "main/code_02004f54.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"

#pragma thumb on

void func_02004f54(Unk02003260A *a, int b) {
    if (b) {
        if ((a->mUnk_41c & 0x200) == 0) {
            a->mUnk_41c |= 0x200;
            a->mUnk_449 = 0;
        }
    } else {
        a->mUnk_41c &= ~0x300;
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_454) != 0) {
            func_0206e858((Unk0206b4acB *) &a->mUnk_454);
        }
    }
}
