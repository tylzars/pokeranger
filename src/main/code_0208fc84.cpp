#include "main/code_0208fc84.h"
#include "main/code_0208fcd0.h"

#pragma thumb on

void func_0208fc94(TouchObj *p, s32 q, s32 r, s32 s, signed char t, signed char u, signed char v, u8 w) {
    p->mUnk_67 = v;
    func_0208fc8c(p, w);
    func_0208fcd0(p, q, r, s, t, u);
}

void func_0208fc8c(TouchObj *p, u8 q) {
    p->mUnk_6a = q;
}

void func_0208fc84(TouchObj *p) {
    p->mUnk_67 = 0;
}
