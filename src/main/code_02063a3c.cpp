#include "main/code_02063a3c.h"
#include "main/code_02029640.h"
#include "main/code_020d93b4.h"
#include "main/code_0206fd84.h"

#pragma thumb on

void InfoHpGaugePointObj::vfunc_08() {
    s32 b[4];
    switch (mUnk_51) {
        case 0:
        case 1:
            func_0202a148(this, mUnk_50);
            break;
        case 2:
        case 3:
        case 4:
            mUnk_52 = mUnk_52 - 1;
            if (mUnk_52 == 0) {
                func_02029e7c(this, 0);
                func_02029ee4(this, 1);
                if (mUnk_51 == 4) {
                    mUnk_51 = 5;
                    mUnk_52 = 60;
                } else if (mUnk_51 == 3) {
                    mUnk_51 = 1;
                    func_0202a148(this, mUnk_50);
                } else {
                    mUnk_51 = 0;
                    func_0202a148(this, mUnk_50);
                }
            } else {
                if (mUnk_52 >= 10) {
                    mUnk_4c = mUnk_4c - 0x200;
                    if (mUnk_4c < 0x800) {
                        mUnk_4c = 0x800;
                        func_0202a148(this, 2);
                    }
                } else {
                    mUnk_4c = mUnk_4c + 0x200;
                    if (mUnk_4c > 0x1000) {
                        mUnk_4c = 0x1000;
                    }
                    if (mUnk_51 == 4) {
                        func_0202a148(this, 4);
                    } else {
                        func_0202a148(this, mUnk_50);
                    }
                }
                __clear(b, 16);
                b[0] = mUnk_4c;
                b[3] = mUnk_4c;
                func_02029640(this);
                func_0202967c(this, b);
            }
            break;
        case 5:
            mUnk_52 = mUnk_52 - 1;
            if (mUnk_52 == 0) {
                mUnk_51 = 0;
                func_0202a148(this, mUnk_50);
            }
            break;
    }
}

#pragma thumb off
