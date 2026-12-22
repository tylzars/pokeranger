#include "main/code_0208fc40.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"

#pragma thumb on

void func_0208fdcc(TouchObj *a, s32 b) {
    func_02029f5c(a, b);
    if (b != 0) {
        func_0208fc40(a);
    }
}

#pragma thumb on

void func_0208fcd0(TouchObj *p, s32 q, s32 r, s32 s, signed char t, signed char u) {
    if (p->mUnk_64 == 0) {
        p->mUnk_5c = func_02029ef4(p);
        p->mUnk_5e = func_02029eec(p);
        p->mUnk_60 = 0;
        p->mUnk_61 = 0;
        p->mUnk_62 = q;
        p->mUnk_63 = r;
    }
    p->mUnk_66 = s >> 1;
    p->mUnk_2d = u;
    p->mUnk_64 = s + t;
    p->mUnk_65 = t;
}

BOOL func_0208fd3c(TouchObj *p, s32 q, s32 r) {
    if (p->mUnk_69 == 1) {
        switch (p->mUnk_68) {
            case 1: {
                s32 a = func_02029ef4(p);
                s32 b = func_02029eec(p);
                if (q >= a + p->mUnk_4c && q <= a + p->mUnk_54 && r >= b + p->mUnk_50 && r <= b + p->mUnk_58) {
                    return 1;
                }
                break;
            }
            case 2:
                if (q >= p->mUnk_4c && q <= p->mUnk_54 && r >= p->mUnk_50 && r <= p->mUnk_58) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

void func_0208fdb4(TouchObj *p, u8 q, s32 r, s32 s, s32 t, s32 u) {
    p->mUnk_68 = q;
    p->mUnk_4c = r;
    p->mUnk_50 = s;
    p->mUnk_54 = t;
    p->mUnk_58 = u;
}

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

#pragma thumb on

void func_0208fc40(TouchObj *p) {
    p->mUnk_5c = 0;
    p->mUnk_5e = 0;
    p->mUnk_60 = 0;
    p->mUnk_61 = 0;
    p->mUnk_62 = 0;
    p->mUnk_63 = 0;
    p->mUnk_64 = 0;
    p->mUnk_65 = 0;
    p->mUnk_66 = 0;
    p->mUnk_6a = 0;
    p->mUnk_2d = 0;
}
