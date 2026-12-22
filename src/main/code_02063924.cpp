#include "main/code_02063924.h"
#include "main/code_0206fd84.h"

void func_02063924(InfoHpGaugePointObj *a, int b, int c) {
    u8 s = a->mUnk_51;
    if (s == 2 || s == 4) {
        if (func_0202a140(a) != 2) {
            func_0202a148(a, b);
        }
        a->mUnk_51 = 3;
    } else if (s == 0 || s == 5) {
        if (c == 0) {
            a->mUnk_51 = 1;
        } else {
            a->mUnk_52 = 20;
            a->mUnk_51 = 3;
            a->mUnk_4c = 0x1000;
            func_02029e7c(a, 0x100);
            func_02029ee4(a, 0);
        }
    }
    a->mUnk_50 = b;
}

void func_020639a0(InfoHpGaugePointObj *a, int b, int c) {
    if (a->mUnk_51 == 3) {
        if (func_0202a140(a) != 2) {
            func_0202a148(a, 1);
        }
        if (b != 0) {
            a->mUnk_51 = 4;
        } else {
            a->mUnk_51 = 2;
        }
    }
    if (a->mUnk_51 == 1) {
        if (c == 0) {
            a->mUnk_51 = 0;
        } else {
            a->mUnk_52 = 20;
            if (b != 0) {
                a->mUnk_51 = 4;
            } else {
                a->mUnk_51 = 2;
            }
            a->mUnk_4c = 0x1000;
            func_02029e7c(a, 0x100);
            func_02029ee4(a, 0);
            func_0202a148(a, 4);
        }
    }
    a->mUnk_50 = 1;
}
