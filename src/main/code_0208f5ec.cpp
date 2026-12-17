#include "main/code_0208f5ec.h"
#include "main/code_02029ee4.h"
#include "main/code_02074ad4.h"

#pragma thumb on

void func_0208f5ec(UnkStruct_0208802cD *p, s16 q, s16 r) {
    p->mUnk_cb8 = q;
    p->mUnk_cba = r;
}

void func_0208f600(UnkStruct_0208802cD *p, u16 q, u16 r) {
    p->mUnk_cbc = q;
    p->mUnk_cbe = r;
}

BOOL func_0208f614(UnkStruct_0208802cD *p) {
    if (p->mUnk_cc1 == 0) {
        return 0;
    }
    if (p->mUnk_c90 != 0) {
        s16 a = func_02029eec(&p->mUnk_0c24);
        s16 b = func_02029ef4(&p->mUnk_0c24);
        func_02029f10(p->mUnk_c90, b, a);
    }
    if (p->mUnk_c88 != 0) {
        return 1;
    }
    return 0;
}
