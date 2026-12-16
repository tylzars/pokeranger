#include "main/code_0208fcd0.h"
#include "main/code_02029ee4.h"

#pragma thumb on

void func_0208fcd0(Unk0208fc40 *p, s32 q, s32 r, s32 s, signed char t, signed char u) {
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

BOOL func_0208fd3c(Unk0208fc40 *p, s32 q, s32 r) {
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

void func_0208fdb4(Unk0208fc40 *p, u8 q, s32 r, s32 s, s32 t, s32 u) {
    p->mUnk_68 = q;
    p->mUnk_4c = r;
    p->mUnk_50 = s;
    p->mUnk_54 = t;
    p->mUnk_58 = u;
}
