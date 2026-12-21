#include "main/code_0208e140.h"
#include "main/code_02074ad4.h"
#include "main/code_02029ee4.h"

#pragma thumb on

void func_0208e140(CursorObjBase *p, s32 q, s32 r) {
    func_02029f10(p, q, r);
    if (p->mUnk_80 != 0) {
        func_02029f10(p->mUnk_80, q + 2, r + 2);
    }
}
