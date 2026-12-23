#include "main/code_0206fd84.h"
#include "main/code_02029ee4.h"
#include "main/code_0201f8d4.h"

#pragma thumb on

void TouchShadowObj::vfunc_08() {
    TouchObj *p = mUnk_4c;
    signed char a = p->mUnk_61;
    signed char b = p->mUnk_60;
    s32 c = GetObjX(p);
    s32 d = GetObjY(p);
    SetObjPosition(this, mUnk_50 + (c - b), mUnk_52 + (d - a));
}

TouchShadowObj::~TouchShadowObj() {}
