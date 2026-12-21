#include "main/code_02063a3c.h"
#include "main/code_02029640.h"
#include "main/code_020d93b4.h"

#pragma thumb on

void func_02063a3c(InfoHpGaugePointObj *a) {
    s32 b[4];
    switch (a->mUnk_51) {
        case 0:
        case 1:
            func_0202a148(a, a->mUnk_50);
            break;
        case 2:
        case 3:
        case 4:
            a->mUnk_52 = a->mUnk_52 - 1;
            if (a->mUnk_52 == 0) {
                func_02029e7c(a, 0);
                func_02029ee4(a, 1);
                if (a->mUnk_51 == 4) {
                    a->mUnk_51 = 5;
                    a->mUnk_52 = 60;
                } else if (a->mUnk_51 == 3) {
                    a->mUnk_51 = 1;
                    func_0202a148(a, a->mUnk_50);
                } else {
                    a->mUnk_51 = 0;
                    func_0202a148(a, a->mUnk_50);
                }
            } else {
                if (a->mUnk_52 >= 10) {
                    a->mUnk_4c = a->mUnk_4c - 0x200;
                    if (a->mUnk_4c < 0x800) {
                        a->mUnk_4c = 0x800;
                        func_0202a148(a, 2);
                    }
                } else {
                    a->mUnk_4c = a->mUnk_4c + 0x200;
                    if (a->mUnk_4c > 0x1000) {
                        a->mUnk_4c = 0x1000;
                    }
                    if (a->mUnk_51 == 4) {
                        func_0202a148(a, 4);
                    } else {
                        func_0202a148(a, a->mUnk_50);
                    }
                }
                func_020d93b4(b, 16);
                b[0] = a->mUnk_4c;
                b[3] = a->mUnk_4c;
                func_02029640(a);
                func_0202967c(a, b);
            }
            break;
        case 5:
            a->mUnk_52 = a->mUnk_52 - 1;
            if (a->mUnk_52 == 0) {
                a->mUnk_51 = 0;
                func_0202a148(a, a->mUnk_50);
            }
            break;
    }
}

#pragma thumb off
