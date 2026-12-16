#include "main/code_0208e6f4.h"
#include "main/code_02029ee4.h"
#include "main/code_0209026c.h"
#include "main/code_02029f5c.h"

#pragma thumb on

// non-matching: size: the first load of the +0xe50 member goes to r4 and is reused as the third argument of both
// calls to func_02090298 (adds r2, r4, #0); each call needs its own ldrh r2; 4 bytes smaller
void func_0208e6f4(UnkStruct_0208e818 *a) {
    s32 b;
    s32 c;

    if (a->mUnk_0e52 != 0) {
        a->mUnk_0e52 = a->mUnk_0e52 - 1;
        return;
    }
    switch (a->mUnk_0e4c) {
        case 3:
            if (a->mUnk_0e50 == 0) {
                func_02029f10(&a->mUnk_0e00, a->mUnk_0e54, a->mUnk_0e56);
                func_02029ee4(&a->mUnk_0e00, 1);
                a->mUnk_0e4c = 2;
                return;
            }
            b = func_02090298((s16) func_02029ef4(&a->mUnk_0e00), a->mUnk_0e54, a->mUnk_0e50);
            c = func_02090298((s16) func_02029eec(&a->mUnk_0e00), a->mUnk_0e56, a->mUnk_0e50);
            func_02029f10(&a->mUnk_0e00, b, c);
            if (c < 192) {
                func_02029f5c(&a->mUnk_0e00, 0);
            }
            a->mUnk_0e50 = a->mUnk_0e50 - 1;
            break;
        case 4:
            if (a->mUnk_0e50 == 0) {
                func_02029f10(&a->mUnk_0e00, 24, -32);
                a->mUnk_0e4c = 0;
                return;
            }
            b = func_02090298((s16) func_02029ef4(&a->mUnk_0e00), 24, a->mUnk_0e50);
            c = func_02090298((s16) func_02029eec(&a->mUnk_0e00), -32, a->mUnk_0e50);
            func_02029f10(&a->mUnk_0e00, b, c);
            a->mUnk_0e50 = a->mUnk_0e50 - 1;
            break;
    }
}
