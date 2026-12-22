#include "main/code_0208f8c8.h"
#include "main/code_02029ee4.h"
#include "main/code_02073eb8.h"
#include "main/code_02020470.h"

#pragma thumb on

void TouchShadowObj::vfunc_00() {
    TouchObj *p = mUnk_4c;
    signed char a = p->mUnk_61;
    signed char b = p->mUnk_60;
    s32 c = func_02029ef4(p);
    s32 d = func_02029eec(p);
    func_02029f10(this, mUnk_50 + (c - b), mUnk_52 + (d - a));
}

TouchShadowObj::~TouchShadowObj() {}
