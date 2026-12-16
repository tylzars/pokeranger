#include "main/code_02004f54.h"
#include "main/code_0206efd8.h"
#include "main/code_0206e858.h"

#pragma thumb on

// non-matching: size: pool constant: the mask at +0x2a is movs r0, #3 and bics r2, r0, not a pool word with ands; 4
// bytes smaller
void func_02004f54(Unk02003260A *a, int b) {
    if (b) {
        if ((a->mUnk_41c & 0x200) == 0) {
            a->mUnk_41c |= 0x200;
            a->mUnk_449 = 0;
        }
    } else {
        a->mUnk_41c &= ~3;
        if (func_0206efd8((Unk020655e0C *) &a->mUnk_454) != 0) {
            func_0206e858((Unk0206b4acB *) &a->mUnk_454);
        }
    }
}
